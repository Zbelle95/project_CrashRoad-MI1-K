#include "AD_menu_utilisateur.h"
#include "AD_stats.h"
#include <stdio.h>

// Lit un entier au clavier 
int lire_choix () {

    int choix;

    while (1) {
        if (scanf("%d", &choix) != 1) {
            printf("Saisie invalide. Entrez un nombre : ");
            while (getchar() != '\n');
        } 
        else if (getchar() != '\n') {
            printf("Saisie invalide (pas de lettres apres le nombre). Entrez un nombre : ");
            while (getchar() != '\n');
        } 
        else {
            return choix;
        }
    }
}

//Affiche une barre horizontale de 
void afficher_barre (int longueur) {

    for (int i = 0; i < longueur; i++) {
        printf("#");
    }
}

//Affiche la double pyramide Hommes / Femmes 
//filtre_place : 0 = Tous, 1 = Conducteurs, 2 = Passagers, 3 = Pietons

void afficher_pyramide_comparative (AgeData *liste_age, int filtre_place) {

    int total_global = calculer_total_filtre(liste_age, 0, filtre_place);

    if (total_global == 0) {
        printf("Aucune donnee disponible pour ce filtre.\n");
        return;
    }

    //recherche du pourcentage max pour faire l'echelle
    float max_pct = 0;

    for (AgeData *c = liste_age; c != NULL; c = c->suivant) {

        float pct_h = calculer_pourcentage(compter_victimes(c, 1, filtre_place), total_global);
        float pct_f = calculer_pourcentage(compter_victimes(c, 2, filtre_place), total_global);

        if (pct_h > max_pct) max_pct = pct_h;
        if (pct_f > max_pct) max_pct = pct_f;
    }

    //affichage de la pyramide
    printf("\n=== PYRAMIDE DES AGES (HOMMES | AGE | FEMMES) - Total : %d ===\n", total_global);

    for (AgeData *c = liste_age; c != NULL; c = c->suivant) {

        float pct_h = calculer_pourcentage(compter_victimes(c, 1, filtre_place), total_global);
        float pct_f = calculer_pourcentage(compter_victimes(c, 2, filtre_place), total_global);

        int barre_h = 0;
        int barre_f = 0;

        if (max_pct > 0) {
            barre_h = (int)(pct_h * 25 / max_pct); //produit en croix pour la taille
            barre_f = (int)(pct_f * 25 / max_pct);
        }

        for (int i = 0; i < 25 - barre_h; i++) {
            printf(" ");
        }

        afficher_barre(barre_h);
        printf(" | %3d ans | ", c->age);
        afficher_barre(barre_f);

        for (int i = 0; i < 25 - barre_f; i++) {
            printf(" ");
        }

        printf(" H: %f %% | F: %f %%\n", pct_h, pct_f);
    }
}

void afficher_pyramide_filtree (AgeData *liste_age, int filtre_genre, int filtre_place) {

    int total = calculer_total_filtre(liste_age, filtre_genre, filtre_place);

    if (total == 0) {
        printf("Aucune donnee disponible pour cette combinaison de filtres.\n");
        return;
    }

    //trouver le pourcentage max
    float max_pct = 0;

    for (AgeData *c = liste_age; c != NULL; c = c->suivant) {

        int nb = compter_victimes(c, filtre_genre, filtre_place);
        float pct = calculer_pourcentage(nb, total);

        if (pct > max_pct) { 
            max_pct = pct;
        }
    }

    //dessiner chaque ligne
    printf("\n=== PYRAMIDE DES AGES FILTREE (Total : %d victimes) ===\n", total);

    for (AgeData *c = liste_age; c != NULL; c = c->suivant) {

        int nb = compter_victimes(c, filtre_genre, filtre_place);
        float pct = calculer_pourcentage(nb, total);

        int barre = 0;
        if (max_pct > 0) {
            barre = (int)(pct * 35 / max_pct); //produit en croix pour la taille
        }

        printf("%3d ans | %f %% | ", c->age, pct);
        afficher_barre(barre);
        printf("\n");
    }
}

void menu_age_data (AgeData *liste_age) {

    if (liste_age == NULL) {
        printf("Aucune donnee d'age n'a ete chargee.\n");
        return;
    }

    int choix = -1;

    while (choix != 0) {

        printf("\n--- MENU AGE_DATA ---\n");
        printf("1. Pyramide comparative Hommes / Femmes\n");
        printf("2. Consulter avec filtres combines (Genre + Type d'usager)\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");

        choix = lire_choix();

        if (choix == 1) {

            printf("Filtrer par type d'usager (0 = Tous, 1 = Conducteurs, 2 = Passagers, 3 = Pietons) : ");
            int filtre_place = lire_choix();

            if (filtre_place >= 0 && filtre_place <= 3) {
                afficher_pyramide_comparative(liste_age, filtre_place);
            } 
            else {
                printf("Filtre invalide.\n");
            }

        } else if (choix == 2) {

            printf("Filtre genre (0 = Tous, 1 = Hommes, 2 = Femmes) : ");
            int filtre_genre = lire_choix();

            printf("Filtre usager (0 = Tous, 1 = Conducteurs, 2 = Passagers, 3 = Pietons) : ");
            int filtre_place = lire_choix();

            if (filtre_genre >= 0 && filtre_genre <= 2 && filtre_place >= 0 && filtre_place <= 3) {
                afficher_pyramide_filtree(liste_age, filtre_genre, filtre_place);
            } 
            else {
                printf("Filtres invalides.\n");
            }

        } else if (choix != 0) {
            
            printf("Option inconnue.\n");
        }
    }
}