#include "slist.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * Initialise une liste MRU avec une capacité maximale.
 * Temps: O(1), Espace: O(1)
 */
void slist_init(SList* l, size_t capacity) {
    if (!l) return;
    l->head = NULL;
    l->capacity = capacity > 0 ? capacity : 5;
    l->size = 0;
}

/**
 * Libère toute la mémoire de la liste.
 * Temps: O(n), Espace: O(1)
 */
void slist_free(SList* l) {
    if (!l) return;
    
    SNode* curr = l->head;
    while (curr) {
        SNode* next = curr->next;
        free(curr);
        curr = next;
    }
    l->head = NULL;
    l->size = 0;
}

/**
 * MRU touch: si station_id existe, le déplace en tête ; sinon l'insère en tête.
 * Si capacité atteinte, évince le dernier élément.
 * Temps: O(n) pire cas, Espace: O(1)
 */
void slist_mru_touch(SList* l, int station_id) {
    if (!l) return;
    
    // Chercher si station_id existe déjà
    SNode* prev = NULL;
    SNode* curr = l->head;
    
    while (curr) {
        if (curr->station_id == station_id) {
            // Trouvé : le retirer de sa position actuelle
            if (prev) {
                prev->next = curr->next;
            } else {
                // Déjà en tête, rien à faire
                return;
            }
            // Le réinsérer en tête
            curr->next = l->head;
            l->head = curr;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    
    // Pas trouvé : créer un nouveau nœud
    SNode* new_node = malloc(sizeof(SNode));
    if (!new_node) return;
    
    new_node->station_id = station_id;
    new_node->next = l->head;
    l->head = new_node;
    l->size++;
    
    // Vérifier la capacité et évincer le dernier si nécessaire
    if (l->size > l->capacity) {
        prev = NULL;
        curr = l->head;
        
        // Aller à l'avant-dernier
        while (curr->next) {
            prev = curr;
            curr = curr->next;
        }
        
        // Supprimer le dernier
        if (prev) {
            prev->next = NULL;
            free(curr);
            l->size--;
        }
    }
}

/**
 * Affiche la liste (ordre: plus récent -> plus ancien).
 * Temps: O(n), Espace: O(1)
 */
void slist_print(const SList* l) {
    if (!l) return;
    
    printf("[");
    SNode* curr = l->head;
    int first = 1;
    while (curr) {
        if (!first) printf(", ");
        printf("%d", curr->station_id);
        first = 0;
        curr = curr->next;
    }
    printf("]");
}
