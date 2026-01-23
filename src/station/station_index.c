#include "station/station_index.h"
#include <stdlib.h>
#include <stdio.h>

/* Complexité : O(1) - Retourne la hauteur d'un nœud */
static int h(StationNode* n){ return n? n->height : -1; }

/* Complexité : O(1) - Met à jour la hauteur d'un nœud */
static void upd(StationNode* n){ int hl=h(n->left), hr=h(n->right); n->height=(hl>hr?hl:hr)+1; }

/* Complexité : O(1) temps, O(1) espace - Crée un nouveau nœud */
static StationNode* mk(int id, StationInfo in){
    StationNode* n=(StationNode*)malloc(sizeof*n); if(!n) return 0;
    n->station_id=id; n->info=in; n->left=n->right=0; n->height=0; return n;
}

/* Complexité : O(1) - Rotation droite pour rééquilibrage AVL */
static StationNode* rotR(StationNode* y){ StationNode* x=y->left; StationNode* t2=x->right; x->right=y; y->left=t2; upd(y); upd(x); return x; }

/* Complexité : O(1) - Rotation gauche pour rééquilibrage AVL */
static StationNode* rotL(StationNode* x){ StationNode* y=x->right; StationNode* t2=y->left; y->left=x; x->right=t2; upd(x); upd(y); return y; }

/* Complexité : O(1) - Rééquilibre un nœud AVL avec rotations si nécessaire */
static StationNode* rebalance(StationNode* n){
    upd(n);
    int bf=h(n->left)-h(n->right);
    if(bf>1){ if(h(n->left->right)>h(n->left->left)) n->left=rotL(n->left); return rotR(n); }
    if(bf<-1){ if(h(n->right->left)>h(n->right->right)) n->right=rotR(n->right); return rotL(n); }
    return n;
}

/* Complexité : O(1) temps, O(1) espace - Initialise l'index vide */
void si_init(StationIndex* idx){ idx->root=0; }

/* Complexité : O(log n) temps, O(1) espace - Recherche itérative dans l'AVL */
StationNode* si_find(StationNode* r, int id){
    while(r){ if(id<r->station_id) r=r->left; else if(id>r->station_id) r=r->right; else return r; } return 0;
}

/* Complexité : O(log n) temps, O(log n) espace (pile récursive)
   Insertion récursive avec rééquilibrage AVL */
static StationNode* insert_rec(StationNode* r, int id, StationInfo in){
    if(!r) return mk(id,in);
    if(id<r->station_id) r->left=insert_rec(r->left,id,in);
    else if(id>r->station_id) r->right=insert_rec(r->right,id,in);
    else { r->info=in; return r; }
    return rebalance(r);
}

/* Complexité : O(log n) temps, O(log n) espace - Ajout dans l'AVL */
void si_add(StationIndex* idx, int id, StationInfo in){ idx->root=insert_rec(idx->root,id,in); }

/* Complexité : O(log n) - Trouve le nœud minimum (successeur) */
static StationNode* min_node(StationNode* r){ StationNode* c=r; while(c&&c->left) c=c->left; return c; }

/* Complexité : O(log n) temps, O(log n) espace (pile récursive)
   Suppression récursive avec rééquilibrage AVL */
static StationNode* delete_rec(StationNode* r, int id, int* found){
    if(!r) return 0;
    if(id<r->station_id) r->left=delete_rec(r->left,id,found);
    else if(id>r->station_id) r->right=delete_rec(r->right,id,found);
    else{
        *found=1;
        if(!r->left && !r->right){ free(r); return 0; }
        else if(!r->left){ StationNode* t=r->right; free(r); return t; }
        else if(!r->right){ StationNode* t=r->left;  free(r); return t; }
        else { StationNode* s=min_node(r->right); r->station_id=s->station_id; r->info=s->info; r->right=delete_rec(r->right,s->station_id,found); }
    }
    return rebalance(r);
}

/* Complexité : O(log n) temps, O(log n) espace - Suppression d'un nœud */
int si_delete(StationIndex* idx, int id){ int f=0; idx->root=delete_rec(idx->root,id,&f); return f; }

/* Complexité : O(n) temps, O(log n) espace (pile récursive)
   Parcours in-order pour remplir un tableau d'IDs triés */
int si_to_array(StationNode* r, int* ids, int cap){
    if(!r || cap<=0) return 0;
    int w=0, wl=si_to_array(r->left, ids, cap);
    w+=wl; if(w<cap){ ids[w++]=r->station_id; }
    if(w<cap){ int wr=si_to_array(r->right, ids+w, cap-w); w+=wr; }
    return w;
}

/* Complexité : O(n) temps, O(log n) espace (pile récursive)
   Libération post-order de tous les nœuds */
static void free_post(StationNode* r){ if(!r) return; free_post(r->left); free_post(r->right); free(r); }

/* Complexité : O(n) temps, O(log n) espace - Libère tout l'index */
void si_clear(StationIndex* idx){ free_post(idx->root); idx->root=0; }

/* Complexité : O(n) temps, O(log n) espace
   Affichage sideways de l'arbre pour débogage */
void si_print_sideways(StationNode* r){
    static int depth=0; if(!r) return;
    depth++; si_print_sideways(r->right);
    for(int i=1;i<depth;i++) printf("    ");
    printf("%d(h=%d) P=%dKW Price=%dc Slots=%d\n", r->station_id, r->height, r->info.power_kW, r->info.price_cents, r->info.slots_free);
    si_print_sideways(r->left); depth--;
}
