#include <stdio.h>
#include <string.h>
#include "YD_stats.h"
#include "YD_lecture_csv.h"
#include "YD_menu_utilisateur.h"
#include "AD_stats.h"
#include "AD_lecture_csv.h"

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
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        AgeData *tete = NULL;
        lecture_doc_age(&tete, argv[2]);

        printf("=== TEST LISTE CHAINEE AGE_DATA ===\n");
        for (AgeData *courant = tete; courant != NULL; courant = courant->suivant) {
            printf("Age %2d ans -> H:%d F:%d | Cond:%d Pass:%d Piet:%d\n",
                   courant->age,
                   courant->genre.homme,
                   courant->genre.femme,
                   courant->place.conducteur,
                   courant->place.passager,
                   courant->place.pietons);
        }

        liberer_liste_age(tete);
    } else {
        printf("Erreur : mode '%s' inconnu (modes : YEAR_DATA, AGE_DATA).\n", argv[1]);
        return 1;
    }

    return 0;
}