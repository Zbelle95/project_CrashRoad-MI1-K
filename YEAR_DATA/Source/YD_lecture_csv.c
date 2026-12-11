#include "YD_lecture_csv.h"
#include "YD_stats.h"
#include <stdio.h>
#include <stdlib.h>



void lecture_doc(Accident tab[ANNEE], char *nom_fichier){

    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        exit(1);
    }


    char ligne[LIGNE];
    fgets(ligne, sizeof(ligne), fichier); // Lire la première ligne (en-tête) et l'ignorer
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        int annee, ID, severite;
        if (sscanf(ligne, "%d;%d;%*d;%*d;%*d;%d", &annee, &ID, &severite) == 3) {
            if (annee >= ANNEE_DEBUT && annee < ANNEE_DEBUT + ANNEE) {
                int index = annee - ANNEE_DEBUT;
                if(tab[index].nb_accident < ID){
                    tab[index].nb_accident = ID;
                } // Met à jour le nombre d'accidents si l'ID est plus grand que le précédent
                switch (severite) {
                    case 1:
                        tab[index].severite.indemme++;
                        break;
                    case 2:
                        tab[index].severite.tues++;
                        break;
                    case 3:
                        tab[index].severite.blesses_graves++;
                        break;
                    case 4:
                        tab[index].severite.blesses_legers++;
                        break;
                    default:
                        tab[index].severite.inconnu++;
                        break;
                }
            } else {
                printf("Année %d hors de la plage attendue.\n", annee);
            }
        } else {
            printf("Format de ligne incorrect : %s\n", ligne);
        }

}
fclose(fichier);
}