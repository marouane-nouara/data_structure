#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

/**
 * Queue générique FIFO par copie de bytes.
 * Stocke des éléments de taille elem_size fixée à la création.
 * Big-O: O(1) pour push/pop, O(n) espace.
 */

typedef struct QueueNode {
    void* data;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode* head;
    QueueNode* tail;
    size_t elem_size;
    size_t count;
} Queue;

/**
 * Crée une queue pour éléments de taille elem_size.
 * Temps: O(1), Espace: O(1)
 * Retourne NULL en cas d'échec d'allocation.
 */
Queue* queue_create(size_t elem_size);

/**
 * Détruit la queue et libère toute la mémoire.
 * Temps: O(n), Espace: O(1)
 */
void queue_destroy(Queue* q);

/**
 * Ajoute un élément (copie elem_size bytes depuis elem).
 * Temps: O(1), Espace: O(1) par élément
 * Retourne 1 en cas de succès, 0 en cas d'échec.
 */
int queue_push(Queue* q, const void* elem);

/**
 * Retire et copie l'élément en tête dans out_elem.
 * Temps: O(1), Espace: O(1)
 * Retourne 1 en cas de succès, 0 si queue vide ou NULL.
 */
int queue_pop(Queue* q, void* out_elem);

/**
 * Vérifie si la queue est vide.
 * Temps: O(1), Espace: O(1)
 * Retourne 1 si vide, 0 sinon.
 */
int queue_is_empty(const Queue* q);

/**
 * Retourne le nombre d'éléments dans la queue.
 * Temps: O(1), Espace: O(1)
 */
size_t queue_size(const Queue* q);

#endif
