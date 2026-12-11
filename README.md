# project_CrashRoad
README.md
# CrashRoad (`crashTech`)

Application en langage C dédiée au traitement, à l'analyse statistique et à la consultation de données d'accidents de la route à partir de fichiers CSV. Le projet repose sur une architecture modulaire combinant différentes structures de données (tableaux, listes chaînées triées et arbre AVL équilibré) adaptées à chaque type de requête.

---

## Architecture du projet

Le code est organisé par module fonctionnel, chaque dossier séparant les fichiers d'en-tête (`Sommaire/`) des fichiers sources (`Source/`) :

```text
project_CrashRoad-MI1-K/
├── Makefile
├── main.c
├── YEAR_DATA/
│   ├── Sommaire/
│   │   ├── YD_lecture_csv.h
│   │   ├── YD_menu_utilisateur.h
│   │   └── YD_stats.h
│   └── Source/
│       ├── YD_lecture_csv.c
│       ├── YD_menu_utilisateur.c
│       └── YD_stats.c
├── AGE_DATA/
│   ├── Sommaire/
│   │   ├── AD_lecture_csv.h
│   │   ├── AD_menu_utilisateur.h
│   │   └── AD_stats.h
│   └── Source/
│       ├── AD_lecture_csv.c
│       ├── AD_menu_utilisateur.c
│       └── AD_stats.c
└── CRASH_DATA/
    ├── Sommaire/
    │   ├── CH_lecture_csv.h
    │   ├── CH_menu_utilisateur.h
    │   └── CH_stats.h
    └── Source/
        ├── CH_lecture_csv.c
        ├── CH_menu_utilisateur.c
        └── CH_stats.c
```

---

## Modules et structures de données

### 1. `YEAR_DATA` — Bilan annuel et gravité
Structure : Tableau statique de structures (`Accident tab[20]`) couvrant les années **2005 à 2024**.
Fonctionnement :Agrège le nombre d'accidents ainsi que la répartition des victimes par niveau de gravité (*indemne, tué, blessé grave, blessé léger, inconnu*) pour une année saisie par l'utilisateur.

### 2. `AGE_DATA` — Pyramides des âges
Structure :Liste simplement chaînée triée par âge croissant (`AgeData`), imbriquant les compteurs par genre (Homme / Femme) et par catégorie d'usager (Conducteur / Passager / Piéton).
Fonctionnement : Menu interactif permettant d'afficher dans le terminal :
   Une pyramide comparative Hommes / Femmes** en ASCII (avec filtrage possible par type d'usager et calcul des pourcentages).
   Une pyramide filtrée combinant un critère de genre et un critère de catégorie d'usager.

### 3. `CRASH_DATA` — Recherche détaillée d'accidents
Structure : Arbre binaire de recherche équilibré AVL (`Accident_AVL`) indexé par une clé unique (`annee * 100000000 + collision_id`). Chaque nœud d'accident pointe vers une liste chaînée de véhicules (`Vehicule`), chacun contenant sa propre liste chaînée de victimes (`Victime`).
Fonctionnement :Permet une recherche en temps logarithmique à partir de l'année et de l'identifiant d'un accident (`collision_id`), puis affiche le détail complet des véhicules impliqués (identifiant, motif du trajet) et de chaque victime (rôle, genre, âge calculé, gravité).


À la racine du projet, utilisez les commandes suivantes :

# Compiler le projet et générer l'exécutable crashTech
make

# Recompiler intégralement depuis zéro
make re

# Supprimer les fichiers objets (.o) et l'exécutable
make clean

---

## Utilisation

Le programme prend deux arguments en ligne de commande : le **mode d'analyse** et le **chemin vers le fichier CSV**.

./crashTech <MODE> <fichier.csv>

### Exemples d'exécution


# Consulter le bilan d'une année précise
./crashTech YEAR_DATA donnees_accidents.csv

# Afficher les pyramides des âges interactives
./crashTech AGE_DATA donnees_accidents.csv

# Rechercher un accident spécifique par année et identifiant
./crashTech CRASH_DATA donnees_accidents.csv

### Format du fichier CSV attendu

Le fichier d'entrée doit comporter une ligne d'en-tête suivie d'enregistrements séparés par des points-virgules (`;`) selon l'ordre de colonnes suivant :


annee;collision_id;vehicule_id;...;place;gravite;genre;annee_naissance;trajet


## Gestion de la mémoire

Toutes les structures allouées dynamiquement sur le tas (`AgeData` pour les listes d'âges, `Accident_AVL`, `Vehicule` et `Victime` pour l'arbre AVL) sont libérées avant l'arrêt du programme via les fonctions dédiées `liberer_liste_age()` et `liberer_avl()`.