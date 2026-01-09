#include "stack.h"
#include <stdlib.h>

/**
 * Initialise une pile vide.
 * Temps: O(1), Espace: O(1)
 */
void stack_init(Stack* s) {
    if (!s) return;
    s->top = NULL;
}

/**
 * Libère toute la mémoire de la pile.
 * Temps: O(n), Espace: O(1)
 */
void stack_free(Stack* s) {
    if (!s) return;
    
    StackNode* curr = s->top;
    while (curr) {
        StackNode* next = curr->next;
        free(curr);
        curr = next;
    }
    s->top = NULL;
}

/**
 * Empile une valeur.
 * Temps: O(1), Espace: O(1) par élément
 */
int stack_push(Stack* s, int v) {
    if (!s) return 0;
    
    StackNode* node = malloc(sizeof(StackNode));
    if (!node) return 0;
    
    node->value = v;
    node->next = s->top;
    s->top = node;
    return 1;
}

/**
 * Dépile une valeur dans out.
 * Temps: O(1), Espace: O(1)
 */
int stack_pop(Stack* s, int* out) {
    if (!s || !s->top || !out) return 0;
    
    StackNode* node = s->top;
    *out = node->value;
    s->top = node->next;
    free(node);
    return 1;
}

/**
 * Vérifie si la pile est vide.
 * Temps: O(1), Espace: O(1)
 */
int stack_is_empty(const Stack* s) {
    return !s || s->top == NULL;
}
