#include "CH_stats.h"
#include <stdio.h>
#include <stdlib.h>
#include "AD_stats.h"

int cleAVL(int annee_accident, int accident_ID) {
    return (annee_accident * 100000000) + accident_ID;
}


Vehicule* creer_vehicule (int vehicule_ID,int trajet) {

    Vehicule* voiture = malloc(sizeof(Vehicule));

    if (voiture == NULL) {
        printf("Erreur d'allocation mémoire pour une nouvelle victime.\n");
        exit(1);
    }

    voiture->trajet = trajet;
    voiture->vehicule_ID = vehicule_ID;



    switch ()
    {
    case 
        break;
    
    default:
        break;
    }
    
    return voiture;
}





Accident* creer_accident(int annee_accident, int accident_ID, int equilibre) {
    Accident *nouvel_accident = (Accident *)malloc(sizeof(Accident));
    if (nouvel_accident == NULL) {
        printf("Erreur d'allocation mémoire pour un nouvel accident(AVL).\n");
        exit(EXIT_FAILURE);
    }
    nouvel_accident->IDdate = cleAVL(annee_accident, accident_ID);
    nouvel_accident->equilibre = equilibre;
    nouvel_accident->vehicule.suivant = NULL;
    nouvel_accident->fg = NULL;
    nouvel_accident->fd = NULL;
    return nouvel_accident;
}

Accident* inserer_accident(Accident *racine, int annee_accident, int accident_ID, int equilibre) {
    if (racine == NULL) {
        return creer_accident(annee_accident, accident_ID, equilibre);
    }

    int cle = cleAVL(annee_accident, accident_ID);

    if (cle < racine->IDdate) {
        racine->fg = inserer_accident(racine->fg, annee_accident, accident_ID, equilibre);
    } else if (cle > racine->IDdate) {
        racine->fd = inserer_accident(racine->fd, annee_accident, accident_ID, equilibre);
    } else {
        // L'accident existe déjà dans l'arbre AVL
        printf("L'accident avec l'ID %d existe déjà dans l'arbre AVL.\n", cle);
    }

    return racine;
}