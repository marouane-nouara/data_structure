# SCENARIO.md - Scénario Implémenté

## Scénario Choisi : B1 - Simulation d'Heure de Pointe

### Description

Le scénario B1 simule une **heure de pointe** où de nombreux véhicules électriques se connectent simultanément aux bornes de recharge. Cette simulation démontre la capacité du système à gérer des flux d'événements en temps réel, mettre à jour l'état des stations, et analyser l'impact sur les classements.

### Déroulement du Scénario

1. **Chargement Initial** (Section 1)
   - Import de 300 stations depuis CSV
   - Import optionnel de stations additionnelles depuis JSON
   - Construction de l'index AVL

2. **État Initial** (Section 2)
   - Calcul du Top-5 des meilleures stations par score composite
   - Score = `(slots_free × 2) + (power_kW × 1) - (price_cents × 1)`
   - Affichage des stations avant l'heure de pointe

3. **Simulation de l'Heure de Pointe** (Section 3)
   - Génération de **25 événements de connexion simultanés**
   - 20 véhicules différents se connectent sur 10 stations
   - Mise à jour en temps réel de l'état des stations (slots libres)
   - Enregistrement dans l'historique MRU par véhicule

4. **Analyse Post-Pointe** (Section 4)
   - Recalcul du Top-5 après l'heure de pointe
   - Comparaison avec l'état initial
   - Visualisation de l'impact sur les classements

5. **Filtrage Intelligent** (Section 5)
   - Application de règles postfixées pour trouver des stations disponibles
   - Exemple : `(slots >= 1) && (power >= 50)`

6. **Historiques MRU** (Section 6)
   - Affichage des 5 dernières stations visitées par véhicule
   - Démontre la gestion de l'historique des trajets

7. **Requêtes d'Intervalle** (Section 7)
   - Recherche de stations dans un intervalle d'IDs
   - Comptage de stations par seuil de puissance

8. **Export CSV** (Section 8)
   - Génération d'un instantané complet de l'état du système
   - Export trié par ID de station

9. **Visualisation AVL** (Section 9)
   - Affichage de la structure de l'arbre AVL
   - Vérification de l'équilibrage

### Points Clés du Scénario

- **Gestion d'événements** : File FIFO pour traiter les événements dans l'ordre
- **Mise à jour dynamique** : L'arbre AVL est mis à jour en O(log n) par événement
- **Historique MRU** : Suivi des dernières visites par véhicule
- **Analyse comparative** : Comparaison avant/après l'heure de pointe
- **Export de données** : Génération d'un snapshot pour analyse ultérieure

### Complexité Globale

- Traitement des événements : **O(m log n)** où m = nombre d'événements, n = nombre de stations
- Chaque événement nécessite : O(1) pour la file, O(log n) pour la mise à jour AVL, O(1) pour le MRU

### Résultat Attendu

Le scénario démontre que le système peut gérer efficacement une charge importante d'événements simultanés tout en maintenant la cohérence des données et en fournissant des analyses en temps réel.
