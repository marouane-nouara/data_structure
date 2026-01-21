#include "events/mru_manager.h"
#include <stdio.h>

/* Complexité : O(V) où V = MAX_VEH
   Initialise toutes les listes MRU */
void mru_init(MRUManager* mgr, int cap){
    mgr->capacity = cap;
    for(int i = 0; i < MAX_VEH; i++){
        ds_slist_init(&mgr->vehicle_mru[i]);
    }
}

/* Complexité : O(L) où L = MRU_CAP (typiquement petit, donc pratiquement O(1))
   Ajoute une station au MRU : supprime doublon, insère en tête, cape si nécessaire */
void mru_add_station(MRUManager* mgr, int vehicle_id, int station_id){
    if(vehicle_id < 0 || vehicle_id >= MAX_VEH) return;

    SList* mru = &mgr->vehicle_mru[vehicle_id];

    /* Supprimer la station si elle existe déjà (éviter doublons) */
    ds_slist_remove_value(mru, station_id);

    /* Insérer en tête */
    ds_slist_insert_head(mru, station_id);

    /* Caper la taille si nécessaire */
    int count = 0;
    SNode* c = mru->head;
    while(c){
        count++;
        c = c->next;
    }

    if(count > mgr->capacity){
        int dropped;
        ds_slist_remove_tail(mru, &dropped);
    }
}

/* Complexité : O(L) où L = longueur de la liste MRU
   Affiche le MRU d'un véhicule */
void mru_print(MRUManager* mgr, int vehicle_id){
    if(vehicle_id < 0 || vehicle_id >= MAX_VEH){
        printf("Vehicle %d: invalid ID\n", vehicle_id);
        return;
    }
    printf("MRU vehicle %d: ", vehicle_id);
    ds_slist_print(&mgr->vehicle_mru[vehicle_id]);
}

/* Complexité : O(V * L) où V = MAX_VEH, L = longueur moyenne des MRU
   Libère toutes les listes MRU */
void mru_clear(MRUManager* mgr){
    for(int i = 0; i < MAX_VEH; i++){
        ds_slist_clear(&mgr->vehicle_mru[i]);
    }
}
