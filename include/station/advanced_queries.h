#ifndef DS_ADVANCED_QUERIES_H
#define DS_ADVANCED_QUERIES_H

#include "station/station_index.h"

/* A1: Requêtes d'intervalle sur AVL */

/* Extrait les IDs de stations dans l'intervalle [lo, hi]
   Retourne le nombre d'IDs écrits dans out (max: cap) */
int si_range_ids(StationNode* r, int lo, int hi, int* out, int cap);

/* Compte les stations avec power_kW >= P
   Retourne le nombre de stations satisfaisant la contrainte */
int si_count_ge_power(StationNode* r, int P);

/* A2: Top-K par score composite */

/* Retourne les K stations avec les meilleurs scores composites
   score = slots_free * alpha + power_kW * beta - price_cents * gamma
   Les IDs sont écrits dans out_ids (ordre décroissant de score)
   Retourne le nombre effectif d'IDs écrits (min(k, nb_stations)) */
int si_top_k_by_score(StationNode* r, int k, int* out_ids,
                      int alpha, int beta, int gamma);

/* A3: Filtrage mixte avec pré-filtres + règle postfix */

/* Filtre les stations avec pré-filtres simples puis règle postfix
   - min_power : puissance minimale (0 = pas de filtre)
   - min_slots : slots minimaux (0 = pas de filtre)
   - toks, n : règle postfix
   Retourne le nombre de stations filtrées */
int filter_ids_with_rule(StationNode* r, char* toks[], int n, int* out, int cap,
                         int min_power, int min_slots);

/* A5: Export snapshot CSV */

/* Exporte l'état actuel de toutes les stations dans un fichier CSV trié par ID
   Format: station_id,power_kW,price_cents,slots_free,last_ts
   Retourne le nombre de lignes écrites, ou -1 en cas d'erreur */
int si_export_csv(StationNode* r, const char* path);

#endif
