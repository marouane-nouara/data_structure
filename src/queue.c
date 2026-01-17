#include "queue.h"
#include <stdlib.h>
#include <string.h>

/**
 * Crée une queue pour éléments de taille elem_size.
 * Temps: O(1), Espace: O(1)
 */
Queue* queue_create(size_t elem_size) {
    if (elem_size == 0) return NULL;
    
    Queue* q = malloc(sizeof(Queue));
    if (!q) return NULL;
    
    q->head = NULL;
    q->tail = NULL;
    q->elem_size = elem_size;
    q->count = 0;
    return q;
}

/**
 * Détruit la queue et libère toute la mémoire.
 * Temps: O(n), Espace: O(1)
 */
void queue_destroy(Queue* q) {
    if (!q) return;
    
    QueueNode* curr = q->head;
    while (curr) {
        QueueNode* next = curr->next;
        free(curr->data);
        free(curr);
        curr = next;
    }
    free(q);
}

/**
 * Ajoute un élément (copie elem_size bytes depuis elem).
 * Temps: O(1), Espace: O(1) par élément
 */
int queue_push(Queue* q, const void* elem) {
    if (!q || !elem) return 0;
    
    QueueNode* node = malloc(sizeof(QueueNode));
    if (!node) return 0;

    // Allouer l'espace pour copier l'élément (taille fixée à la création de la queue)
    node->data = malloc(q->elem_size);
    if (!node->data) {
        free(node);
        return 0;
    }

    // Copier les bytes de l'élément source dans le nœud (copie profonde)
    memcpy(node->data, elem, q->elem_size);
    node->next = NULL;

    // Ajouter en queue : si la queue n'est pas vide, lier à l'ancien tail
    // Sinon, c'est le premier élément, donc head = tail = node
    if (q->tail) {
        q->tail->next = node;
    } else {
        q->head = node;
    }
    q->tail = node;
    q->count++;
    return 1;
}

/**
 * Retire et copie l'élément en tête dans out_elem.
 * Temps: O(1), Espace: O(1)
 */
int queue_pop(Queue* q, void* out_elem) {
    if (!q || !q->head || !out_elem) return 0;
    
    QueueNode* node = q->head;
    memcpy(out_elem, node->data, q->elem_size);
    
    q->head = node->next;
    if (!q->head) {
        q->tail = NULL;
    }
    
    free(node->data);
    free(node);
    q->count--;
    return 1;
}

/**
 * Vérifie si la queue est vide.
 * Temps: O(1), Espace: O(1)
 */
int queue_is_empty(const Queue* q) {
    return !q || q->head == NULL;
}

/**
 * Retourne le nombre d'éléments dans la queue.
 * Temps: O(1), Espace: O(1)
 */
size_t queue_size(const Queue* q) {
    return q ? q->count : 0;
}
