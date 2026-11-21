#include "lecture_csv.h"
#include <stdio.h>
#include <stdlib.h>



void lesctureDoc(char *nomFichier, Accident tab[ANNEE]){

    FILE *fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        exit(1);
    }


    char ligne[256];
    fgets(ligne, sizeof(ligne), fichier); // Lire la première ligne (en-tête) et l'ignorer
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        int annee, ID, severite;
        if (sscanf(ligne, "%d;%d;%d", &annee, &ID, &severite) == 3) {
            if (annee >= ANNEE_DEBUT && annee < ANNEE_DEBUT + ANNEE) {
                int index = annee - ANNEE_DEBUT;
                tab[index].nb_accident++;
                switch (severite) {
                    case 1:
                        tab[index].severite.indemme++;
                        break;
                    case 2:
                        tab[index].severite.blesses_legers++;
                        break;
                    case 3:
                        tab[index].severite.blesses_graves++;
                        break;
                    case 4:
                        tab[index].severite.tues++;
                        break;
                    default:
                        printf("Gravité inconnue pour l'année %d et l'ID %d.\n", annee, ID);
                        break;
                }
            } else {
                printf("Année %d hors de la plage attendue.\n", annee);
            }
        } else {
            printf("Format de ligne incorrect : %s\n", ligne);
        }

}
}