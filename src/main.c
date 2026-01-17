#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"
#include "slist.h"
#include "stack.h"
#include "nary.h"
#include "events.h"
#include "station_index.h"
#include "rules.h"

/* ========================================================================
 * VehMRUMap : Map véhicule -> MRU
 * ======================================================================== */

typedef struct VehMRU {
    int vehicle_id;
    SList mru;
} VehMRU;

typedef struct VehMRUMap {
    VehMRU* entries;
    int count;
    int capacity;
    size_t mru_capacity;
} VehMRUMap;

/**
 * Initialise la map de MRU par véhicule.
 * Temps: O(1), Espace: O(1)
 */
void vehmru_init(VehMRUMap* m, size_t per_vehicle_capacity) {
    if (!m) return;
    m->entries = NULL;
    m->count = 0;
    m->capacity = 0;
    m->mru_capacity = per_vehicle_capacity;
}

/**
 * Libère la map et toutes les MRU.
 * Temps: O(n), Espace: O(1)
 */
void vehmru_free(VehMRUMap* m) {
    if (!m) return;
    for (int i = 0; i < m->count; i++) {
        slist_free(&m->entries[i].mru);
    }
    free(m->entries);
    m->entries = NULL;
    m->count = 0;
    m->capacity = 0;
}

/**
 * Récupère ou crée la MRU pour un véhicule.
 * Temps: O(n) où n = nombre de véhicules, Espace: O(1) amorti
 */
SList* vehmru_get_or_create(VehMRUMap* m, int vehicle_id) {
    if (!m) return NULL;
    
    // Chercher si existe déjà
    for (int i = 0; i < m->count; i++) {
        if (m->entries[i].vehicle_id == vehicle_id) {
            return &m->entries[i].mru;
        }
    }
    
    // Créer une nouvelle entrée
    if (m->count >= m->capacity) {
        int new_cap = m->capacity == 0 ? 8 : m->capacity * 2;
        VehMRU* new_entries = realloc(m->entries, new_cap * sizeof(VehMRU));
        if (!new_entries) return NULL;
        m->entries = new_entries;
        m->capacity = new_cap;
    }
    
    VehMRU* entry = &m->entries[m->count++];
    entry->vehicle_id = vehicle_id;
    slist_init(&entry->mru, m->mru_capacity);
    return &entry->mru;
}

/* ========================================================================
 * Process Events
 * ======================================================================== */

/**
 * Traite tous les événements de la queue.
 * Met à jour MRU et StationIndex.
 * Temps: O(n * m) où n = events, m = MRU size, Espace: O(v) où v = vehicles
 */
void process_events(Queue* q, StationIndex* idx, VehMRUMap* mru) {
    if (!q || !idx || !mru) return;
    
    printf("\n=== Traitement des événements ===\n");
    printf("%-6s %-8s %-8s %-8s %-12s\n", "TS", "Vehicle", "Station", "Action", "Slots After");
    printf("--------------------------------------------------\n");
    
    Event e;
    while (queue_pop(q, &e)) {
        // Mise à jour MRU
        SList* vehicle_mru = vehmru_get_or_create(mru, e.vehicle_id);
        if (vehicle_mru) {
            slist_mru_touch(vehicle_mru, e.station_id);
        }
        
        // Récupérer ou créer la station
        StationNode* sn = si_find(idx->root, e.station_id);
        if (!sn) {
            // Créer station avec valeurs par défaut
            StationInfo default_info;
            default_info.power_kW = 50 + (e.station_id % 4) * 50;
            default_info.price_cents = 180 + (e.station_id % 5) * 40;
            default_info.slots_free = 2 + (e.station_id % 3);
            default_info.last_ts = e.ts;
            si_add(idx, e.station_id, default_info);
            sn = si_find(idx->root, e.station_id);
        }
        
        if (sn) {
            // Mettre à jour selon l'action
            switch (e.action) {
                case ACT_PLUG:
                    if (sn->info.slots_free > 0) {
                        sn->info.slots_free--;
                    }
                    sn->info.last_ts = e.ts;
                    break;
                case ACT_UNPLUG:
                    sn->info.slots_free++;
                    sn->info.last_ts = e.ts;
                    break;
                case ACT_FAULT:
                    sn->info.slots_free = 0;
                    sn->info.last_ts = e.ts;
                    break;
            }
            
            printf("%-6d %-8d %-8d %-8s %-12d\n", 
                   e.ts, e.vehicle_id, e.station_id, 
                   action_to_string(e.action), sn->info.slots_free);
        }
    }
}

/* ========================================================================
 * Query Top-N
 * ======================================================================== */

typedef struct Candidate {
    int station_id;
    StationInfo info;
} Candidate;

/**
 * Comparaison pour tri Top-N : power DESC, puis price ASC, puis slots DESC.
 * Temps: O(1), Espace: O(1)
 */
static int compare_candidates(const void* a, const void* b) {
    const Candidate* ca = (const Candidate*)a;
    const Candidate* cb = (const Candidate*)b;
    
    // 1. power DESC
    if (ca->info.power_kW != cb->info.power_kW) {
        return cb->info.power_kW - ca->info.power_kW;
    }
    // 2. price ASC
    if (ca->info.price_cents != cb->info.price_cents) {
        return ca->info.price_cents - cb->info.price_cents;
    }
    // 3. slots DESC
    return cb->info.slots_free - ca->info.slots_free;
}

/**
 * Comparaison d'entiers pour bsearch.
 * Temps: O(1), Espace: O(1)
 */
static int compare_ints(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

/**
 * Vérifie si un station_id est dans la zone (tableau trié).
 * Temps: O(log n), Espace: O(1)
 */
static int is_in_zone(int station_id, const int* zone_ids, int zone_n) {
    return bsearch(&station_id, zone_ids, zone_n, sizeof(int), compare_ints) != NULL;
}

/**
 * Requête Top-N dans une zone avec filtre de règle postfix.
 * Temps: O(m log m + n log n) où m = stations totales, n = zone
 * Espace: O(m + n)
 */
void query_topN_in_zone(StationIndex* idx, const NNode* zone, 
                        const char** rule_tokens, int rule_n, int N) {
    if (!idx || !zone) return;
    
    // Collecter tous les IDs de la zone
    int zone_n = 0;
    int* zone_ids = nary_collect_station_ids(zone, &zone_n);
    if (!zone_ids || zone_n == 0) {
        free(zone_ids);
        printf("Aucune station dans la zone.\n");
        return;
    }
    
    // Trier pour bsearch
    qsort(zone_ids, zone_n, sizeof(int), compare_ints);
    
    // Collecter tous les IDs de l'index
    int all_n = 0;
    int* all_ids = malloc(1000 * sizeof(int));  // Assez grand
    if (!all_ids) {
        free(zone_ids);
        return;
    }
    all_n = si_to_array(idx->root, all_ids, 1000);
    
    // Filtrer et scorer
    Candidate* candidates = malloc(all_n * sizeof(Candidate));
    if (!candidates) {
        free(zone_ids);
        free(all_ids);
        return;
    }
    int cand_count = 0;
    
    for (int i = 0; i < all_n; i++) {
        int sid = all_ids[i];
        
        // Est-ce dans la zone ?
        if (!is_in_zone(sid, zone_ids, zone_n)) continue;
        
        StationNode* sn = si_find(idx->root, sid);
        if (!sn) continue;
        
        // Évaluer la règle
        if (rule_tokens && rule_n > 0) {
            if (!rules_eval_postfix(rule_tokens, rule_n, &sn->info)) {
                continue;
            }
        }
        
        // Ajouter aux candidats
        candidates[cand_count].station_id = sid;
        candidates[cand_count].info = sn->info;
        cand_count++;
    }
    
    // Trier les candidats
    qsort(candidates, cand_count, sizeof(Candidate), compare_candidates);
    
    // Afficher les N premiers
    int show = cand_count < N ? cand_count : N;
    for (int i = 0; i < show; i++) {
        Candidate* c = &candidates[i];
        printf("  #%d: Station %d | Power=%d kW | Price=%d cts | Slots=%d\n",
               i+1, c->station_id, c->info.power_kW, 
               c->info.price_cents, c->info.slots_free);
    }
    
    if (show == 0) {
        printf("  (Aucun candidat trouvé)\n");
    }
    
    free(zone_ids);
    free(all_ids);
    free(candidates);
}

/* ========================================================================
 * Main : Démonstration
 * ======================================================================== */

int main(void) {
    printf("╔════════════════════════════════════════════════════╗\n");
    printf("║       ChargeCraft - Partie B Démonstration        ║\n");
    printf("╚════════════════════════════════════════════════════╝\n");
    
    // 1. Initialisation
    StationIndex idx;
    si_init(&idx);
    
    Queue* event_queue = queue_create(sizeof(Event));
    if (!event_queue) {
        fprintf(stderr, "Erreur: impossible de créer la queue\n");
        return 1;
    }
    
    VehMRUMap mru_map;
    vehmru_init(&mru_map, 5);
    
    // 2. Charger et traiter les événements
    events_enqueue_dataset(event_queue);
    process_events(event_queue, &idx, &mru_map);
    
    // 3. Afficher les MRU de quelques véhicules
    printf("\n=== MRU par véhicule (capacité 5) ===\n");
    int test_vehicles[] = {101, 102, 103};
    for (int i = 0; i < 3; i++) {
        int vid = test_vehicles[i];
        SList* mru = vehmru_get_or_create(&mru_map, vid);
        if (mru) {
            printf("Véhicule %d: ", vid);
            slist_print(mru);
            printf("\n");
        }
    }
    
    // 4. Afficher l'AVL sideways
    printf("\n=== AVL StationIndex (sideways) ===\n");
    si_print_sideways(idx.root);
    
    // 5. Construire hiérarchie n-aire
    printf("\n=== Construction hiérarchie n-aire ===\n");
    
    NNode* france = nnode_create(NT_COUNTRY, "France");
    NNode* idf = nnode_create(NT_REGION, "Ile-de-France");
    NNode* paris = nnode_create(NT_CITY, "Paris");
    NNode* paris_centre = nnode_create(NT_GROUP, "Paris-Centre");
    
    // Ajouter stations à Paris-Centre
    nnode_add_station(paris_centre, 1);
    nnode_add_station(paris_centre, 2);
    nnode_add_station(paris_centre, 3);
    nnode_add_station(paris_centre, 4);
    
    NNode* paris_nord = nnode_create(NT_GROUP, "Paris-Nord");
    nnode_add_station(paris_nord, 5);
    nnode_add_station(paris_nord, 6);
    
    nnode_add_child(paris, paris_centre);
    nnode_add_child(paris, paris_nord);
    nnode_add_child(idf, paris);
    
    // Versailles
    NNode* versailles = nnode_create(NT_CITY, "Versailles");
    NNode* versailles_centre = nnode_create(NT_GROUP, "Versailles-Centre");
    nnode_add_station(versailles_centre, 7);
    nnode_add_station(versailles_centre, 8);
    nnode_add_child(versailles, versailles_centre);
    nnode_add_child(idf, versailles);
    
    nnode_add_child(france, idf);
    
    // Provence
    NNode* provence = nnode_create(NT_REGION, "Provence");
    NNode* marseille = nnode_create(NT_CITY, "Marseille");
    NNode* marseille_port = nnode_create(NT_GROUP, "Marseille-Port");
    nnode_add_station(marseille_port, 9);
    nnode_add_station(marseille_port, 10);
    nnode_add_station(marseille_port, 11);
    nnode_add_station(marseille_port, 12);
    nnode_add_child(marseille, marseille_port);
    nnode_add_child(provence, marseille);
    nnode_add_child(france, provence);
    
    // 6. Afficher l'arbre en BFS
    nary_print_bfs(france);
    
    // 7. Sommes de slots par région/ville
    printf("\n=== Sommes de slots_free par zone ===\n");
    long slots_idf = nary_sum_slots_subtree(idf, &idx);
    long slots_paris = nary_sum_slots_subtree(paris, &idx);
    long slots_provence = nary_sum_slots_subtree(provence, &idx);
    
    printf("Ile-de-France: %ld slots\n", slots_idf);
    printf("Paris: %ld slots\n", slots_paris);
    printf("Provence: %ld slots\n", slots_provence);
    
    // 8. Requêtes Top-N avec règles postfix
    printf("\n=== Requêtes Top-N ===\n");
    
    // R1: slots >= 1 && power >= 50
    const char* r1[] = {"slots", "1", ">=", "power", "50", ">=", "&&"};
    printf("\n[Query 1] Top 3 dans Paris avec R1 (slots>=1 && power>=50):\n");
    query_topN_in_zone(&idx, paris, r1, 7, 3);
    
    // R2: price <= 250
    const char* r2[] = {"price", "250", "<="};
    printf("\n[Query 2] Top 5 dans IDF avec R2 (price<=250):\n");
    query_topN_in_zone(&idx, idf, r2, 3, 5);
    
    // 9. Cleanup
    printf("\n=== Nettoyage ===\n");
    queue_destroy(event_queue);
    vehmru_free(&mru_map);
    nnode_free(france);
    si_clear(&idx);
    
    printf("Démonstration terminée avec succès !\n\n");
    
    return 0;
}
