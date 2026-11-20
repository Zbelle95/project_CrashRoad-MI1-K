#include "stats.h"
#include <stdio.h>


void creer_tab (Accident tab[Annee]){

    for (int i = 0; i < Annee; i++){
        tab[i].nb_accident = 0;
        tab[i].severite.indemme = 0;
        tab[i].severite.tues = 0;
        tab[i].severite.blesses_graves = 0;
        tab[i].severite.blesses_legers = 0;
    }
}



