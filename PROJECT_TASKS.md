# ChargeCraft - Suivi des Tâches

Ce document suit l'état d'avancement du projet ChargeCraft selon les exigences du document `ChargeCraft_V0.pdf`.

**IMPORTANT** : Ce fichier distingue clairement :
- Ce qui existait déjà dans le dépôt initial
- Ce qui a été réellement implémenté par l'équipe
- Ce qui reste à faire selon le « Travail à réaliser » du PDF

---

## Table des matières

- [État global du projet](#état-global-du-projet)
- [Module 1 : Ingestion & Modèle d'événements](#module-1--ingestion--modèle-dévénements)
- [Module 2 : Index "station" en AVL](#module-2--index-station-en-avl)
- [Module 3 : Historiques & Files Locales](#module-3--historiques--files-locales)
- [Module 4 : Règles de Filtrage (Moteur Postfix)](#module-4--règles-de-filtrage-moteur-postfix)
- [Module 5 : Hiérarchie Géographique (Arbre N-aire)](#module-5--hiérarchie-géographique-arbre-n-aire)
- [Module 6 : Requêtes "Utiles" (Démonstration)](#module-6--requêtes-utiles-démonstration)
- [Module 7 : Qualité, Robustesse, Complexités](#module-7--qualité-robustesse-complexités)
- [Module 8 : Chargeurs de Données (Addendum)](#module-8--chargeurs-de-données-addendum)
- [Structures de Données de Support](#structures-de-données-de-support-focus-module-actuel)

---

## État global du projet

### Résumé

- **Fonctionnalités préexistantes dans le dépôt** : OUI
  - La majorité des fonctionnalités demandées par le PDF existent déjà dans le dépôt initial
  - Structures de données de support (SList, Queue, Stack) : complètes
  - Index AVL des stations : implémenté
  - Arbre n-aire : implémenté
  - Évaluateur de règles postfix : implémenté
  - Requêtes Top-N : implémentées
  - Chargeurs CSV/JSON : fichiers présents (contenu à vérifier)

- **Fonctionnalités réellement implémentées par l'équipe** : AUCUNE
  - Aucune nouvelle fonctionnalité n'a été implémentée

- **Travail à réaliser restant** : OUI
  - Vérification systématique des autres cas limites (Module 7)
  - Vérification/complétion des chargeurs CSV/JSON (Module 8)
  - Mini-rapport BST vs AVL (Module 7)
  - Vérification du main (orchestration) (Module 6)

### Phrase obligatoire

**Certaines fonctionnalités listées comme existantes étaient déjà présentes dans le dépôt initial avant toute implémentation par l'équipe.**

### Notes importantes

1. **Séparation claire** : Les tâches préexistantes sont maintenant séparées des tâches à réaliser
2. **Tâches de l'équipe** : 
   - Module 2 : Ajout si_min/si_max, vérification cas limites [Minh]
   - Module 3 : Implémentation DList [Minh]
   - Tous modules : Ajout docstrings et commentaires [Minh]
3. **Fichier non ambigu** : Le fichier distingue maintenant clairement :
   - [PRÉEXISTANT] : Code déjà dans le dépôt
   - [RÉALISÉ PAR L'ÉQUIPE] : Code ajouté/modifié par l'équipe
   - [À FAIRE] : Tâches restantes selon le PDF

---

## Module 1 : Ingestion & Modèle d'événements

### État initial (préexistant dans le dépôt)

[PRÉEXISTANT – non réalisé par l'équipe]

#### 1.1 File FIFO (Queue)
- Structure `Queue` avec éléments génériques (copie de bytes) - `include/queue.h`, `src/queue.c`
- Fonction `queue_create(size_t elem_size)` - O(1) - `src/queue.c:9`
- Fonction `queue_destroy(Queue* q)` - O(n) - `src/queue.c:26`
- Fonction `queue_push(Queue* q, const void* elem)` - O(1) - `src/queue.c:43`
- Fonction `queue_pop(Queue* q, void* out_elem)` - O(1) - `src/queue.c:76`
- Fonction `queue_is_empty(const Queue* q)` - O(1) - `src/queue.c:97`
- Fonction `queue_size(const Queue* q)` - O(1) - `src/queue.c:105`
- Gestion mémoire correcte (allocation/libération)
- Commentaires de complexité présents

#### 1.2 Journal MRU (SList)
- Structure `SList` head-only pour MRU - `include/slist.h`, `src/slist.c`
- Fonction `slist_init(SList* l, size_t capacity)` - O(1) - `src/slist.c:9`
- Fonction `slist_free(SList* l)` - O(n) - `src/slist.c:20`
- Fonction `slist_mru_touch(SList* l, int station_id)` - O(n) - `src/slist.c:38`
  - Évite les doublons
  - Déplace l'élément existant en tête
  - Insère en tête si nouveau
  - Évince le dernier si capacité atteinte
- Fonction `slist_print(const SList* l)` - O(n) - `src/slist.c:96`
- Commentaires de complexité présents

#### 1.3 Traitement des événements
- Structure `Event` et `Action` - `include/events.h`
- Fonction `events_enqueue_dataset(Queue* q)` - `src/events.c:56`
- Fonction `process_events(Queue* q, StationIndex* idx, VehMRUMap* mru)` - `src/main.c:93`
  - Consommation de la file d'événements
  - Mise à jour du journal MRU par véhicule
  - Mise à jour de l'index des stations
- Structure `VehMRUMap` pour gérer MRU par véhicule - `src/main.c:16-82`

### Travail réalisé par l'équipe

[RÉALISÉ PAR L'ÉQUIPE]

- Ajout de docstrings et commentaires minimaux en français pour toutes les fonctions [Minh]

### Travail à réaliser (selon le PDF)

[À FAIRE]

- Aucune tâche supplémentaire identifiée dans le PDF pour ce module
- Les fonctionnalités demandées existent déjà dans le dépôt préexistant

---

## Module 2 : Index "station" en AVL

### État initial (préexistant dans le dépôt)

[PRÉEXISTANT – non réalisé par l'équipe]

- Structure `StationInfo` (power_kW, price_cents, slots_free, last_ts) - `include/station_index.h:4-9`
- Structure `StationNode` avec hauteur - `include/station_index.h:11-17`
- Structure `StationIndex` - `include/station_index.h:19-21`
- Fonction `si_init(StationIndex* idx)` - O(1) - `src/station_index.c:25`
- Fonction `si_find(StationNode* r, int id)` - O(log n) - `src/station_index.c:26-28`
- Fonction `si_add(StationIndex* idx, int id, StationInfo in)` - O(log n) - `src/station_index.c:37`
  - Insertion AVL avec rotations (fonctions `rotR`, `rotL`, `rebalance`)
  - Mise à jour de la hauteur
- Fonction `si_delete(StationIndex* idx, int id)` - O(log n) - `src/station_index.c:53`
  - Suppression AVL avec rotations
- Fonction `si_to_array(StationNode* r, int* ids, int cap)` - O(n) - `src/station_index.c:55-61`
  - Parcours in-order
- Fonction `si_print_sideways(StationNode* r)` - O(n) - `src/station_index.c:65-78`
- Fonction `si_clear(StationIndex* idx)` - O(n) - `src/station_index.c:63`
- Fonction helper `min_node` pour la suppression - `src/station_index.c:88`

### Travail réalisé par l'équipe

[RÉALISÉ PAR L'ÉQUIPE]

- Ajout des fonctions `si_min(StationNode* r)` - O(log n) [Minh]
- Ajout des fonctions `si_max(StationNode* r)` - O(log n) [Minh]
- Vérification et amélioration des commentaires de complexité systématiques [Minh]
- Vérification des cas limites (suppression racine AVL, nœud feuille, nœud avec un enfant) [Minh]
- Ajout de docstrings et commentaires minimaux en français pour toutes les fonctions [Minh]

### Travail à réaliser (selon le PDF)

[À FAIRE]

- Aucune tâche restante pour ce module

---

## Module 3 : Historiques & Files Locales

### État initial (préexistant dans le dépôt)

[PRÉEXISTANT – non réalisé par l'équipe]

#### 3.1 MRU par véhicule (SList)
- Structure SList pour MRU par véhicule - `src/main.c:16-82`
- Évite les doublons (via `slist_mru_touch`)
- Évince en queue si capacité atteinte (via `slist_mru_touch`)
- Intégration dans `VehMRUMap` - `src/main.c:16-82`

#### 3.2 File d'attente locale (Option - DList)
- Aucune implémentation de DList (doublement chaînée) dans le dépôt

### Travail réalisé par l'équipe

[RÉALISÉ PAR L'ÉQUIPE]

- Implémentation complète de la structure DList (doublement chaînée) [Minh]
  - Fichiers : `include/dlist.h`, `src/dlist.c`
  - Fonctions : `dlist_init`, `dlist_free`, `dlist_push_back`, `dlist_remove`, `dlist_pop_front`, `dlist_is_empty`, `dlist_size`, `dlist_print`
- Retrait en O(1) avec pointeur direct (`dlist_remove`) [Minh]
- Ajout de docstrings et commentaires minimaux en français [Minh]

### Travail à réaliser (selon le PDF)

[À FAIRE]

- [Option] Intégration pour files d'attente par station (utilisation de DList dans le système)

**Note** : Ce module est marqué comme "Option plus" dans le PDF, donc non obligatoire.

---

## Module 4 : Règles de Filtrage (Moteur Postfix)

### État initial (préexistant dans le dépôt)

[PRÉEXISTANT – non réalisé par l'équipe]

#### 4.1 Pile (Stack)
- Structure `Stack` pour entiers - `include/stack.h`, `src/stack.c`
- Fonction `stack_init(Stack* s)` - O(1) - `src/stack.c:8`
- Fonction `stack_free(Stack* s)` - O(n) - `src/stack.c:17`
- Fonction `stack_push(Stack* s, int v)` - O(1) - `src/stack.c:33`
- Fonction `stack_pop(Stack* s, int* out)` - O(1) - `src/stack.c:49`
- Fonction `stack_is_empty(const Stack* s)` - O(1) - `src/stack.c:63`
- Commentaires de complexité présents

#### 4.2 Évaluateur Postfix
- Fonction `rules_eval_postfix(const char** tokens, int ntokens, const StationInfo* s)` - O(ntokens) - `src/rules.c:25`
- Support opérateurs de comparaison (>=, <=, >, <, ==, !=) - `src/rules.c:35-55`
- Support opérateurs logiques (&&, ||, !) - `src/rules.c:57-89`
- Support opérandes (slots, power, price, entiers) - `src/rules.c:91-114`
- Gestion d'erreurs (pile insuffisante, tokens invalides) - `src/rules.c:39-44, 59-64, etc.`

### Travail réalisé par l'équipe

[RÉALISÉ PAR L'ÉQUIPE]

- Ajout de docstrings et commentaires minimaux en français pour toutes les fonctions [Minh]

### Travail à réaliser (selon le PDF)

[À FAIRE]

- Aucune tâche supplémentaire identifiée dans le PDF pour ce module
- Les fonctionnalités demandées existent déjà dans le dépôt préexistant

---

## Module 5 : Hiérarchie Géographique (Arbre N-aire)

### État initial (préexistant dans le dépôt)

[PRÉEXISTANT – non réalisé par l'équipe]

- Structure `NNode` avec tableau dynamique d'enfants - `include/nary.h:18-31`
- Types de nœuds (Country, Region, City, StationGroup) - `include/nary.h:11-16`
- Fonction `nnode_create(NodeType type, const char* name)` - O(1) - `src/nary.c:11-34`
- Fonction `nnode_add_child(NNode* parent, NNode* child)` - O(1) amorti - `src/nary.c:40-52`
- Fonction `nnode_add_station(NNode* n, int station_id)` - O(1) amorti - `src/nary.c:58-70`
- Fonction `nary_print_bfs(NNode* root)` - O(n) - `src/nary.c:103-142`
  - Utilisation de Queue pour BFS
- Fonction `nary_sum_slots_subtree(NNode* root, StationIndex* idx)` - O(n) - `src/nary.c:175-177`
  - Accumulation simple dans sous-arbre
- Fonction `nnode_free(NNode* n)` - O(n) - `src/nary.c:76-87`
- Fonction helper `nary_collect_station_ids` - `src/nary.c:210-221`
- Commentaires de complexité présents

### Travail réalisé par l'équipe

[RÉALISÉ PAR L'ÉQUIPE]

- Ajout de docstrings et commentaires minimaux en français pour toutes les fonctions [Minh]

### Travail à réaliser (selon le PDF)

[À FAIRE]

- Aucune tâche supplémentaire identifiée dans le PDF pour ce module
- Les fonctionnalités demandées existent déjà dans le dépôt préexistant

---

## Module 6 : Requêtes "Utiles" (Démonstration)

### État initial (préexistant dans le dépôt)

[PRÉEXISTANT – non réalisé par l'équipe]

- Fonction `query_topN_in_zone(StationIndex* idx, const NNode* zone, const char** rule_tokens, int rule_n, int N)` - `src/main.c:197-272`
  - Parcours AVL (in-order → tableau d'IDs) via `si_to_array`
  - Filtrage par règle postfix via `rules_eval_postfix`
  - Sélection Top-N (tri simple avec `qsort`)
- Affichage historique MRU de quelques véhicules - `src/main.c:300-311`
- Affichage "pretty" de l'AVL (sideways) - `src/main.c:315` via `si_print_sideways`
- Affichage de l'arbre n-aire (BFS) - `src/main.c:362` via `nary_print_bfs`
- Orchestration dans `main()` - `src/main.c:278-397`

**Note** : Le main n'utilise pas encore les nouvelles fonctionnalités `si_min`, `si_max`, et `DList`.

### Travail réalisé par l'équipe

[RÉALISÉ PAR L'ÉQUIPE]

- Ajout de docstrings et commentaires minimaux en français pour toutes les fonctions [Minh]

### Travail à réaliser (selon le PDF)

[À FAIRE]

- Vérification du main (orchestration) :
  - [ ] Tester que la sortie est conforme aux attentes du PDF
  - [ ] Vérifier que les nouvelles fonctionnalités (si_min, si_max, DList) sont utilisées/démontrées dans le main
  - [ ] S'assurer que toutes les fonctionnalités principales sont bien orchestrées
  - [ ] Vérifier la qualité de l'affichage et la lisibilité de la sortie

---

## Module 7 : Qualité, Robustesse, Complexités

### État initial (préexistant dans le dépôt)

[PRÉEXISTANT – non réalisé par l'équipe]

- Commentaires de complexité (Big-O) présents dans la plupart des fonctions
- Gestion d'erreurs basique (vérifications NULL, allocations)
- Compilation avec `-std=c11 -Wall -Wextra` configurée dans `Makefile`

### Travail réalisé par l'équipe

[RÉALISÉ PAR L'ÉQUIPE]

- Ajout de docstrings et commentaires minimaux en français pour toutes les fonctions [Minh]

### Travail à réaliser (selon le PDF)

[À FAIRE]

- Vérification systématique des cas limites :
  - [ ] Listes/queues vides
  - [ ] Suppression racine AVL
  - [ ] Capacité MRU atteinte
  - [ ] Pile insuffisante pour évaluation
- Vérifier que tous les commentaires de complexité (Big-O) sont présents en tête de chaque fonction
- Mini-rapport (≈1 page) comparant BST vs AVL sur inserts défavorables (IDs triés)

---

## Module 8 : Chargeurs de Données (Addendum)

### État initial (préexistant dans le dépôt)

[PRÉEXISTANT – non réalisé par l'équipe]

- Chargeur CSV : `include/csv_loader.h`, `src/csv_loader.c`
  - Fonction `ds_load_stations_from_csv(const char* path, StationIndex* idx)` déclarée
- Chargeur JSON : `include/json_loader.h`, `src/json_loader.c`
  - Fonction `ds_load_stations_from_json(const char* path, StationIndex* idx)` déclarée

**Note** : Les fichiers existent mais leur contenu n'a pas été vérifié en détail.

### Travail réalisé par l'équipe

[RÉALISÉ PAR L'ÉQUIPE]

- Ajout de docstrings et commentaires minimaux en français pour toutes les fonctions [Minh]

### Travail à réaliser (selon le PDF)

[À FAIRE]

- Vérifier et compléter le chargeur CSV (`ds_load_stations_from_csv`)
  - [ ] Parsing de `id_station_itinerance` (ex: FRIZI_1101 → 1101)
  - [ ] Création StationInfo depuis CSV
  - [ ] Insertion/mise à jour dans AVL
- Vérifier et compléter le chargeur JSON (`ds_load_stations_from_json`)
  - [ ] Parsing JSON minimal
  - [ ] Création StationInfo depuis JSON
  - [ ] Insertion/mise à jour dans AVL

---

## Structures de Données de Support (Focus Module Actuel)

### État initial (préexistant dans le dépôt)

[PRÉEXISTANT – non réalisé par l'équipe]

#### Liste Simplement Chaînée (SList)
- Implémentation complète - `include/slist.h`, `src/slist.c`
- MRU touch avec éviction
- Gestion mémoire correcte
- Commentaires de complexité présents

#### File FIFO (Queue)
- Implémentation complète - `include/queue.h`, `src/queue.c`
- Éléments génériques (copie de bytes)
- Gestion mémoire correcte
- Commentaires de complexité présents

#### Pile (Stack)
- Implémentation complète - `include/stack.h`, `src/stack.c`
- Gestion mémoire correcte
- Commentaires de complexité présents

### Travail réalisé par l'équipe

[RÉALISÉ PAR L'ÉQUIPE]

- Ajout de docstrings et commentaires minimaux en français pour toutes les fonctions [Minh]

### Travail à réaliser (selon le PDF)

[À FAIRE]

- Aucune tâche supplémentaire identifiée dans le PDF pour ce module
- Les structures de support sont complètes et fonctionnelles

---
