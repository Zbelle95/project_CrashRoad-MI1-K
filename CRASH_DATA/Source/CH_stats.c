#include "CH_stats.h"
#include <stdio.h>
#include <stdlib.h>
#include "AD_stats.h"

int cleAVL(int annee_accident, int accident_ID) {
    return (annee_accident * 100000000) + accident_ID;
}


// Cree le maillon d'une victime
Victime *creer_victime (int place, int genre, int age, int gravite) {
    
    Victime *nouvelle = malloc(sizeof(Victime));

    if (nouvelle == NULL) {
        printf("Erreur d'allocation memoire pour une victime.\n");
        exit(1);
    }

    nouvelle->type = place;
    nouvelle->genre = genre;
    nouvelle->age = age;
    nouvelle->gravite = gravite;
    nouvelle->suivant = NULL;

    return nouvelle;
}

// Cree un maillon vehicule
Vehicule *creer_vehicule (char *vehicule_ID, int trajet) {

    Vehicule *voiture = malloc(sizeof(Vehicule));

    if (voiture == NULL) {
        printf("Erreur d'allocation memoire pour un vehicule.\n");
        exit(1);
    }

    strcpy(voiture->vehicule_ID, vehicule_ID);
    voiture->trajet = trajet;
    voiture->victime = NULL;
    voiture->suivant = NULL;

    return voiture;
}

// Cree un noeud accident pour l'AVL
Accident_AVL *creer_accident(int cle) {

    Accident_AVL *nouvel_accident = malloc(sizeof(Accident_AVL));
    
    if (nouvel_accident == NULL) {
        printf("Erreur d'allocation memoire pour un accident.\n");
        exit(1);
    }

    nouvel_accident->IDdate = cle;
    nouvel_accident->equilibre = 0;
    nouvel_accident->vehicules = NULL;
    nouvel_accident->fg = NULL;
    nouvel_accident->fd = NULL;

    return nouvel_accident;
}

// Recherche un accident dans l'AVL a partir de sa cle
Accident_AVL *rechercher_accident (Accident_AVL *arbre_accidents, int cle) {
    
    if (arbre_accidents == NULL) {
        return NULL;
    }
    else if (cle == arbre_accidents->IDdate) {
        return arbre_accidents;
    }
    else if (cle < arbre_accidents->IDdate) {
        return rechercher_accident(arbre_accidents->fg, cle);
    }
    else if (cle > arbre_accidents->IDdate) {
        return rechercher_accident(arbre_accidents->fd, cle);
    }
}

// Cherche un vehicule dans l'accident ou l'ajoute a la fin de la liste
Vehicule *obtenir_ou_creer_vehicule (Accident_AVL *accident, char *vehicule_ID, int trajet) {
    
    Vehicule *courant = accident->vehicules;
    Vehicule *precedent = NULL;

    while (courant != NULL) {

        if (strcmp(courant->vehicule_ID, vehicule_ID) == 0) {
            return courant;
        }

        precedent = courant;
        courant = courant->suivant;
    }

    Vehicule *nouveau = creer_vehicule(vehicule_ID, trajet);

    if (precedent == NULL) {
        accident->vehicules = nouveau;
    } 
    else {
        precedent->suivant = nouveau;
    }

    return nouveau;
}

// Ajoute une victime a la fin de la liste des victimes du vehicule
void ajouter_victime (Vehicule *voiture, int place, int genre, int age, int gravite) {
    
    Victime *nouvelle = creer_victime(place, genre, age, gravite);

    if (voiture->victime == NULL) {
        voiture->victime = nouvelle;
    } 
    else {

        Victime *courant = voiture->victime;

        while (courant->suivant != NULL) {
            courant = courant->suivant;
        }
        
        courant->suivant = nouvelle;
    }
}