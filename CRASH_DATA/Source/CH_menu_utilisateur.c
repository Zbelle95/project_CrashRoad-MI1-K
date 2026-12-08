#include "CH_menu_utilisateur.h"
#include "CH_stats.h"
#include <stdio.h>

void afficher_details_accident(Accident_AVL *accident) {
    if (accident == NULL) {
        printf("Aucun accident trouvé avec cette clé.\n");
        return;
    }

    printf("Détails de l'accident (clé : %ld):\n", accident->IDdate);
    Vehicule *vehicule = accident->vehicules;
    while (vehicule != NULL) {
        printf("  Véhicule ID: %s, Trajet: %d\n", vehicule->vehicule_ID, vehicule->trajet);
        Victime *victime = vehicule->victime;
        while (victime != NULL) {
            printf("    Victime - Type: %d, Genre: %d, Age: %d, Gravité: %d\n",
                   victime->type, victime->genre, victime->age, victime->gravite);
            victime = victime->suivant;
        }
        vehicule = vehicule->suivant;
    }
}



void menu_utilisateur_CH(Accident_AVL *arbre_accidents){
    long cle;
    printf("Entrez la clé de l'accident (format : AAAAIIIIIIII, où AAAA est l'année et IIIIIIII est l'ID de l'accident) : ");
    if (scanf("%ld", &cle) != 1) {
        printf("Erreur de saisie.\n");
        return;
    }

    Accident_AVL *accident = rechercher_accident(arbre_accidents, cle);
    afficher_details_accident(accident);
}


