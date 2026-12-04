#ifndef CH_STATS_H
#define CH_STATS_H

#include "YD_stats.h"
#include "AD_stats.h"
#define LIGNE_CHMAX 256


typedef struct nom {
    Place type;
    Genre genre;
    int age;
    Severite gravite;
    struct nom *suivant;
} Victime;

typedef struct nom {
    int vehicule_ID;
    int trajet;
    Victime victime;
    struct nom *suivant;
} Vehicule;

typedef struct nom{
    int IDdate;
    int equilibre;
    Vehicule vehicule;
    struct nom *fg;
    struct nom *fd;
} Accident;



#endif