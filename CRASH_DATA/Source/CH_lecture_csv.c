#include "CH_lecture_csv.h"
#include "CH_stats.h"
#include "AD_stats.h"
#include <stdio.h>
#include <stdlib.h>

Accident_AVL *lecture_doc_ch(char *nom_fichier) {

    FILE *fichier = fopen(nom_fichier, "r");

    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier (crash DATA) %s\n", nom_fichier);
        return NULL;
    }

    Accident_AVL *arbre_accidents = NULL;

    char ligne[LIGNE_CHMAX];
    long accident_ID;
    int annee_accident, place, gravite, genre, annee_naissance, trajet;
    char vehicule_ID[50];

    fgets(ligne, sizeof(ligne), fichier); // Lire la premiere ligne et l'ignorer

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        if (sscanf(ligne, "%d;%ld;%[^;];%*d;%d;%d;%d;%d;%d",
                   &annee_accident, &accident_ID, vehicule_ID,
                   &place, &gravite, &genre, &annee_naissance, &trajet) == 8) {

            int age = calculerAge(annee_accident, annee_naissance);
            arbre_accidents = enregistrer_victime_CH(arbre_accidents, annee_accident, accident_ID, vehicule_ID, trajet, age, genre, place, gravite);
        }
    }

    fclose(fichier);
    
    return arbre_accidents;
}