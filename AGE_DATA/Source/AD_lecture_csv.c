#include "AD_lecture_csv.h"
#include "AD_stats.h"
#include <stdio.h>
#include <stdlib.h>

void lecture_doc_age (AgeData **tete, char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier(age DATA) %s\n", nom_fichier);
        return;
    }

    char ligne[LIGNE_MAX];

    int annees_accident, place, genre, annee_naissance; 
    fgets(ligne, sizeof(ligne), fichier); // Lire la première ligne (en-tête) et l'ignorer
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        if (sscanf(ligne, "%d;%*d;%*d;%*d;%d;%*d;%d;%d", &annees_accident, &place, &genre, &annee_naissance) == 4) {
            int age = calculerAge(annees_accident, annee_naissance);
            enregistrer_victime_age(tete, age, genre, place);
        }
    }

    fclose(fichier);
}





