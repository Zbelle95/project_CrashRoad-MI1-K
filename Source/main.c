#include <stdio.h>
#include "stats.h"
#include "lecture_csv.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage : %s <chemin_vers_fichier.csv>\n", argv[0]);
        return 1;
    }

    Accident tab[ANNEE];
    initialiser_tab(tab);
    lecture_doc(tab, argv[1]);

    for (int i = 0; i < ANNEE; i++) {
        printf("Annee %d : %d accidents | Indemnes: %d, Tues: %d, Graves: %d, Legers: %d\n",
               ANNEE_DEBUT + i,
               tab[i].nb_accident,
               tab[i].severite.indemme,
               tab[i].severite.tues,
               tab[i].severite.blesses_graves,
               tab[i].severite.blesses_legers);
    }

    return 0;
}