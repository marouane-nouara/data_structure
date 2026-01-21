#include "core/stack.h"
#include <stdlib.h>

/* Complexité : O(1) temps, O(1) espace
   Initialise une pile vide */
void st_init(Stack* s){ s->top=0; }

/* Complexité : O(1) temps, O(1) espace
   Empile une valeur au sommet */
int  st_push(Stack* s, int v){
    StNode* n=(StNode*)malloc(sizeof*n); if(!n) return 0;
    n->v=v; n->next=s->top; s->top=n; return 1;
}

/* Complexité : O(1) temps, O(1) espace
   Dépile et retourne la valeur au sommet */
int  st_pop(Stack* s, int* out){
    StNode* t=s->top; if(!t) return 0; if(out) *out=t->v; s->top=t->next; free(t); return 1;
}

/* Complexité : O(1) temps, O(1) espace
   Vérifie si la pile est vide */
int  st_is_empty(Stack* s){ return s->top==0; }

/* Complexité : O(n) temps, O(1) espace
   Libération de tous les nœuds de la pile */
void st_clear(Stack* s){ int tmp; while(st_pop(s,&tmp)){} }
