#include "YD_stats.h"
#include <stdio.h>

//on va remplir le tableau avec des liste chainée 

void initialiser_tab (Accident tab[ANNEE]) {

    for (int i = 0; i < ANNEE; i++){
        tab[i].nb_accident = 0;
        tab[i].severite.indemme = 0;
        tab[i].severite.tues = 0;
        tab[i].severite.blesses_graves = 0;
        tab[i].severite.blesses_legers = 0;
        tab[i].severite.inconnu = 0;
    }
}





