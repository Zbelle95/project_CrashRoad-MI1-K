#include "AD_lecture_csv.h"
#include "AD_stats.h"
#include <stdio.h>

void lectureDocAV(AgeData *age, char *nomFichier) {
    FILE *fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier(age DATA) %s\n", nomFichier);
        return;
    }

    char ligne[LIGNE_MAX];
    int annees_accident, annee_naissance, genretemp, placetemp; 
    fgets(ligne, sizeof(ligne), fichier); // Lire la première ligne (en-tête) et l'ignorer
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        AgeData *nouveau = malloc(sizeof(AgeData));
        if (nouveau == NULL) {
            printf("Erreur d'allocation mémoire pour un nouveau chainon\n");
            fclose(fichier);
            return;
        }
        sscanf(ligne, "%d;%*d;%*d;%*d;%d;%*d;%d;%d", &annees_accident, &placetemp, &genretemp, &annee_naissance);
        nouveau->age = calculerAge(annees_accident, annee_naissance);
        switch (genretemp) {
            case 1:
                nouveau->genre.femme += 0;
                nouveau->genre.homme += 1;
                break;
            case 2:
                nouveau->genre.femme += 1;
                nouveau->genre.homme += 0;
                break;
            default:
                break;
        }
        switch (placetemp) {
            case 1:
                nouveau->place.conducteur += 1;
                nouveau->place.passager += 0;
                nouveau->place.pietons += 0;
                break;
            case 2:
                nouveau->place.conducteur += 0;
                nouveau->place.passager += 1;
                nouveau->place.pietons += 0;
                break;
            case 3:
                nouveau->place.conducteur += 0;
                nouveau->place.passager += 0;
                nouveau->place.pietons += 1;
                break;
            default:
                break;
        }
        nouveau->suivant = age->suivant;
        age->suivant = nouveau;
    }

    fclose(fichier);
}





