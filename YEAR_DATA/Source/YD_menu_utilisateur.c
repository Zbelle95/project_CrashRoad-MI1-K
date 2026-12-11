#include <stdio.h>
#include "YD_menu_utilisateur.h"

void display(Accident tab[ANNEE]) {
    int annee = 0;
    int saisie_valide = 0;

    while (!saisie_valide) {
        printf("Entrez une annee (%d - %d) : ", ANNEE_DEBUT, ANNEE_DEBUT + ANNEE - 1);

        if (scanf("%d", &annee) != 1) {
            printf("Erreur : veuillez entrer une année valide.\n");
            while (getchar() != '\n'); // Vide le tampon clavier pour eviter une boucle infinie
        } else if (annee < ANNEE_DEBUT || annee >= ANNEE_DEBUT + ANNEE) {
            printf("Erreur : l'annee %d doit etre comprise entre %d et %d.\n",
                   annee, ANNEE_DEBUT, ANNEE_DEBUT + ANNEE - 1);
        } else {
            saisie_valide = 1;
        }
    }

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