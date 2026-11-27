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


    
#endif
