#ifndef AD_STATS_H
#define AD_STATS_H

typedef struct {
    int conducteur;
    int passager;
    int pietons;
} Place;

typedef struct {
    Place femme;
    Place homme;
} Genre;

typedef struct age_data {
    Genre genre;
    int age;
    struct age_data *suivant;
} AgeData;

AgeData *creer_chainon_age (int age);
AgeData *obtenir_ou_creer_chainon (AgeData **liste_age, int age);
int calculerAge (int annee_accident, int annee_naissance);
void enregistrer_victime_age(AgeData **tete, int age, int genre, int place);
void liberer_liste_age(AgeData *liste_age);
int compter_dans_place (Place p, int filtre_place);
int compter_victimes (AgeData *maillon, int filtre_genre, int filtre_place);
int calculer_total_filtre (AgeData *liste_age, int filtre_genre, int filtre_place);
float calculer_pourcentage (int valeur, int total);

    
#endif
