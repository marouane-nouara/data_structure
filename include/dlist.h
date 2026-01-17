#ifndef DLIST_H
#define DLIST_H

#include <stddef.h>

/**
 * Liste doublement chaînée pour files d'attente locales par station.
 * Permet retrait en O(1) avec pointeur direct.
 * Big-O: Insertion O(1), Suppression O(1), Parcours O(n).
 */

typedef struct DNode {
    int vehicle_id;
    struct DNode* prev;
    struct DNode* next;
} DNode;

typedef struct DList {
    DNode* head;
    DNode* tail;
    size_t size;
} DList;

/**
 * Initialise une liste doublement chaînée vide.
 * Temps: O(1), Espace: O(1)
 */
void dlist_init(DList* l);

/**
 * Libère toute la mémoire de la liste.
 * Temps: O(n), Espace: O(1)
 */
void dlist_free(DList* l);

/**
 * Ajoute un véhicule en queue de la liste.
 * Temps: O(1), Espace: O(1)
 * Retourne un pointeur vers le nœud créé, NULL en cas d'échec.
 */
DNode* dlist_push_back(DList* l, int vehicle_id);

/**
 * Retire un nœud spécifique de la liste (O(1) avec pointeur).
 * Temps: O(1), Espace: O(1)
 * Retourne 1 si succès, 0 si nœud NULL ou liste vide.
 */
int dlist_remove(DList* l, DNode* node);

/**
 * Retire le premier véhicule de la liste.
 * Temps: O(1), Espace: O(1)
 * Retourne le vehicle_id, -1 si liste vide.
 */
int dlist_pop_front(DList* l);

/**
 * Vérifie si la liste est vide.
 * Temps: O(1), Espace: O(1)
 * Retourne 1 si vide, 0 sinon.
 */
int dlist_is_empty(const DList* l);

/**
 * Retourne le nombre d'éléments dans la liste.
 * Temps: O(1), Espace: O(1)
 */
size_t dlist_size(const DList* l);

/**
 * Affiche la liste (ordre: head -> tail).
 * Temps: O(n), Espace: O(1)
 */
void dlist_print(const DList* l);

#endif
