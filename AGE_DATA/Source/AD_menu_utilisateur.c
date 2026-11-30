#include "AD_menu_utilisateur.h"
#include "AD_stats.h"
#include <stdio.h>

// Lit un entier au clavier 
int lire_choix (void) {

    int choix;

    while (scanf("%d", &choix) != 1) {
        printf("Saisie invalide. Entrez un nombre : ");
        while (getchar() != '\n');
    }

    return choix;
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

    