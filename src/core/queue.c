#include "core/queue.h"
#include <stdlib.h>

/* Complexité : O(1) temps, O(1) espace
   Initialise une file vide */
void q_init(Queue* q){ q->head=q->tail=0; }

/* Complexité : O(1) temps, O(1) espace
   Vérifie si la file est vide */
int  q_is_empty(Queue* q){ return q->head==0; }

/* Complexité : O(1) temps, O(1) espace
   Ajout en queue de la file FIFO */
int  q_enqueue(Queue* q, Event e){
    QNode* n=(QNode*)malloc(sizeof*n); if(!n) return 0;
    n->e=e; n->next=0;
    if(!q->tail) q->head=q->tail=n; else { q->tail->next=n; q->tail=n; }
    return 1;
}

/* Complexité : O(1) temps, O(1) espace
   Retrait en tête de la file FIFO */
int  q_dequeue(Queue* q, Event* out){
    QNode* h=q->head; if(!h) return 0; if(out) *out=h->e;
    q->head=h->next; if(!q->head) q->tail=0; free(h); return 1;
}

/* Complexité : O(n) temps, O(1) espace
   Libération de tous les nœuds de la file */
void q_clear(Queue* q){ Event dump; while(q_dequeue(q,&dump)){} }
