#include "station/advanced_queries.h"
#include "core/heap.h"
#include "core/stack.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

/* Déclaration de la fonction d'évaluation postfix (définie dans rules.c) */
extern int eval_rule_postfix(char* toks[], int n, StationInfo* info);

/* A1: Range Queries */

/* Complexité : O(k + log n) temps, O(log n) espace (pile récursive)
   où k = nombre d'éléments dans l'intervalle [lo, hi]
   Parcours in-order borné avec élagage des branches hors intervalle */
static int range_rec(StationNode* r, int lo, int hi, int* out, int cap, int written){
    if(!r || written >= cap) return written;

    /* Si l'intervalle est complètement à gauche */
    if(r->station_id > lo)
        written = range_rec(r->left, lo, hi, out, cap, written);

    /* Traiter le nœud courant s'il est dans l'intervalle */
    if(written < cap && r->station_id >= lo && r->station_id <= hi){
        out[written++] = r->station_id;
    }

    /* Si l'intervalle est complètement à droite */
    if(r->station_id < hi)
        written = range_rec(r->right, lo, hi, out, cap, written);

    return written;
}

int si_range_ids(StationNode* r, int lo, int hi, int* out, int cap){
    return range_rec(r, lo, hi, out, cap, 0);
}

/* Complexité : O(n) temps, O(log n) espace (pile récursive)
   Parcours complet de l'arbre pour compter */
static int count_power_rec(StationNode* r, int P){
    if(!r) return 0;
    int count = 0;
    count += count_power_rec(r->left, P);
    if(r->info.power_kW >= P) count++;
    count += count_power_rec(r->right, P);
    return count;
}

int si_count_ge_power(StationNode* r, int P){
    return count_power_rec(r, P);
}

/* A2: Top-K by Score */

/* Calcule le score composite d'une station */
static int compute_score(StationInfo* info, int alpha, int beta, int gamma){
    return info->slots_free * alpha + info->power_kW * beta - info->price_cents * gamma;
}

/* Complexité : O(n log k) temps, O(k) espace
   où n = nombre total de stations, k = taille du top-K
   Utilise un min-heap de taille k pour maintenir les K meilleurs scores */
static void topk_traverse(StationNode* r, MinHeap* h, int alpha, int beta, int gamma){
    if(!r) return;

    topk_traverse(r->left, h, alpha, beta, gamma);

    /* Calculer le score de cette station */
    int score = compute_score(&r->info, alpha, beta, gamma);
    HeapItem item;
    item.score = score;
    item.station_id = r->station_id;
    heap_push(h, item);

    topk_traverse(r->right, h, alpha, beta, gamma);
}

int si_top_k_by_score(StationNode* r, int k, int* out_ids,
                      int alpha, int beta, int gamma){
    if(!r || k <= 0) return 0;

    /* Créer un min-heap de taille k */
    MinHeap h;
    heap_init(&h, k);

    /* Parcourir l'arbre et maintenir les k meilleurs */
    topk_traverse(r, &h, alpha, beta, gamma);

    /* Extraire les éléments du heap (du plus petit au plus grand score) */
    int count = h.size;
    HeapItem items[count];
    for(int i = 0; i < count; i++){
        heap_pop(&h, &items[i]);
    }

    /* Inverser l'ordre pour avoir du plus grand au plus petit */
    for(int i = 0; i < count; i++){
        out_ids[i] = items[count - 1 - i].station_id;
    }

    heap_clear(&h);
    return count;
}

/* A3: Mixed Filtering */

/* Complexité : O(n * m) temps, O(log n) espace
   où n = nombre de stations, m = complexité d'évaluation de la règle
   Applique d'abord les pré-filtres simples (C natif) puis la règle postfix */
static int filter_rec(StationNode* r, char* toks[], int n, int* out, int cap,
                     int min_power, int min_slots, int written){
    if(!r || written >= cap) return written;

    written = filter_rec(r->left, toks, n, out, cap, min_power, min_slots, written);

    if(written < cap){
        /* Pré-filtres rapides */
        int pass_prefilter = 1;
        if(min_power > 0 && r->info.power_kW < min_power) pass_prefilter = 0;
        if(min_slots > 0 && r->info.slots_free < min_slots) pass_prefilter = 0;

        /* Si pré-filtres OK, évaluer la règle postfix */
        if(pass_prefilter && eval_rule_postfix(toks, n, &r->info)){
            out[written++] = r->station_id;
        }
    }

    written = filter_rec(r->right, toks, n, out, cap, min_power, min_slots, written);

    return written;
}

int filter_ids_with_rule(StationNode* r, char* toks[], int n, int* out, int cap,
                         int min_power, int min_slots){
    return filter_rec(r, toks, n, out, cap, min_power, min_slots, 0);
}

/* A5: CSV Export */

/* Complexité : O(n) temps, O(log n) espace (pile récursive)
   Parcours in-order pour écrire les stations triées par ID */
static int export_rec(StationNode* r, FILE* f){
    if(!r) return 0;

    int count = 0;
    count += export_rec(r->left, f);

    fprintf(f, "%d,%d,%d,%d,%d\n",
            r->station_id,
            r->info.power_kW,
            r->info.price_cents,
            r->info.slots_free,
            r->info.last_ts);
    count++;

    count += export_rec(r->right, f);

    return count;
}

/* Crée le répertoire parent d'un chemin de fichier si nécessaire */
static void ensure_dir_exists(const char* path){
    char dir_path[512];
    strncpy(dir_path, path, sizeof(dir_path) - 1);
    dir_path[sizeof(dir_path) - 1] = '\0';

    /* Trouver le dernier '/' ou '\' */
    char* last_slash = strrchr(dir_path, '/');
    char* last_backslash = strrchr(dir_path, '\\');
    char* last_sep = (last_slash > last_backslash) ? last_slash : last_backslash;

    if(last_sep){
        *last_sep = '\0';
        /* Créer le répertoire (ignorer l'erreur si déjà existant) */
#ifdef _WIN32
        _mkdir(dir_path);
#else
        mkdir(dir_path, 0755);
#endif
    }
}

int si_export_csv(StationNode* r, const char* path){
    /* Créer le répertoire parent si nécessaire */
    ensure_dir_exists(path);

    FILE* f = fopen(path, "w");
    if(!f) return -1;

    /* En-tête CSV */
    fprintf(f, "station_id,power_kW,price_cents,slots_free,last_ts\n");

    /* Exporter toutes les stations en ordre */
    int count = export_rec(r, f);

    fclose(f);
    return count;
}
