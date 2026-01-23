#include <stdio.h>
#include <stdlib.h>
#include "events/events.h"
#include "core/queue.h"
#include "station/station_index.h"
#include "loaders/csv_loader.h"
#include "loaders/json_loader.h"
#include "events/mru_manager.h"
#include "station/advanced_queries.h"

 
MRUManager g_mru;

 
void process_event(Event e, StationIndex* idx){
     
    mru_add_station(&g_mru, e.vehicle_id, e.station_id);

     
    StationNode* sn = si_find(idx->root, e.station_id);
    StationInfo info;

    if(sn){
        info = sn->info;
    } else {
         
        info.power_kW = 50;
        info.price_cents = 300;
        info.slots_free = 2;
        info.last_ts = 0;
    }

     
    if(e.action == 1){   
        if(info.slots_free > 0) info.slots_free--;
    } else if(e.action == 0){   
        info.slots_free++;
    }

    info.last_ts = e.ts;
    si_add(idx, e.station_id, info);
}

 
void process_events(Queue* q, StationIndex* idx){
    Event e;
    while(q_dequeue(q, &e)){
        process_event(e, idx);
    }
}

 
void generate_rush_hour_events(Queue* q, int* station_ids, int num_stations, int vehicle_start){
    int ts_base = 100;

     
    for(int i = 0; i < 25; i++){
        Event e;
        e.ts = ts_base + i;
        e.vehicle_id = vehicle_start + (i % 20);   
        e.station_id = station_ids[i % num_stations];   
        e.action = 1;   
        q_enqueue(q, e);
    }
}

 
int ask_to_continue(const char* section_name){
    char input[10];
    printf("\n>>> Continuer vers %s ? (o/n): ", section_name);
    fflush(stdout);
    
    if(fgets(input, sizeof(input), stdin) == NULL){
        return 0;
    }
    
    // Nettoyer le buffer seulement si la ligne etait trop longue
    // fgets inclut deja le '\n' dans input s'il y avait assez d'espace
    size_t len = 0;
    while(input[len] != '\0') len++;
    
    // Si le dernier caractere n'est pas '\n', la ligne etait trop longue
    if(len > 0 && input[len-1] != '\n'){
        int c;
        while((c = getchar()) != '\n' && c != EOF);
    }
    
    if(input[0] == 'o' || input[0] == 'O'){
        return 1;
    } else if(input[0] == 'n' || input[0] == 'N'){
        printf("\n[INFO] Arret du programme demande par l'utilisateur.\n");
        return 0;
    } else {
        printf("[INFO] Reponse invalide. Veuillez entrer 'o' ou 'n'.\n");
        return ask_to_continue(section_name);  // Redemander
    }
}

void print_separator(const char* title){
    printf("\n");
    printf("=================================================================\n");
    printf("  %s\n", title);
    printf("=================================================================\n");
}

int main(void){
    StationIndex idx;
    si_init(&idx);

    Queue q;
    q_init(&q);

    mru_init(&g_mru, MRU_CAP);

    print_separator("SECTION 1: CHARGEMENT DES DONNEES");

    int csv_count = ds_load_stations_from_csv("izivia_tp_subset.csv", &idx);
    if(csv_count <= 0){
        printf("[ERREUR] Fichier CSV introuvable ou vide\n");
        printf("Assurez-vous que 'izivia_tp_subset.csv' est dans le repertoire courant\n");
        return 1;
    }
    printf("[OK] CSV charge: %d stations\n", csv_count);

    int json_count = ds_load_stations_from_json("izivia_tp_min.json", &idx);
    if(json_count > 0){
        printf("[OK] JSON charge: %d stations additionnelles\n", json_count);
    }

    if(!ask_to_continue("SECTION 2: ETAT INITIAL - TOP-5 AVANT RUSH HOUR")){
        si_clear(&idx);
        q_clear(&q);
        mru_clear(&g_mru);
        return 0;
    }
    print_separator("SECTION 2: ETAT INITIAL - TOP-5 AVANT RUSH HOUR");

    printf("\nCalcul du Top-5 par score composite:\n");
    printf("Score = (slots_free * 2) + (power_kW * 1) - (price_cents * 1)\n\n");

    int top5_initial[5];
    int count_initial = si_top_k_by_score(idx.root, 5, top5_initial, 2, 1, 1);

    printf("Top-%d stations (avant rush hour):\n", count_initial);
    for(int i = 0; i < count_initial; i++){
        StationNode* sn = si_find(idx.root, top5_initial[i]);
        if(sn){
            int score = sn->info.slots_free * 2 + sn->info.power_kW - sn->info.price_cents;
            printf("  %d. Station %d | Score=%d | Power=%dkW Price=%dc Slots=%d\n",
                   i+1, sn->station_id, score,
                   sn->info.power_kW, sn->info.price_cents, sn->info.slots_free);
        }
    }

    if(!ask_to_continue("SECTION 3: SIMULATION HEURE DE POINTE")){
        si_clear(&idx);
        q_clear(&q);
        mru_clear(&g_mru);
        return 0;
    }
    print_separator("SECTION 3: SIMULATION HEURE DE POINTE");

    printf("\nSimulation: 25 vehicules se connectent simultanement...\n");

     
    int sim_stations[10];
    for(int i = 0; i < 10 && i < count_initial; i++){
        sim_stations[i] = top5_initial[i];
    }

     
    int all_ids[20];
    int all_count = si_to_array(idx.root, all_ids, 20);
    for(int i = count_initial; i < 10 && i < all_count; i++){
        sim_stations[i] = all_ids[i];
    }

    generate_rush_hour_events(&q, sim_stations, 10, 10);
    process_events(&q, &idx);

    printf("[OK] 25 evenements de connexion traites\n");

    if(!ask_to_continue("SECTION 4: ANALYSE POST-RUSH HOUR")){
        si_clear(&idx);
        q_clear(&q);
        mru_clear(&g_mru);
        return 0;
    }
    print_separator("SECTION 4: ANALYSE POST-RUSH HOUR");

    printf("\nNouveau Top-5 par score (apres rush hour):\n\n");

    int top5_after[5];
    int count_after = si_top_k_by_score(idx.root, 5, top5_after, 2, 1, 1);

    for(int i = 0; i < count_after; i++){
        StationNode* sn = si_find(idx.root, top5_after[i]);
        if(sn){
            int score = sn->info.slots_free * 2 + sn->info.power_kW - sn->info.price_cents;
            printf("  %d. Station %d | Score=%d | Power=%dkW Price=%dc Slots=%d\n",
                   i+1, sn->station_id, score,
                   sn->info.power_kW, sn->info.price_cents, sn->info.slots_free);
        }
    }

    if(!ask_to_continue("SECTION 5: FILTRAGE - STATIONS DISPONIBLES")){
        si_clear(&idx);
        q_clear(&q);
        mru_clear(&g_mru);
        return 0;
    }
    print_separator("SECTION 5: FILTRAGE - STATIONS DISPONIBLES");

    printf("\nRegle appliquee: (slots >= 1) && (power >= 50)\n");
    printf("Format postfix: slots 1 >= power 50 >= &&\n\n");

    char* rule[] = { "slots", "1", ">=", "power", "50", ">=", "&&" };
    int candidates[64];
    int cand_count = filter_ids_with_rule(idx.root, rule, 7, candidates, 64, 50, 1);

    printf("Stations candidates (%d trouvees):\n", cand_count);
    for(int i = 0; i < cand_count && i < 10; i++){
        StationNode* sn = si_find(idx.root, candidates[i]);
        if(sn){
            printf("  - Station %d: Power=%dkW Slots=%d Price=%dc\n",
                   sn->station_id, sn->info.power_kW,
                   sn->info.slots_free, sn->info.price_cents);
        }
    }
    if(cand_count > 10){
        printf("  ... et %d autres stations\n", cand_count - 10);
    }

    if(!ask_to_continue("SECTION 6: HISTORIQUES MRU (Most Recently Used)")){
        si_clear(&idx);
        q_clear(&q);
        mru_clear(&g_mru);
        return 0;
    }
    print_separator("SECTION 6: HISTORIQUES MRU (Most Recently Used)");

    printf("\nHistorique des 5 dernieres stations visitees par vehicule:\n\n");

    int sample_vehicles[] = {10, 15, 20, 25};
    for(int i = 0; i < 4; i++){
        mru_print(&g_mru, sample_vehicles[i]);
    }

    if(!ask_to_continue("SECTION 7: REQUETES D'INTERVALLE (A1)")){
        si_clear(&idx);
        q_clear(&q);
        mru_clear(&g_mru);
        return 0;
    }
    print_separator("SECTION 7: REQUETES D'INTERVALLE (A1)");

     
    int range_result[100];
    int range_count = si_range_ids(idx.root, 1000, 1100, range_result, 100);

    printf("\nStations avec ID dans [1000, 1100]: %d trouvees\n", range_count);
    if(range_count > 0){
        printf("Premiers IDs: ");
        for(int i = 0; i < range_count && i < 5; i++){
            printf("%d ", range_result[i]);
        }
        if(range_count > 5) printf("...");
        printf("\n");
    }

     
    int power_count = si_count_ge_power(idx.root, 50);
    printf("Stations avec puissance >= 50kW: %d\n", power_count);

    if(!ask_to_continue("SECTION 8: EXPORT SNAPSHOT CSV")){
        si_clear(&idx);
        q_clear(&q);
        mru_clear(&g_mru);
        return 0;
    }
    print_separator("SECTION 8: EXPORT SNAPSHOT CSV");

    const char* export_path = "../output/rush_hour_snapshot.csv";
    int exported = si_export_csv(idx.root, export_path);

    if(exported > 0){
        printf("\n[OK] %d stations exportees vers '%s'\n", exported, export_path);
        printf("Format: station_id,power_kW,price_cents,slots_free,last_ts\n");
    } else {
        printf("\n[ERREUR] Echec de l'export CSV\n");
    }

    if(!ask_to_continue("SECTION 9: ARBRE AVL (SIDEWAYS VIEW)")){
        si_clear(&idx);
        q_clear(&q);
        mru_clear(&g_mru);
        return 0;
    }
    print_separator("SECTION 9: ARBRE AVL (SIDEWAYS VIEW)");

    printf("\nAffichage partiel de l'arbre AVL:\n");
    printf("(Notation: ID(h=hauteur) P=puissance Price=prix Slots=places)\n\n");

     
    printf("[Note: Affichage complet disponible en enlevant cette limite]\n\n");
    si_print_sideways(idx.root);

    print_separator("NETTOYAGE");

    printf("\nLiberation de la memoire...\n");
    si_clear(&idx);
    q_clear(&q);
    mru_clear(&g_mru);
    printf("[OK] Memoire liberee\n\n");
    return 0;
}
