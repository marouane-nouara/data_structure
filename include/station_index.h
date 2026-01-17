#ifndef DS_STATION_INDEX_H
#define DS_STATION_INDEX_H

/**
 * Index AVL des stations de recharge.
 * Accès garantis O(log n) pour insert/find/delete.
 */

typedef struct StationInfo {
    int power_kW;      /* puissance en kW */
    int price_cents;   /* tarif en centimes */
    int slots_free;    /* places libres */
    int last_ts;       /* dernière mise à jour (timestamp) */
} StationInfo;

typedef struct StationNode {
    int station_id;
    StationInfo info;
    struct StationNode* left;
    struct StationNode* right;
    int height;        /* hauteur pour équilibrage AVL */
} StationNode;

typedef struct StationIndex {
    StationNode* root;
} StationIndex;

/**
 * Initialise un index de stations vide.
 * Temps: O(1), Espace: O(1)
 */
void si_init(StationIndex* idx);

/**
 * Recherche un nœud par station_id.
 * Temps: O(log n), Espace: O(1)
 */
StationNode* si_find(StationNode* r, int id);

/**
 * Ajoute ou met à jour une station dans l'index AVL.
 * Temps: O(log n), Espace: O(log n) récursion
 */
void si_add(StationIndex* idx, int id, StationInfo in);

/**
 * Supprime une station de l'index AVL.
 * Temps: O(log n), Espace: O(log n) récursion
 * Retourne 1 si trouvé et supprimé, 0 sinon.
 */
int si_delete(StationIndex* idx, int id);

/**
 * Remplit un tableau avec les IDs en parcours in-order.
 * Temps: O(n), Espace: O(log n) récursion
 * Retourne le nombre d'IDs copiés.
 */
int si_to_array(StationNode* r, int* ids, int cap);

/**
 * Affiche l'arbre AVL en vue latérale (sideways).
 * Temps: O(n), Espace: O(log n) récursion
 */
void si_print_sideways(StationNode* r);

/**
 * Vide complètement l'index AVL.
 * Temps: O(n), Espace: O(log n) récursion
 */
void si_clear(StationIndex* idx);

/**
 * Trouve le nœud avec le station_id minimum dans l'arbre.
 * Temps: O(log n), Espace: O(1)
 * Retourne NULL si l'arbre est vide.
 */
StationNode* si_min(StationNode* r);

/**
 * Trouve le nœud avec le station_id maximum dans l'arbre.
 * Temps: O(log n), Espace: O(1)
 * Retourne NULL si l'arbre est vide.
 */
StationNode* si_max(StationNode* r);

#endif
