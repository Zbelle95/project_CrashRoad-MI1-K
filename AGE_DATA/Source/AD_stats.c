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
    nouveau->genre.femme = 0;
    nouveau->genre.homme = 0;
    nouveau->place.conducteur = 0;
    nouveau->place.passager = 0;
    nouveau->place.pietons = 0;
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


void liberer_liste_age(AgeData *liste_age) {

    while (liste_age != NULL) {
        AgeData *a_supprimer = liste_age;
        liste_age = liste_age->suivant;
        free(a_supprimer);
    }
}


 
void calculer_totaux_genre (AgeData *liste_age, int* total_h, int* total_f) {

    *total_h = 0;
    *total_f = 0;

    // Calcul des totaux des genres sur toute la liste 
    for (AgeData *c = liste_age; c != NULL; c = c->suivant) {
        *total_h += c->genre.homme;
        *total_f += c->genre.femme;
    }
}

    // Parcourt toute la liste pour compter le total de conducteurs passagers pietons 
void calculer_totaux_place (AgeData *liste_age, int *total_cond, int *total_pass, int *total_piet) {

    *total_cond = 0;
    *total_pass = 0;
    *total_piet = 0;

    for (AgeData *c = liste_age; c != NULL; c = c->suivant) {
        *total_cond += c->place.conducteur;
        *total_pass += c->place.passager;
        *total_piet += c->place.pietons;
    }
}

//Calcule du pourcentage
float calculer_pourcentage(int valeur, int total) {

    if (total <= 0) {
        return 0;
    }
    return ((float)valeur * 100.0f) / (float)total;
}

// Calcule les pourcentages Homme/Femme d'un maillon selon le filtre choisi 
// filtre_genre : 0 = Tous (pyramide double), 1 = Hommes, 2 = Femmes 
void calculer_pct_genre (AgeData *maillon, int total_h, int total_f, int filtre_genre, float *pct_h, float *pct_f) {

    *pct_h = 0;
    *pct_f = 0;

    if (filtre_genre == 0) {
        int total_global = total_h + total_f;
        *pct_h = calculer_pourcentage(maillon->genre.homme, total_global);
        *pct_f = calculer_pourcentage(maillon->genre.femme, total_global);
    } 

    else if (filtre_genre == 1) {
        *pct_h = calculer_pourcentage(maillon->genre.homme, total_h);
    } 

    else if (filtre_genre == 2) {
        *pct_f = calculer_pourcentage(maillon->genre.femme, total_f);
    }
}

// Calcule les pourcentages par type d'usager 
// filtre_place : 0 = Tous, 1 = Conducteurs, 2 = Passagers, 3 = Pietons
void calculer_pct_place (AgeData *maillon, int total_cond, int total_pass, int total_piet, int filtre_place, float *pct_cond, float *pct_pass, float *pct_piet) {
    
    *pct_cond = 0;
    *pct_pass = 0;
    *pct_piet = 0;

    if (filtre_place == 0) {
        int total_global = total_cond + total_pass + total_piet;
        *pct_cond = calculer_pourcentage(maillon->place.conducteur, total_global);
        *pct_pass = calculer_pourcentage(maillon->place.passager, total_global);
        *pct_piet = calculer_pourcentage(maillon->place.pietons, total_global);
    } 
    
    else if (filtre_place == 1) {
        *pct_cond = calculer_pourcentage(maillon->place.conducteur, total_cond);
    } 
    
    else if (filtre_place == 2) {
        *pct_pass = calculer_pourcentage(maillon->place.passager, total_pass);
    } 
    
    else if (filtre_place == 3) {
        *pct_piet = calculer_pourcentage(maillon->place.pietons, total_piet);
    }
}