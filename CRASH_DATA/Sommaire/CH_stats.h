#ifndef CH_STATS_H
#define CH_STATS_H

#include "YD_stats.h"
#include "AD_stats.h"


typedef struct {
    Place type;
    Genre genre;
    int age;
    Severite gravite;
    Victime *suivant;
} Victime;

typedef struct {
    int vehicule_ID;
    int trajet;
    Victime victime;
} Vehicule;

typedef struct {
    int IDdate;
    int equilibre;
    Vehicule vehicule;
} Accident;



#endif