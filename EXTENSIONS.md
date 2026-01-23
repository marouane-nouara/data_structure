# EXTENSIONS.md - Fonctions Avancées Implémentées

## A1 : Requêtes d'Intervalle sur AVL

### Description

Module permettant d'extraire les IDs de stations dans un intervalle donné et de compter les stations selon des critères de puissance.

### Fonctions

- `si_range_ids(StationNode* r, int lo, int hi, int* out, int cap)`
  - Extrait tous les IDs de stations dans l'intervalle `[lo, hi]`
  - Retourne le nombre d'IDs trouvés (max: `cap`)

- `si_count_ge_power(StationNode* r, int P)`
  - Compte les stations avec `power_kW >= P`
  - Retourne le nombre total de stations satisfaisant la condition

### Complexité

- **`si_range_ids`** : **O(k + log n)** temps, **O(log n)** espace
  - où k = nombre d'éléments dans l'intervalle [lo, hi]
  - Parcours in-order borné avec élagage des branches hors intervalle
  - Optimisation : évite de parcourir les sous-arbres complètement hors de l'intervalle

- **`si_count_ge_power`** : **O(n)** temps, **O(log n)** espace
  - Parcours complet de l'arbre nécessaire pour compter toutes les stations

### Exemple d'Utilisation

```c
int range_result[100];
int count = si_range_ids(idx.root, 1000, 1100, range_result, 100);
// count stations avec ID entre 1000 et 1100

int power_count = si_count_ge_power(idx.root, 50);
// Nombre de stations avec puissance >= 50kW
```

---

## A2 : Top-K par Score Composite

### Description

Module de classement des stations selon un score composite calculé à partir de plusieurs critères (slots libres, puissance, prix).

### Fonction

- `si_top_k_by_score(StationNode* r, int k, int* out_ids, int alpha, int beta, int gamma)`
  - Retourne les K stations avec les meilleurs scores
  - Score = `slots_free × alpha + power_kW × beta - price_cents × gamma`
  - Les IDs sont écrits dans `out_ids` en ordre décroissant de score

### Complexité

- **O(n log k)** temps, **O(k)** espace
  - où n = nombre total de stations, k = taille du top-K
  - Utilise un **min-heap de taille k** pour maintenir les K meilleurs scores
  - Parcours complet de l'arbre : O(n)
  - Pour chaque station : insertion dans le heap : O(log k)
  - Extraction finale : O(k log k)

### Algorithme

1. Parcours in-order de l'arbre AVL
2. Pour chaque station, calcul du score composite
3. Maintien d'un min-heap de taille k (les k meilleurs)
4. Extraction et inversion pour obtenir l'ordre décroissant

### Exemple d'Utilisation

```c
int top5[5];
int count = si_top_k_by_score(idx.root, 5, top5, 2, 1, 1);
// Top-5 avec alpha=2, beta=1, gamma=1
// Score = slots_free*2 + power_kW - price_cents
```

---

## A3 : Filtrage Mixte avec Pré-filtres + Règle Postfix

### Description

Module de filtrage avancé combinant des pré-filtres simples (puissance minimale, slots minimaux) et une règle postfixée complexe pour sélectionner les stations.

### Fonction

- `filter_ids_with_rule(StationNode* r, char* toks[], int n, int* out, int cap, int min_power, int min_slots)`
  - Applique d'abord les pré-filtres rapides (`min_power`, `min_slots`)
  - Puis évalue la règle postfixée sur les stations restantes
  - Retourne le nombre de stations filtrées

### Complexité

- **O(n × m)** temps, **O(log n)** espace
  - où n = nombre de stations, m = complexité d'évaluation de la règle
  - Parcours complet de l'arbre : O(n)
  - Pour chaque station : évaluation de la règle postfixée : O(m)
  - Les pré-filtres permettent d'éliminer rapidement les stations non candidates

### Format de Règle Postfix

Exemple : `(slots >= 1) && (power >= 50)`
- Format postfix : `"slots" "1" ">=" "power" "50" ">=" "&&"`

### Exemple d'Utilisation

```c
char* rule[] = { "slots", "1", ">=", "power", "50", ">=", "&&" };
int candidates[64];
int count = filter_ids_with_rule(idx.root, rule, 7, candidates, 64, 50, 1);
// Stations avec slots>=1 ET power>=50kW
```

---

## A5 : Export Snapshot CSV

### Description

Module d'export de l'état actuel de toutes les stations dans un fichier CSV trié par ID.

### Fonction

- `si_export_csv(StationNode* r, const char* path)`
  - Exporte toutes les stations dans un fichier CSV
  - Format : `station_id,power_kW,price_cents,slots_free,last_ts`
  - Stations triées par ID (parcours in-order)
  - Retourne le nombre de lignes écrites, ou -1 en cas d'erreur

### Complexité

- **O(n)** temps, **O(log n)** espace
  - Parcours in-order de l'arbre AVL : O(n)
  - Écriture de chaque station : O(1)
  - Pile récursive : O(log n) en hauteur maximale

### Format CSV

```csv
station_id,power_kW,price_cents,slots_free,last_ts
1234,50,300,2,100
5678,43,250,3,105
...
```

### Exemple d'Utilisation

```c
int exported = si_export_csv(idx.root, "output/snapshot.csv");
// Exporte toutes les stations triées par ID
```

---

## Résumé des Complexités

| Module | Fonction | Complexité Temps | Complexité Espace |
|--------|----------|------------------|-------------------|
| A1 | `si_range_ids` | O(k + log n) | O(log n) |
| A1 | `si_count_ge_power` | O(n) | O(log n) |
| A2 | `si_top_k_by_score` | O(n log k) | O(k) |
| A3 | `filter_ids_with_rule` | O(n × m) | O(log n) |
| A5 | `si_export_csv` | O(n) | O(log n) |

où :
- n = nombre total de stations
- k = taille du top-K ou nombre d'éléments dans l'intervalle
- m = complexité d'évaluation de la règle postfixée
