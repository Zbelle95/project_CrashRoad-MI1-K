#ifndef YD_STATS_H
#define YD_STATS_H

#define ANNEE 20
#define ANNEE_DEBUT 2005


typedef struct{
    int indemme;
    int tues;
    int blesses_graves;
    int blesses_legers;
    int inconnu;
}Severite; //compteur par niveau de gravité


typedef struct{
    int nb_accident;
    Severite severite;
} Accident; //Bilan pour une annee


void initialiser_tab (Accident tab[ANNEE]);


#endif