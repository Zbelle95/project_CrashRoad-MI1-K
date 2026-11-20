#ifndef stats.h
#define stats.h

#define Annee 20;


typedef struct{
    int indemme;
    int tues;
    int blesses_graves;
    int blesses_legers;
}Severite;


typedef struct{
    int nb_accident;
    Severite severite;
} Accident;


void creer_tab (Accident tab[Annee]);


#endif stats.h