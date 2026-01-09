#ifndef STACK_H
#define STACK_H

/**
 * Pile d'entiers pour évaluateur postfix.
 * Stocke des int (valeurs et booléens 0/1).
 * Big-O: O(1) pour push/pop, O(n) espace.
 */

typedef struct StackNode {
    int value;
    struct StackNode* next;
} StackNode;

typedef struct Stack {
    StackNode* top;
} Stack;

/**
 * Initialise une pile vide.
 * Temps: O(1), Espace: O(1)
 */
void stack_init(Stack* s);

/**
 * Libère toute la mémoire de la pile.
 * Temps: O(n), Espace: O(1)
 */
void stack_free(Stack* s);

/**
 * Empile une valeur.
 * Temps: O(1), Espace: O(1) par élément
 * Retourne 1 en cas de succès, 0 en cas d'échec.
 */
int stack_push(Stack* s, int v);

/**
 * Dépile une valeur dans out.
 * Temps: O(1), Espace: O(1)
 * Retourne 1 en cas de succès, 0 si pile vide ou NULL.
 */
int stack_pop(Stack* s, int* out);

/**
 * Vérifie si la pile est vide.
 * Temps: O(1), Espace: O(1)
 * Retourne 1 si vide, 0 sinon.
 */
int stack_is_empty(const Stack* s);

#endif
