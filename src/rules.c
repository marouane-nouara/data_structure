#include "rules.h"
#include "stack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Évalue une expression postfix sur une station.
 * tokens: tableau de chaînes (tokens déjà séparés)
 * ntokens: nombre de tokens
 * s: StationInfo sur laquelle évaluer
 * 
 * Opérateurs supportés:
 *   - Comparaisons: >= <= > < == !=
 *   - Logiques: && || !
 * Opérandes:
 *   - "slots" -> s->slots_free
 *   - "power" -> s->power_kW
 *   - "price" -> s->price_cents
 *   - Entiers (ex: "50", "250")
 * 
 * Retourne: 1 si expression vraie, 0 sinon ou en cas d'erreur.
 * Temps: O(ntokens), Espace: O(ntokens) pire cas
 */
int rules_eval_postfix(const char** tokens, int ntokens, const StationInfo* s) {
    if (!tokens || !s || ntokens <= 0) return 0;
    
    Stack stack;
    stack_init(&stack);
    
    for (int i = 0; i < ntokens; i++) {
        const char* tok = tokens[i];
        
        // Opérateurs de comparaison
        if (strcmp(tok, ">=") == 0 || strcmp(tok, "<=") == 0 ||
            strcmp(tok, ">") == 0  || strcmp(tok, "<") == 0 ||
            strcmp(tok, "==") == 0 || strcmp(tok, "!=") == 0) {
            int b, a;
            if (!stack_pop(&stack, &b) || !stack_pop(&stack, &a)) {
                #ifdef DEBUG
                fprintf(stderr, "Erreur: pile insuffisante pour %s\n", tok);
                #endif
                stack_free(&stack);
                return 0;
            }
            int res = 0;
            if (strcmp(tok, ">=") == 0) res = (a >= b);
            else if (strcmp(tok, "<=") == 0) res = (a <= b);
            else if (strcmp(tok, ">") == 0)  res = (a > b);
            else if (strcmp(tok, "<") == 0)  res = (a < b);
            else if (strcmp(tok, "==") == 0) res = (a == b);
            else if (strcmp(tok, "!=") == 0) res = (a != b);
            
            stack_push(&stack, res ? 1 : 0);
        }
        // Opérateurs logiques
        else if (strcmp(tok, "&&") == 0) {
            int b, a;
            if (!stack_pop(&stack, &b) || !stack_pop(&stack, &a)) {
                #ifdef DEBUG
                fprintf(stderr, "Erreur: pile insuffisante pour &&\n");
                #endif
                stack_free(&stack);
                return 0;
            }
            stack_push(&stack, (a && b) ? 1 : 0);
        }
        else if (strcmp(tok, "||") == 0) {
            int b, a;
            if (!stack_pop(&stack, &b) || !stack_pop(&stack, &a)) {
                #ifdef DEBUG
                fprintf(stderr, "Erreur: pile insuffisante pour ||\n");
                #endif
                stack_free(&stack);
                return 0;
            }
            stack_push(&stack, (a || b) ? 1 : 0);
        }
        else if (strcmp(tok, "!") == 0) {
            int a;
            if (!stack_pop(&stack, &a)) {
                #ifdef DEBUG
                fprintf(stderr, "Erreur: pile insuffisante pour !\n");
                #endif
                stack_free(&stack);
                return 0;
            }
            stack_push(&stack, a ? 0 : 1);
        }
        // Attributs
        else if (strcmp(tok, "slots") == 0) {
            stack_push(&stack, s->slots_free);
        }
        else if (strcmp(tok, "power") == 0) {
            stack_push(&stack, s->power_kW);
        }
        else if (strcmp(tok, "price") == 0) {
            stack_push(&stack, s->price_cents);
        }
        // Entier
        else {
            char* endptr;
            long val = strtol(tok, &endptr, 10);
            if (*endptr == '\0') {
                // C'est un entier valide
                stack_push(&stack, (int)val);
            } else {
                #ifdef DEBUG
                fprintf(stderr, "Erreur: token inconnu '%s'\n", tok);
                #endif
                stack_free(&stack);
                return 0;
            }
        }
    }
    
    int result = 0;
    if (!stack_pop(&stack, &result) || !stack_is_empty(&stack)) {
        #ifdef DEBUG
        fprintf(stderr, "Erreur: pile invalide à la fin de l'évaluation\n");
        #endif
        stack_free(&stack);
        return 0;
    }
    
    stack_free(&stack);
    return result ? 1 : 0;
}
