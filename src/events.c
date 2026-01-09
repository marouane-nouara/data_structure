#include "events.h"

/**
 * Dataset d'événements pour la démonstration.
 * Plusieurs véhicules (101-105) et stations (1-12).
 * Temps variés pour simuler une journée.
 */
static const Event DATASET[] = {
    // Véhicule 101
    {100, 101, 1, ACT_PLUG},
    {150, 101, 1, ACT_UNPLUG},
    {200, 101, 3, ACT_PLUG},
    {300, 101, 3, ACT_UNPLUG},
    {350, 101, 5, ACT_PLUG},
    
    // Véhicule 102
    {120, 102, 2, ACT_PLUG},
    {180, 102, 2, ACT_UNPLUG},
    {250, 102, 4, ACT_PLUG},
    {320, 102, 4, ACT_UNPLUG},
    {400, 102, 6, ACT_PLUG},
    {500, 102, 6, ACT_UNPLUG},
    {550, 102, 8, ACT_PLUG},
    
    // Véhicule 103
    {110, 103, 7, ACT_PLUG},
    {160, 103, 7, ACT_UNPLUG},
    {220, 103, 9, ACT_PLUG},
    {280, 103, 9, ACT_FAULT},  // Panne !
    {330, 103, 10, ACT_PLUG},
    {450, 103, 10, ACT_UNPLUG},
    
    // Véhicule 104
    {130, 104, 1, ACT_PLUG},
    {190, 104, 1, ACT_UNPLUG},
    {240, 104, 2, ACT_PLUG},
    {310, 104, 2, ACT_UNPLUG},
    {360, 104, 11, ACT_PLUG},
    {480, 104, 11, ACT_UNPLUG},
    
    // Véhicule 105
    {140, 105, 12, ACT_PLUG},
    {210, 105, 12, ACT_UNPLUG},
    {260, 105, 5, ACT_PLUG},
    {340, 105, 5, ACT_UNPLUG},
    {420, 105, 8, ACT_PLUG},
    {520, 105, 8, ACT_UNPLUG},
};

static const int DATASET_SIZE = sizeof(DATASET) / sizeof(DATASET[0]);

/**
 * Remplit la queue avec un dataset d'événements de test.
 * Temps: O(n) où n = nombre d'events, Espace: O(n)
 */
void events_enqueue_dataset(Queue* q) {
    if (!q) return;
    
    for (int i = 0; i < DATASET_SIZE; i++) {
        queue_push(q, &DATASET[i]);
    }
}

/**
 * Retourne une chaîne lisible pour une action.
 * Temps: O(1), Espace: O(1)
 */
const char* action_to_string(Action a) {
    switch (a) {
        case ACT_PLUG:   return "PLUG";
        case ACT_UNPLUG: return "UNPLUG";
        case ACT_FAULT:  return "FAULT";
        default:         return "UNKNOWN";
    }
}
