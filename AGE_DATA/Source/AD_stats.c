#include "AD_stats.h"
#include <stdio.h>

void initialiserChainon(AgeData *age) {
    age = malloc(sizeof(AgeData));
    if (age == NULL) {
        printf("Erreur d'allocation mémoire Chainon dans Age DATA\n");
        return;
    }
    age->genre.femme = 0;
    age->genre.homme = 0;
    age->place.conducteur = 0;
    age->place.passager = 0;
    age->place.pietons = 0;
    age->age = 0;
    age->suivant = NULL;
}

int calculerAge(int annee_accident, int annee_naissance) {
    return annee_accident - annee_naissance;
}