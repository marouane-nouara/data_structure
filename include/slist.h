#ifndef SLIST_H
#define SLIST_H

#include <stddef.h>

/**
 * Liste simplement chaînée head-only pour MRU (Most Recently Used).
 * Stocke des station_id (int) sans doublons, avec capacité bornée.
 * Big-O: Touch O(n), Print O(n), Espace O(capacity).
 */

typedef struct SNode {
    int station_id;
    struct SNode* next;
} SNode;

typedef struct SList {
    SNode* head;
    size_t capacity;
    size_t size;
} SList;

/**
 * Initialise une liste MRU avec une capacité maximale.
 * Temps: O(1), Espace: O(1)
 */
void slist_init(SList* l, size_t capacity);

/**
 * Libère toute la mémoire de la liste.
 * Temps: O(n), Espace: O(1)
 */
void slist_free(SList* l);

/**
 * MRU touch: si station_id existe, le déplace en tête ; sinon l'insère en tête.
 * Si capacité atteinte, évince le dernier élément.
 * Temps: O(n) pire cas, Espace: O(1)
 */
void slist_mru_touch(SList* l, int station_id);

/**
 * Affiche la liste (ordre: plus récent -> plus ancien).
 * Temps: O(n), Espace: O(1)
 */
void slist_print(const SList* l);

#endif
