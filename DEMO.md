# DEMO.md - Guide de Démonstration

## Commandes de Compilation et Exécution

### Compilation et Exécution
```bash
# Compiler le projet
make

# Compiler et executer la demonstration
make run

# Nettoyer les artefacts de compilation
make clean
```

### Prérequis
- Fichier `data/izivia_tp_subset.csv` doit être présent
- Optionnel: `data/izivia_tp_min.json` pour stations additionnelles

---

## Exemple de Sortie

L'exécution produit 9 sections structurées :

```
=================================================================
  SECTION 1: CHARGEMENT DES DONNEES
=================================================================
[OK] CSV charge: 300 stations

=================================================================
  SECTION 2: ETAT INITIAL - TOP-5 AVANT RUSH HOUR
=================================================================

Calcul du Top-5 par score composite:
Score = (slots_free * 2) + (power_kW * 1) - (price_cents * 1)

Top-5 stations (avant rush hour):
  1. Station 1071 | Score=-134 | Power=150kW Price=300c Slots=8
  2. Station 1021 | Score=-134 | Power=150kW Price=300c Slots=8
  3. Station 1019 | Score=-134 | Power=150kW Price=300c Slots=8
  4. Station 1044 | Score=-134 | Power=150kW Price=300c Slots=8
  5. Station 1104 | Score=-134 | Power=150kW Price=300c Slots=8

=================================================================
  SECTION 3: SIMULATION HEURE DE POINTE
=================================================================

Simulation: 25 vehicules se connectent simultanement...
[OK] 25 evenements de connexion traites

=================================================================
  SECTION 4: ANALYSE POST-RUSH HOUR
=================================================================

Nouveau Top-5 par score (apres rush hour):

  1. Station 1143 | Score=-134 | Power=150kW Price=300c Slots=8
  2. Station 1144 | Score=-134 | Power=150kW Price=300c Slots=8
  3. Station 1108 | Score=-134 | Power=150kW Price=300c Slots=8
  4. Station 1139 | Score=-134 | Power=150kW Price=300c Slots=8
  5. Station 1148 | Score=-134 | Power=150kW Price=300c Slots=8

=================================================================
  SECTION 5: FILTRAGE - STATIONS DISPONIBLES
=================================================================

Regle appliquee: (slots >= 1) && (power >= 50)
Format postfix: slots 1 >= power 50 >= &&

Stations candidates (64 trouvees):
  - Station 1002: Power=150kW Slots=5 Price=300c
  - Station 1004: Power=50kW Slots=6 Price=300c
  - Station 1005: Power=50kW Slots=4 Price=300c
  - Station 1008: Power=50kW Slots=4 Price=300c
  - Station 1010: Power=50kW Slots=1 Price=300c
  - Station 1012: Power=50kW Slots=4 Price=300c
  - Station 1014: Power=150kW Slots=7 Price=300c
  - Station 1016: Power=50kW Slots=6 Price=300c
  - Station 1017: Power=50kW Slots=2 Price=300c
  - Station 1018: Power=150kW Slots=2 Price=300c
  ... et 54 autres stations

=================================================================
  SECTION 6: HISTORIQUES MRU (Most Recently Used)
=================================================================

Historique des 5 dernieres stations visitees par vehicule:

MRU vehicle 10: [1071]
MRU vehicle 15: [1006]
MRU vehicle 20: [1071]
MRU vehicle 25: [1006]

=================================================================
  SECTION 7: REQUETES D'INTERVALLE (A1)
=================================================================

Stations avec ID dans [1000, 1100]: 100 trouvees
Premiers IDs: 1001 1002 1003 1004 1005 ...
Stations avec puissance >= 50kW: 202

=================================================================
  SECTION 8: EXPORT SNAPSHOT CSV
=================================================================

[OK] 300 stations exportees vers '../output/rush_hour_snapshot.csv'
Format: station_id,power_kW,price_cents,slots_free,last_ts

=================================================================
  SECTION 9: ARBRE AVL (SIDEWAYS VIEW)
=================================================================

Affichage partiel de l'arbre AVL:
(Notation: ID(h=hauteur) P=puissance Price=prix Slots=places)

[Note: Affichage complet disponible en enlevant cette limite]

                                1300(h=0) P=22KW Price=300c Slots=6
                            1299(h=1) P=150KW Price=300c Slots=6
                        1298(h=2) P=22KW Price=300c Slots=5
                            1297(h=0) P=150KW Price=300c Slots=5
                    1296(h=3) P=150KW Price=300c Slots=3
                                1295(h=0) P=22KW Price=300c Slots=8
                            1294(h=1) P=22KW Price=300c Slots=8
                                1293(h=0) P=150KW Price=300c Slots=2
                        1292(h=2) P=150KW Price=300c Slots=5
                                1291(h=0) P=150KW Price=300c Slots=5
                            1290(h=1) P=50KW Price=300c Slots=8
                                1289(h=0) P=22KW Price=300c Slots=2
                1288(h=4) P=150KW Price=300c Slots=3
                                1287(h=0) P=150KW Price=300c Slots=3
                            1286(h=1) P=22KW Price=300c Slots=8
                                1285(h=0) P=22KW Price=300c Slots=3
                        1284(h=2) P=22KW Price=300c Slots=7
                                1283(h=0) P=150KW Price=300c Slots=8
                            1282(h=1) P=150KW Price=300c Slots=7
                                1281(h=0) P=50KW Price=300c Slots=4
                    1280(h=3) P=150KW Price=300c Slots=5
                                1279(h=0) P=50KW Price=300c Slots=7
                            1278(h=1) P=50KW Price=300c Slots=5
                                1277(h=0) P=50KW Price=300c Slots=4
                        1276(h=2) P=50KW Price=300c Slots=8
                                1275(h=0) P=22KW Price=300c Slots=8
                            1274(h=1) P=22KW Price=300c Slots=2
                                1273(h=0) P=22KW Price=300c Slots=8
            1272(h=5) P=150KW Price=300c Slots=7
                            ...
                    (affichage tronque - 300 stations au total)
                            ...
                    1004(h=2) P=50KW Price=300c Slots=6
                            1003(h=0) P=22KW Price=300c Slots=6
                        1002(h=1) P=150KW Price=300c Slots=5
                            1001(h=0) P=22KW Price=300c Slots=3

=================================================================
  NETTOYAGE
=================================================================
```

---

## Fichiers Générés

- `output/rush_hour_snapshot.csv` : Instantané de toutes les stations au format CSV

---

## Commandes Utiles

```bash
make help         # Affiche toutes les cibles disponibles
make tree         # Affiche la structure du projet
make distclean    # Nettoyage complet (inclut output/)
```
