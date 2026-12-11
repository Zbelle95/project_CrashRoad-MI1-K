// On ne laisse pas sa session ouverte (Kilian)
#include <stdio.h>
#include <string.h>
#include "YD_stats.h"
#include "YD_lecture_csv.h"
#include "YD_menu_utilisateur.h"
#include "AD_stats.h"
#include "AD_lecture_csv.h"
#include "AD_menu_utilisateur.h"
#include "CH_stats.h"
#include "CH_lecture_csv.h"
#include "CH_menu_utilisateur.h"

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
        menu_age_data(liste_age);
        liberer_liste_age(liste_age);
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        Accident_AVL *arbre_accidents = lecture_doc_ch(argv[2]);
        if (arbre_accidents != NULL) {
            menu_utilisateur_CH(arbre_accidents);
            liberer_avl(arbre_accidents);
        }
    } else {
        printf("Erreur : mode '%s' inconnu (modes : YEAR_DATA, AGE_DATA, CRASH_DATA).\n", argv[1]);
        return 1;
    }

    return 0;
}
