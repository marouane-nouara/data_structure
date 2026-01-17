#include "dlist.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * Initialise une liste doublement chaînée vide.
 * Temps: O(1), Espace: O(1)
 */
void dlist_init(DList* l) {
    if (!l) return;
    l->head = NULL;
    l->tail = NULL;
    l->size = 0;
}

/**
 * Libère toute la mémoire de la liste.
 * Temps: O(n), Espace: O(1)
 */
void dlist_free(DList* l) {
    if (!l) return;
    
    DNode* curr = l->head;
    while (curr) {
        DNode* next = curr->next;
        free(curr);
        curr = next;
    }
    l->head = NULL;
    l->tail = NULL;
    l->size = 0;
}

/**
 * Ajoute un véhicule en queue de la liste.
 * Temps: O(1), Espace: O(1)
 * Retourne un pointeur vers le nœud créé, NULL en cas d'échec.
 */
DNode* dlist_push_back(DList* l, int vehicle_id) {
    if (!l) return NULL;
    
    DNode* node = malloc(sizeof(DNode));
    if (!node) return NULL;
    
    node->vehicle_id = vehicle_id;
    node->prev = l->tail;
    node->next = NULL;
    
    if (l->tail) {
        l->tail->next = node;
    } else {
        // Liste vide, head et tail pointent vers le même nœud
        l->head = node;
    }
    l->tail = node;
    l->size++;
    
    return node;
}

/**
 * Retire un nœud spécifique de la liste (O(1) avec pointeur).
 * Temps: O(1), Espace: O(1)
 * Retourne 1 si succès, 0 si nœud NULL ou liste vide.
 */
int dlist_remove(DList* l, DNode* node) {
    if (!l || !node) return 0;
    
    // Mettre à jour les pointeurs des voisins
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        // C'est le premier élément
        l->head = node->next;
    }
    
    if (node->next) {
        node->next->prev = node->prev;
    } else {
        // C'est le dernier élément
        l->tail = node->prev;
    }
    
    free(node);
    l->size--;
    
    return 1;
}

/**
 * Retire le premier véhicule de la liste.
 * Temps: O(1), Espace: O(1)
 * Retourne le vehicle_id, -1 si liste vide.
 */
int dlist_pop_front(DList* l) {
    if (!l || !l->head) return -1;
    
    DNode* node = l->head;
    int vehicle_id = node->vehicle_id;
    
    l->head = node->next;
    if (l->head) {
        l->head->prev = NULL;
    } else {
        // Liste maintenant vide
        l->tail = NULL;
    }
    
    free(node);
    l->size--;
    
    return vehicle_id;
}

/**
 * Vérifie si la liste est vide.
 * Temps: O(1), Espace: O(1)
 * Retourne 1 si vide, 0 sinon.
 */
int dlist_is_empty(const DList* l) {
    return !l || l->head == NULL;
}

/**
 * Retourne le nombre d'éléments dans la liste.
 * Temps: O(1), Espace: O(1)
 */
size_t dlist_size(const DList* l) {
    return l ? l->size : 0;
}

/**
 * Affiche la liste (ordre: head -> tail).
 * Temps: O(n), Espace: O(1)
 */
void dlist_print(const DList* l) {
    if (!l) return;
    
    printf("[");
    DNode* curr = l->head;
    int first = 1;
    while (curr) {
        if (!first) printf(", ");
        printf("%d", curr->vehicle_id);
        first = 0;
        curr = curr->next;
    }
    printf("]");
}
