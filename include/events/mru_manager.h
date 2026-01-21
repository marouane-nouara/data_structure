#ifndef DS_MRU_MANAGER_H
#define DS_MRU_MANAGER_H

#include "core/slist.h"

#define MAX_VEH 100
#define MRU_CAP 5

/* Structure pour gérer les MRU de tous les véhicules */
typedef struct MRUManager {
    SList vehicle_mru[MAX_VEH];
    int capacity;  /* Capacité max de chaque MRU */
} MRUManager;

/* Initialise le gestionnaire MRU */
void mru_init(MRUManager* mgr, int cap);

/* Ajoute une station au MRU d'un véhicule (évite doublons, cape la taille) */
void mru_add_station(MRUManager* mgr, int vehicle_id, int station_id);

/* Affiche le MRU d'un véhicule */
void mru_print(MRUManager* mgr, int vehicle_id);

/* Libère toutes les ressources */
void mru_clear(MRUManager* mgr);

#endif
