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
        AgeData *liste_age = NULL;
        lecture_doc_age(&liste_age, argv[2]);

        /* 1. Calcul et affichage des totaux */
        int total_h = 0, total_f = 0;
        int total_cond = 0, total_pass = 0, total_piet = 0;
        calculer_totaux_genre(liste_age, &total_h, &total_f);
        calculer_totaux_place(liste_age, &total_cond, &total_pass, &total_piet);

        printf("=== TOTAUX ===\n");
        printf("Hommes: %d | Femmes: %d (Total: %d)\n", total_h, total_f, total_h + total_f);
        printf("Cond: %d | Pass: %d | Piet: %d (Total: %d)\n\n",
               total_cond, total_pass, total_piet, total_cond + total_pass + total_piet);

        /* 2. Test des pourcentages pour chaque age (filtre = 0 : Tous) */
        printf("=== TEST POURCENTAGES AGE_DATA ===\n");
        for (AgeData *courant = liste_age; courant != NULL; courant = courant->suivant) {
            float pct_h = 0.0f, pct_f = 0.0f;
            float pct_cond = 0.0f, pct_pass = 0.0f, pct_piet = 0.0f;

            calculer_pct_genre(courant, total_h, total_f, 0, &pct_h, &pct_f);
            calculer_pct_place(courant, total_cond, total_pass, total_piet, 0, &pct_cond, &pct_pass, &pct_piet);

            printf("Age %2d ans -> H:%5.2f%% F:%5.2f%% | Cond:%5.2f%% Pass:%5.2f%% Piet:%5.2f%%\n",
                   courant->age, pct_h, pct_f, pct_cond, pct_pass, pct_piet);
        }

        liberer_liste_age(liste_age);
    } else {
        printf("Erreur : mode '%s' inconnu (modes : YEAR_DATA, AGE_DATA).\n", argv[1]);
        return 1;
    }

    return 0;
}