#ifndef AD_STATS_H
#define AD_STATS_H

typedef struct {
    int femme;
    int homme;
} Genre;

typedef struct {
    int conducteur;
    int passager;
    int pietons;
} Place;


typedef struct age_data {
    Genre genre;
    Place place;
    int age;
    struct age_data *suivant;
} AgeData;

int calculerAge (int annee_accident, int annee_naissance);
void enregistrer_victime_age(AgeData **tete, int age, int genre, int place);
void liberer_liste_age(AgeData *tete);

    
#endif
