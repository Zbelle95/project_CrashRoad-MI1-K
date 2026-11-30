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

void calculer_totaux_genre(AgeData *liste_age, int *total_h, int *total_f);
void calculer_totaux_place(AgeData *liste_age, int *total_cond, int *total_pass, int *total_piet);
float calculer_pourcentage(int valeur, int total);
void calculer_pct_genre(AgeData *maillon, int total_h, int total_f, int filtre_genre, float *pct_h, float *pct_f);
void calculer_pct_place(AgeData *maillon, int total_cond, int total_pass, int total_piet, int filtre_place, float *pct_cond, float *pct_pass, float *pct_piet);

    
#endif
