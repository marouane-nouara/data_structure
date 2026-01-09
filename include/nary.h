#ifndef NARY_H
#define NARY_H

#include "station_index.h"

/**
 * Arbre n-aire pour hiérarchie Country → Region → City → StationGroup.
 * Big-O: Création O(1), Ajout enfant O(1) amorti, BFS O(n), Free O(n).
 */

typedef enum NodeType {
    NT_COUNTRY,
    NT_REGION,
    NT_CITY,
    NT_GROUP
} NodeType;

typedef struct NNode {
    char* label;
    NodeType type;
    
    // Enfants (sous-nœuds)
    struct NNode** children;
    int child_count;
    int child_capacity;
    
    // Pour NT_GROUP uniquement: liste de station_ids
    int* station_ids;
    int stations_count;
    int stations_capacity;
} NNode;

/**
 * Crée un nœud de type t avec le label donné.
 * Temps: O(n) où n = strlen(label), Espace: O(n)
 * Retourne NULL en cas d'échec d'allocation.
 */
NNode* nnode_create(NodeType t, const char* label);

/**
 * Ajoute un enfant au nœud parent.
 * Temps: O(1) amorti, Espace: O(1) amorti
 */
void nnode_add_child(NNode* parent, NNode* child);

/**
 * Ajoute un station_id au nœud de type GROUP.
 * Temps: O(1) amorti, Espace: O(1) amorti
 */
void nnode_add_station(NNode* group, int station_id);

/**
 * Libère récursivement tout le sous-arbre.
 * Temps: O(n), Espace: O(h) stack recursion
 */
void nnode_free(NNode* root);

/**
 * Affiche l'arbre en BFS (par niveaux).
 * Temps: O(n), Espace: O(w) où w = largeur max
 */
void nary_print_bfs(const NNode* root);

/**
 * Calcule la somme des slots_free de toutes les stations du sous-arbre.
 * Temps: O(n + m) où n = nœuds, m = stations, Espace: O(h)
 */
long nary_sum_slots_subtree(const NNode* root, StationIndex* idx);

/**
 * Collecte tous les station_ids du sous-arbre (malloc, caller free).
 * Temps: O(n + m), Espace: O(m)
 * Retourne le tableau alloué, out_n reçoit le nombre d'éléments.
 */
int* nary_collect_station_ids(const NNode* root, int* out_n);

#endif
