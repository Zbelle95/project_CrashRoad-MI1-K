#include <stdio.h>
#include <string.h>
#include "YD_stats.h"
#include "YD_lecture_csv.h"
#include "YD_menu_utilisateur.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage : %s <MODE> <fichier.csv>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        Accident tab[ANNEE];
        initialiser_tab(tab);
        lecture_doc(tab, argv[2]);
        display(tab);
    } else {
        printf("Erreur : mode '%s' inconnu (mode attendu : YEAR_DATA).\n", argv[1]);
        return 1;
    }

    return 0;
}