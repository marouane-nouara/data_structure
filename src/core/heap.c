#include "core/heap.h"
#include <stdlib.h>

/* Complexité : O(1) temps, O(k) espace
   Initialise un min-heap avec capacité fixe */
void heap_init(MinHeap* h, int cap){
    h->data = (HeapItem*)malloc(sizeof(HeapItem) * cap);
    h->size = 0;
    h->capacity = cap;
}

/* Complexité : O(1) - Vérifie si le tas est vide */
int heap_is_empty(MinHeap* h){
    return h->size == 0;
}

/* Complexité : O(1) - Vérifie si le tas est plein */
int heap_is_full(MinHeap* h){
    return h->size == h->capacity;
}

/* Complexité : O(1) - Retourne le minimum sans le retirer */
HeapItem* heap_peek(MinHeap* h){
    if(heap_is_empty(h)) return 0;
    return &h->data[0];
}

/* Échange deux éléments */
static void swap(HeapItem* a, HeapItem* b){
    HeapItem tmp = *a;
    *a = *b;
    *b = tmp;
}

/* Remonte un élément dans le tas (heapify-up) */
static void heapify_up(MinHeap* h, int idx){
    while(idx > 0){
        int parent = (idx - 1) / 2;
        if(h->data[idx].score >= h->data[parent].score) break;
        swap(&h->data[idx], &h->data[parent]);
        idx = parent;
    }
}

/* Descend un élément dans le tas (heapify-down) */
static void heapify_down(MinHeap* h, int idx){
    while(1){
        int smallest = idx;
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;

        if(left < h->size && h->data[left].score < h->data[smallest].score)
            smallest = left;
        if(right < h->size && h->data[right].score < h->data[smallest].score)
            smallest = right;

        if(smallest == idx) break;
        swap(&h->data[idx], &h->data[smallest]);
        idx = smallest;
    }
}

/* Complexité : O(log k) temps où k = taille du tas
   Insertion avec heapify-up pour maintenir la propriété min-heap */
int heap_push(MinHeap* h, HeapItem item){
    if(!h->data) return 0;

    if(heap_is_full(h)){
        /* Si le tas est plein et le nouvel élément est plus grand que le min,
           on remplace le min par le nouvel élément */
        if(item.score > h->data[0].score){
            h->data[0] = item;
            heapify_down(h, 0);
        }
        return 1;
    }

    /* Insertion normale */
    h->data[h->size] = item;
    heapify_up(h, h->size);
    h->size++;
    return 1;
}

/* Complexité : O(log k) temps
   Retire le minimum avec heapify-down */
int heap_pop(MinHeap* h, HeapItem* out){
    if(heap_is_empty(h)) return 0;

    if(out) *out = h->data[0];
    h->size--;
    if(h->size > 0){
        h->data[0] = h->data[h->size];
        heapify_down(h, 0);
    }
    return 1;
}

/* Complexité : O(1) temps
   Libère la mémoire du tas */
void heap_clear(MinHeap* h){
    if(h->data){
        free(h->data);
        h->data = 0;
    }
    h->size = 0;
    h->capacity = 0;
}
