#include "CH_stats.h"
#include <stdio.h>
#include "AD_stats.h"
#include <stdlib.h>
#include <string.h>


 long cleAVL(int annee_accident, long accident_ID) {
    return ((long)annee_accident * 100000000) + accident_ID;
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
Vehicule *creer_vehicule (int vehicule_ID, int trajet) {

    Vehicule *voiture = malloc(sizeof(Vehicule));

    if (voiture == NULL) {
        printf("Erreur d'allocation memoire pour un vehicule.\n");
        exit(1);
    }

    voiture->vehicule_ID = vehicule_ID;
    voiture->trajet = trajet;
    voiture->victime = NULL;
    voiture->suivant = NULL;

    return voiture;
}

// Cree un noeud accident pour l'AVL
Accident_AVL *creer_accident(long cle) {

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
Accident_AVL *rechercher_accident (Accident_AVL *arbre_accidents, long cle) {
    
    if (arbre_accidents == NULL) {
        return NULL;
    }
    else if (cle == arbre_accidents->IDdate) {
        return arbre_accidents;
    }
    else if (cle < arbre_accidents->IDdate) {
        return rechercher_accident(arbre_accidents->fg, cle);
    }
    else {
        return rechercher_accident(arbre_accidents->fd, cle);
    }
}

// Cherche un vehicule dans l'accident ou l'ajoute a la fin de la liste
Vehicule *obtenir_ou_creer_vehicule (Accident_AVL *accident, int vehicule_ID, int trajet) {
    
    Vehicule *courant = accident->vehicules;
    Vehicule *precedent = NULL;

    while (courant != NULL) {

        if (courant->vehicule_ID == vehicule_ID) {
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

int min(int a, int b) {
    if (a < b) {
        return a;
    } else {
        return b;
    }
}

int max(int a, int b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}

Accident_AVL *rotation_gauche(Accident_AVL *racine) {
    Accident_AVL *pivot = racine->fd;
    racine->fd = pivot->fg;
    pivot->fg = racine;

    // Mettre à jour les équilibres
    int equilibre_racine = racine->equilibre;
    int equilibre_pivot = pivot->equilibre;
    racine->equilibre = equilibre_racine - 1 - max(equilibre_pivot, 0);
    pivot->equilibre = min(equilibre_racine - 2, min(equilibre_racine + equilibre_pivot - 2, equilibre_pivot - 1));

    return pivot;
}

Accident_AVL *rotation_droite(Accident_AVL *racine) {
    Accident_AVL *pivot = racine->fg;
    racine->fg = pivot->fd;
    pivot->fd = racine;

    // Mettre à jour les équilibres
    int equilibre_racine = racine->equilibre;
    int equilibre_pivot = pivot->equilibre;
    racine->equilibre = equilibre_racine + 1 - min(equilibre_pivot, 0);
    pivot->equilibre = max(equilibre_racine + 2, max(equilibre_racine + equilibre_pivot + 2, equilibre_pivot + 1));

    return pivot;
}

 Accident_AVL *reequilibrer(Accident_AVL *racine) {
    if (racine->equilibre > 1) {
        if (racine->fd->equilibre < 0) {
            racine->fd = rotation_droite(racine->fd);
        }
        return rotation_gauche(racine);
    } else if (racine->equilibre < -1) {
        if (racine->fg->equilibre > 0) {
            racine->fg = rotation_gauche(racine->fg);
        }
        return rotation_droite(racine);
    }
    return racine;
}

Accident_AVL *inserer_accident(Accident_AVL *racine, long cle, int *h) {
    if (racine == NULL) {
        *h = 1;
        return creer_accident(cle);
    }

    if (cle < racine->IDdate) {
        racine->fg = inserer_accident(racine->fg, cle, h);
        if (*h == 1) {
            racine->equilibre--;
            if (racine->equilibre == 0) {
                *h = 0;
            } else if (racine->equilibre == -2) {
                racine = reequilibrer(racine);
                *h = 0;
            }
        }
    } else if (cle > racine->IDdate) {
        racine->fd = inserer_accident(racine->fd, cle, h);
        if (*h == 1) {
            racine->equilibre++;
            if (racine->equilibre == 0) {
                *h = 0;
            } else if (racine->equilibre == 2) {
                racine = reequilibrer(racine);
                *h = 0;
            }
        }
    } else {
        *h = 0; // L'accident existe déjà, la hauteur ne change pas
    }

    return racine;
}


Accident_AVL *enregistrer_victime_CH(Accident_AVL *arbre_accidents, int annee_accident, long accident_ID, int vehicule_ID, int trajet, int age, int genre, int place, int gravite) {
    long cle = cleAVL(annee_accident, accident_ID);
    Accident_AVL *accident = rechercher_accident(arbre_accidents, cle);

    if (accident == NULL) {
        int h = 0;
        arbre_accidents = inserer_accident(arbre_accidents, cle, &h);
        accident = rechercher_accident(arbre_accidents, cle);
    }

    Vehicule *voiture = obtenir_ou_creer_vehicule(accident, vehicule_ID, trajet);
    ajouter_victime(voiture, place, genre, age, gravite);

    return arbre_accidents;
}

void liberer_avl(Accident_AVL *racine) {
    if (racine == NULL) {
        return;
    }

    //Libére d'abord les sous-arbres gauche et droit
    liberer_avl(racine->fg);
    liberer_avl(racine->fd);

    //Libére la liste des véhicules de cet accident
    Vehicule *voiture_courante = racine->vehicules;
    while (voiture_courante != NULL) {
        
        //Libére d'abord toutes les victimes de ce véhicule
        Victime *victime_courante = voiture_courante->victime;
        while (victime_courante != NULL) {
            Victime *victime_suivante = victime_courante->suivant;
            free(victime_courante);
            victime_courante = victime_suivante;
        }

        //Libére ensuite le maillon véhicule
        Vehicule *voiture_suivante = voiture_courante->suivant;
        free(voiture_courante);
        voiture_courante = voiture_suivante;
    }

    //Libére enfin le nœud accident lui-même
    free(racine);
}