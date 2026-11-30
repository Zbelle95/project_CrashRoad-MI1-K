#include "AD_stats.h"
#include <stdio.h>
#include <stdlib.h>


AgeData *creer_chainon_age (int age) {

    AgeData *nouveau = malloc(sizeof(AgeData));

    if (nouveau == NULL) {
        printf("Echec d'allocation memoire \n");
        exit(1);
    }

    nouveau->age = age;

    nouveau->genre.femme.conducteur = 0;
    nouveau->genre.femme.passager = 0;
    nouveau->genre.femme.pietons = 0;

    nouveau->genre.homme.conducteur = 0;
    nouveau->genre.homme.passager = 0;
    nouveau->genre.homme.pietons = 0;

    nouveau->suivant = NULL;

    return nouveau;
}


AgeData *obtenir_ou_creer_chainon (AgeData **liste_age, int age) {

    AgeData *courant = *liste_age;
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
        *liste_age = nouveau;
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


void enregistrer_victime_age (AgeData **liste_age, int age, int genre, int place) {

    if (age < 0 || age > 130) {
        return;
    }

    AgeData *maillon = obtenir_ou_creer_chainon(liste_age, age);

    if (genre == 1) {
        switch (place) {
            case 1:
                maillon->genre.homme.conducteur++;
                break;
            case 2:
                maillon->genre.homme.passager++;
                break;
            case 3:
                maillon->genre.homme.pietons++;
                break;
            default:
                break;
        }
    } 
    
    else if (genre == 2) {
        switch (place) {
            case 1:
                maillon->genre.femme.conducteur++;
                break;
            case 2:
                maillon->genre.femme.passager++;
                break;
            case 3:
                maillon->genre.femme.pietons++;
                break;
            default:
                break;
        }
    }
}


void liberer_liste_age (AgeData *liste_age) {

    while (liste_age != NULL) {
        AgeData *a_supprimer = liste_age;
        liste_age = liste_age->suivant;
        free(a_supprimer);
    }
}


 
//compte les victimes dans une structure place 
int compter_dans_place (Place p, int filtre_place) {

    if (filtre_place == 0) {
        return p.conducteur + p.passager + p.pietons;
    }

    if (filtre_place == 1) {
        return p.conducteur;
    }

    if (filtre_place == 2) {
        return p.passager;
    }

    if (filtre_place == 3) {
        return p.pietons;
    }
    return 0;
}

//Compte les victimes d'un maillon selon les deux filtres genre et place
int compter_victimes (AgeData *maillon, int filtre_genre, int filtre_place) {

    if (filtre_genre == 0) {
        return compter_dans_place(maillon->genre.homme, filtre_place) +
           compter_dans_place(maillon->genre.femme, filtre_place);
    }
    
    if (filtre_genre == 1) {
        return compter_dans_place(maillon->genre.homme, filtre_place);
    }

    if (filtre_genre == 2) {
        return compter_dans_place(maillon->genre.femme, filtre_place);
    }
    return 0;
}

//Calcule le total sur toute la liste pour une combinaison de filtre
int calculer_total_filtre (AgeData *liste_age, int filtre_genre, int filtre_place) {

    int total = 0;

    for (AgeData *c = liste_age; c != NULL; c = c->suivant) {
        total += compter_victimes(c, filtre_genre, filtre_place);
    }

    return total;
}

//Calcul du pourcentage en float
float calculer_pourcentage (int valeur, int total) {

    if (total <= 0) {
        return 0;
    }

    return ((float)valeur * 100) / (float)total;
}