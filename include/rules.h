#ifndef RULES_H
#define RULES_H

#include "station_index.h"

/**
 * Évaluateur de règles postfix pour filtrage de stations.
 * Supporte les opérateurs de comparaison et logiques.
 */

/**
 * Évalue une expression postfix sur une station.
 * 
 * tokens: tableau de chaînes (tokens déjà séparés)
 * ntokens: nombre de tokens
 * s: StationInfo sur laquelle évaluer l'expression
 * 
 * Opérateurs supportés:
 *   - Comparaisons: >= <= > < == !=
 *   - Logiques: && || !
 * 
 * Opérandes:
 *   - "slots" -> s->slots_free
 *   - "power" -> s->power_kW
 *   - "price" -> s->price_cents
 *   - Entiers (ex: "50", "250")
 * 
 * Retourne: 1 si expression vraie, 0 sinon ou en cas d'erreur.
 * Temps: O(ntokens), Espace: O(ntokens) pire cas
 */
int rules_eval_postfix(const char** tokens, int ntokens, const StationInfo* s);

#endif
