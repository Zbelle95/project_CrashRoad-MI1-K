#ifndef CH_STATS_H
#define CH_STATS_H
#include "AD_stats.h"

#define LIGNE_CHMAX 256


typedef struct victime {
    int type; // 1 = conducteur, 2 = passager, 3 = pieton
    int genre; // 1 = homme, 2 = femme
    int age;
    int gravite; //1 = indemne, 2 = tue, 3 = blesse grave, 4 = blesse leger
    struct victime *suivant;
} Victime;

typedef struct vehicule {
    char vehicule_ID[50]; //obliger de mettre un char desfois ya des A01
    int trajet;
    Victime *victime;
    struct vehicule *suivant;
} Vehicule;

typedef struct accident_avl {
    long IDdate;
    int equilibre;
    Vehicule *vehicules;
    struct accident_avl *fg;
    struct accident_avl *fd;
} Accident_AVL;


Accident_AVL *enregistrer_victime_CH(Accident_AVL *arbre_accidents, int annee_accident, long accident_ID, char *vehicule_ID, int trajet, int age, int genre, int place, int gravite);

Victime *creer_victime (int place, int genre, int age, int gravite);

Vehicule *creer_vehicule (char *vehicule_ID, int trajet);

Accident_AVL *creer_accident(long cle);

Accident_AVL *rechercher_accident (Accident_AVL *arbre_accidents, long cle);

Accident_AVL *inserer_accident(Accident_AVL *racine, long cle, int *h);

long cleAVL(int annee_accident, long accident_ID);

int max(int a, int b);

int min(int a, int b);

Accident_AVL *reequilibrer(Accident_AVL *racine);

Vehicule *obtenir_ou_creer_vehicule (Accident_AVL *accident, char *vehicule_ID, int trajet);

void liberer_avl(Accident_AVL *racine);
#endif