#include "nary.h"
#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Crée un nœud de type t avec le label donné.
 * Temps: O(n) où n = strlen(label), Espace: O(n)
 */
NNode* nnode_create(NodeType t, const char* label) {
    if (!label) return NULL;
    
    NNode* node = malloc(sizeof(NNode));
    if (!node) return NULL;
    
    node->label = malloc(strlen(label) + 1);
    if (!node->label) {
        free(node);
        return NULL;
    }
    strcpy(node->label, label);
    
    node->type = t;
    node->children = NULL;
    node->child_count = 0;
    node->child_capacity = 0;
    
    node->station_ids = NULL;
    node->stations_count = 0;
    node->stations_capacity = 0;
    
    return node;
}

/**
 * Ajoute un enfant au nœud parent.
 * Temps: O(1) amorti, Espace: O(1) amorti
 */
void nnode_add_child(NNode* parent, NNode* child) {
    if (!parent || !child) return;
    
    if (parent->child_count >= parent->child_capacity) {
        int new_cap = parent->child_capacity == 0 ? 4 : parent->child_capacity * 2;
        NNode** new_children = realloc(parent->children, new_cap * sizeof(NNode*));
        if (!new_children) return;
        parent->children = new_children;
        parent->child_capacity = new_cap;
    }
    
    parent->children[parent->child_count++] = child;
}

/**
 * Ajoute un station_id au nœud de type GROUP.
 * Temps: O(1) amorti, Espace: O(1) amorti
 */
void nnode_add_station(NNode* group, int station_id) {
    if (!group) return;
    
    if (group->stations_count >= group->stations_capacity) {
        int new_cap = group->stations_capacity == 0 ? 4 : group->stations_capacity * 2;
        int* new_stations = realloc(group->station_ids, new_cap * sizeof(int));
        if (!new_stations) return;
        group->station_ids = new_stations;
        group->stations_capacity = new_cap;
    }
    
    group->station_ids[group->stations_count++] = station_id;
}

/**
 * Libère récursivement tout le sous-arbre.
 * Temps: O(n), Espace: O(h) stack recursion
 */
void nnode_free(NNode* root) {
    if (!root) return;
    
    for (int i = 0; i < root->child_count; i++) {
        nnode_free(root->children[i]);
    }
    
    free(root->label);
    free(root->children);
    free(root->station_ids);
    free(root);
}

/**
 * Convertit un type de nœud en chaîne lisible.
 * Temps: O(1), Espace: O(1)
 */
static const char* node_type_str(NodeType t) {
    switch (t) {
        case NT_COUNTRY: return "Country";
        case NT_REGION:  return "Region";
        case NT_CITY:    return "City";
        case NT_GROUP:   return "Group";
        default:         return "Unknown";
    }
}

/**
 * Affiche l'arbre en BFS (par niveaux).
 * Temps: O(n), Espace: O(w) où w = largeur max
 */
void nary_print_bfs(const NNode* root) {
    if (!root) return;
    
    Queue* q = queue_create(sizeof(NNode*));
    if (!q) return;
    
    queue_push(q, &root);
    
    printf("\n=== Arbre n-aire (BFS) ===\n");
    int level = 0;
    
    while (!queue_is_empty(q)) {
        size_t level_size = queue_size(q);
        printf("Niveau %d: ", level);
        
        for (size_t i = 0; i < level_size; i++) {
            NNode* node;
            if (!queue_pop(q, &node)) break;
            
            printf("[%s:%s", node_type_str(node->type), node->label);
            if (node->type == NT_GROUP && node->stations_count > 0) {
                printf(" stations={");
                for (int j = 0; j < node->stations_count; j++) {
                    if (j > 0) printf(",");
                    printf("%d", node->station_ids[j]);
                }
                printf("}");
            }
            printf("] ");
            
            for (int j = 0; j < node->child_count; j++) {
                queue_push(q, &node->children[j]);
            }
        }
        printf("\n");
        level++;
    }
    
    queue_destroy(q);
}

/**
 * Helper récursif pour somme des slots.
 * Temps: O(n + m), Espace: O(h)
 */
static long sum_slots_recursive(const NNode* node, StationIndex* idx) {
    if (!node || !idx) return 0;
    
    long sum = 0;
    
    // Si c'est un groupe, sommer les stations
    if (node->type == NT_GROUP) {
        for (int i = 0; i < node->stations_count; i++) {
            StationNode* sn = si_find(idx->root, node->station_ids[i]);
            if (sn) {
                sum += sn->info.slots_free;
            }
        }
    }
    
    // Parcourir les enfants
    for (int i = 0; i < node->child_count; i++) {
        sum += sum_slots_recursive(node->children[i], idx);
    }
    
    return sum;
}

/**
 * Calcule la somme des slots_free de toutes les stations du sous-arbre.
 * Temps: O(n + m) où n = nœuds, m = stations, Espace: O(h)
 */
long nary_sum_slots_subtree(const NNode* root, StationIndex* idx) {
    return sum_slots_recursive(root, idx);
}

/**
 * Helper récursif pour collecter les station_ids.
 * Temps: O(n + m), Espace: O(h)
 */
static void collect_recursive(const NNode* node, int** ids, int* count, int* capacity) {
    if (!node) return;
    
    // Si c'est un groupe, ajouter les stations
    if (node->type == NT_GROUP) {
        for (int i = 0; i < node->stations_count; i++) {
            if (*count >= *capacity) {
                int new_cap = *capacity == 0 ? 16 : *capacity * 2;
                int* new_ids = realloc(*ids, new_cap * sizeof(int));
                if (!new_ids) return;
                *ids = new_ids;
                *capacity = new_cap;
            }
            (*ids)[(*count)++] = node->station_ids[i];
        }
    }
    
    // Parcourir les enfants
    for (int i = 0; i < node->child_count; i++) {
        collect_recursive(node->children[i], ids, count, capacity);
    }
}

/**
 * Collecte tous les station_ids du sous-arbre (malloc, caller free).
 * Temps: O(n + m), Espace: O(m)
 */
int* nary_collect_station_ids(const NNode* root, int* out_n) {
    if (!root || !out_n) return NULL;
    
    int* ids = NULL;
    int count = 0;
    int capacity = 0;
    
    collect_recursive(root, &ids, &count, &capacity);
    
    *out_n = count;
    return ids;
}
