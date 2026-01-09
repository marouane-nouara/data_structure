#ifndef EVENTS_H
#define EVENTS_H

#include "queue.h"

/**
 * Modèle d'événements pour le système de recharge.
 */

typedef enum Action {
    ACT_PLUG,
    ACT_UNPLUG,
    ACT_FAULT
} Action;

typedef struct Event {
    int ts;          // timestamp
    int vehicle_id;  // identifiant véhicule
    int station_id;  // identifiant station
    Action action;   // type d'événement
} Event;

/**
 * Remplit la queue avec un dataset d'événements de test.
 * Temps: O(n) où n = nombre d'events, Espace: O(n)
 */
void events_enqueue_dataset(Queue* q);

/**
 * Retourne une chaîne lisible pour une action.
 * Temps: O(1), Espace: O(1)
 */
const char* action_to_string(Action a);

#endif
