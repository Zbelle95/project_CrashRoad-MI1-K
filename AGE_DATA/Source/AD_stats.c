#include "AD_stats.h"
#include <stdio.h>
#include <stdlib.h>


AgeData *creer_chainon_age (int age) {

    AgeData *nouveau = malloc(sizeof(AgeData));

    if (nouveau == NULL) {
        fprintf(stderr, "Echec d'allocation memoire \n");
        exit(1);
    }

    nouveau->age = age;
    nouveau->genre.femme = 0;
    nouveau->genre.homme = 0;
    nouveau->place.conducteur = 0;
    nouveau->place.passager = 0;
    nouveau->place.pietons = 0;
    nouveau->suivant = NULL;

    return nouveau;
}


AgeData *obtenir_ou_creer_chainon (AgeData **tete, int age) {

    AgeData *courant = *tete;
    AgeData *precedent = NULL;

    while (courant != NULL && courant->age < age) {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant != NULL && courant->age == age) {
        return courant;
    }

    AgeData *nouveau = creer_chainon_age(age);
    nouveau->suivant = courant;

    if (precedent == NULL) {
        *tete = nouveau;
    } else {
        precedent->suivant = nouveau;
    }

    return nouveau;
}


int calculerAge (int annee_accident, int annee_naissance) {

    if (annee_naissance <= 0 || annee_accident < annee_naissance) {
        return -1;
    }

    return annee_accident - annee_naissance;
}


void enregistrer_victime_age (AgeData **tete, int age, int genre, int place) {

    if (age < 0 || age > 100) {
        exit(1);
    }

    AgeData *maillon = obtenir_ou_creer_chainon(tete, age);

    switch (genre) {
        case 1:
            maillon->genre.homme++;
            break;
        case 2:
            maillon->genre.femme++;
            break;
        default:
            break;
    }

    switch (place) {
        case 1:
            maillon->place.conducteur++;
            break;
        case 2:
            maillon->place.passager++;
            break;
        case 3:
            maillon->place.pietons++;
            break;
        default:
            break;
    }
}


void liberer_liste_age(AgeData *tete) {

    while (tete != NULL) {
        AgeData *a_supprimer = tete;
        tete = tete->suivant;
        free(a_supprimer);
    }
}