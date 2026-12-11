#include <stdio.h>
#include "YD_menu_utilisateur.h"

void display (Accident tab[ANNEE]) {

    int annee = -1;

    while (annee != 0) {

        printf("\nEntrez une annee (%d - %d) ou 0 pour quitter : ", ANNEE_DEBUT, ANNEE_DEBUT + ANNEE - 1);

        int valide = 0;

        while (!valide) {
            if (scanf("%d", &annee) != 1) {
                printf("Erreur : veuillez entrer une annee valide : ");
                while (getchar() != '\n');
            } 
            else if (getchar() != '\n') {
                printf("Erreur : ne mettez pas de lettres apres le nombre : ");
                while (getchar() != '\n');
            } 
            else {
                valide = 1;
            }
        }

        if (annee != 0) {

            if (annee < ANNEE_DEBUT || annee >= ANNEE_DEBUT + ANNEE) {
                printf("Erreur : l'annee %d doit etre comprise entre %d et %d.\n",
                       annee, ANNEE_DEBUT, ANNEE_DEBUT + ANNEE - 1);
            } 
            else {
                int index = annee - ANNEE_DEBUT;

                printf("Annee %d : %d accidents | Indemnes: %d, Tues: %d, Graves: %d, Legers: %d, Inconnu: %d\n",
                       annee,
                       tab[index].nb_accident,
                       tab[index].severite.indemme,
                       tab[index].severite.tues,
                       tab[index].severite.blesses_graves,
                       tab[index].severite.blesses_legers,
                       tab[index].severite.inconnu);
            }
        }
    }
}