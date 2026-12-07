#include "CH_lecture_csv.h"
#include "CH_stats.h"
#include <stdio.h>
#include <stdlib.h>


void lecture_doc_ch (Accident *Avl, char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier (crash DATA) %s\n", nom_fichier);
        return;
    }

    char ligne[LIGNE_CHMAX];

    int annee_accident,accident_ID, vehicule_ID, place, gravite, genre, annee_naissance, trajet;
    fgets(ligne, sizeof(ligne), fichier); // Lire la première ligne (en-tête) et l'ignorer
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        if (sscanf(ligne, "%d;%d;%d;%*d;%d;%d;%d;%d;%d", &annee_accident, &accident_ID, &vehicule_ID, &place, &gravite, &genre, &annee_naissance, &trajet) == 8) {
            int age = calculerAge(annee_accident, annee_naissance);
            int cle = cleAVL(annee_accident, accident_ID);
            enregistrer_victime_CH(Avl, annee_accident, vehicule_ID, trajet, age, genre, place, gravite);
        }
    }

    fclose(fichier);
}