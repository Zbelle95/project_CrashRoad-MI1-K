#ifndef stats.h
#define stats.h

#define ANNEE 20
#define ANNEE_DEBUT 2005

typedef struct MaillonID {
    int collision_ID;
    struct MaillonID;
} MaillonID; //maillon d'une liste chainée pour memoriser les collisionID


typedef struct{
    int indemme;
    int tues;
    int blesses_graves;
    int blesses_legers;
}Severite; //compteur par niveau de gravité


typedef struct{
    int nb_accident;
    Severite severite;
    MaillonID *ID_vu;
} Accident; //Bilan pour une annee


void initialiser_tab (Accident tab[ANNEE]);


#endif stats.h