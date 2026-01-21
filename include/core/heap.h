#ifndef DS_HEAP_H
#define DS_HEAP_H

typedef struct HeapItem {
    int score;       /* Score composite pour classement */
    int station_id;  /* ID de la station */
} HeapItem;

typedef struct MinHeap {
    HeapItem* data;  /* Tableau dynamique */
    int size;        /* Nombre d'éléments */
    int capacity;    /* Capacité allouée */
} MinHeap;

void heap_init(MinHeap* h, int cap);          /* O(1) */
int  heap_is_empty(MinHeap* h);               /* O(1) */
int  heap_is_full(MinHeap* h);                /* O(1) */
int  heap_push(MinHeap* h, HeapItem item);    /* O(log k) */
int  heap_pop(MinHeap* h, HeapItem* out);     /* O(log k) */
HeapItem* heap_peek(MinHeap* h);              /* O(1) */
void heap_clear(MinHeap* h);                  /* O(1) */

#endif
