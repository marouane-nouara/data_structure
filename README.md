# ChargeCraft - Systeme de Gestion de Bornes de Recharge

Ce projet académique a été réalisé dans le cadre du cours « Structure de données ».
EFREI Paris - BDML Ing 1 APP 2026

## Auteurs

- Daniil HIRCHYTS
- Binh Minh TRAN
- Marouane NOUARA

---

## Demarrage Rapide

### Compilation et Execution

```bash
# Compiler le projet
make

# Compiler et executer la demonstration
make run

# Nettoyer les artefacts de compilation
make clean
```

### Commandes Disponibles

```bash
make              # Compiler avec optimisations
make run          # Compiler et executer
make debug        # Compiler avec symboles de debug et sanitizers
make clean        # Supprimer les artefacts de compilation
make distclean    # Nettoyage complet (inclut output/)
make help         # Afficher toutes les cibles disponibles
make tree         # Afficher la structure du projet
```

### Sortie Attendue

Lors de l'execution de `make run`, le programme affiche 9 sections:

```
=================================================================
  SECTION 1: CHARGEMENT DES DONNEES
=================================================================
[OK] CSV charge: 300 stations

[... 9 sections au total ...]

=================================================================
  NETTOYAGE
=================================================================
[OK] Memoire liberee
```

Fichier genere: `output/rush_hour_snapshot.csv` (300 stations exportees)

---

## Description du Projet

ChargeCraft est un systeme de gestion de bornes de recharge pour vehicules electriques implementant des structures de donnees fondamentales et des algorithmes avances. Le systeme gere des flux d'evenements, maintient un historique, indexe les stations efficacement et fournit des capacites de requetes avancees.

### Fonctionnalites Principales

- Arbre AVL avec operations garanties en O(log n)
- Architecture evenementielle avec file FIFO
- Suivi d'historique MRU (Most Recently Used)
- Moteur d'evaluation de regles postfixees
- Classement Top-K avec min-heap
- Requetes d'intervalle
- Export de donnees CSV

---

## Fonctionnalites Implementees

### Partie 1: Structures de Donnees de Base

| Structure | Operations | Complexite |
|-----------|-----------|------------|
| Liste Chainee (SList) | Insert, Remove, Print | O(1), O(n), O(n) |
| File (Queue) | Enqueue, Dequeue | O(1), O(1) |
| Pile (Stack) | Push, Pop | O(1), O(1) |
| Arbre AVL | Insert, Find, Delete | O(log n) pour tous |
| Arbre N-aire | Create, Attach, BFS | O(1), O(1), O(n) |
| Min-Heap | Push, Pop, Peek | O(log k), O(log k), O(1) |

### Partie 2: Fonctionnalites Avancees

**Module A1: Requetes d'Intervalle**
- Extraire les IDs de stations dans l'intervalle [lo, hi]
- Compter les stations par seuil de puissance
- Complexite: O(k + log n)

**Module A2: Top-K par Score**
- Classement des stations avec score composite
- Algorithme base sur min-heap
- Complexite: O(n log k)

**Module A5: Export CSV**
- Export d'instantane trie en CSV
- Parcours en ordre
- Complexite: O(n)

**Scenario B1: Simulation d'Heure de Pointe**
- Demonstration complete en 9 sections
- 300 stations, 25 evenements vehicules
- Analyse et export en temps reel

---

## Sortie de la Demonstration

Le programme produit une sortie structuree en 9 sections:

1. Chargement des Donnees - Import CSV/JSON (300 stations)
2. Etat Initial - Classement Top-5 avant l'heure de pointe
3. Simulation d'Heure de Pointe - 25 connexions simultanees
4. Analyse Post-Pointe - Classements mis a jour
5. Filtrage - Regles postfixees (slots>=1 && power>=50)
6. Historiques MRU - Visites recentes par vehicule
7. Requetes d'Intervalle - Recherches d'intervalles (A1)
8. Export CSV - Generation d'instantane (A5)
9. Visualisation AVL - Affichage de la structure de l'arbre

---

## Organisation des Modules

### Core (include/core/, src/core/)
- slist: Liste chainee simple pour MRU
- queue: File FIFO pour les evenements
- stack: Pile pour evaluation postfixee
- heap: Min-heap pour requetes Top-K

### Station (include/station/, src/station/)
- station_index: Implementation de l'arbre AVL
- advanced_queries: Fonctionnalites A1, A2, A5

### Events (include/events/, src/events/)
- events: Definitions d'evenements
- mru_manager: Gestion de l'historique des vehicules

### Loaders (include/loaders/, src/loaders/)
- csv_loader: Analyseur de format IRVE
- json_loader: Analyseur JSON minimal

### Geography (include/geography/, src/geography/)
- nary: Arbre n-aire pour hierarchie geographique

### Rules (src/rules/)
- rules: Evaluateur de regles postfixees