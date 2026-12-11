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

int main (int argc, char *argv[]) {

    //Verification du nombre d'arguments
    if (argc != 3) {
        printf("Usage : %s <YEAR_DATA|AGE_DATA|CRASH_DATA> <fichier.csv>\n", argv[0]);
        return 1;
    }

    //Verification que le fichier CSV existe et peut etre ouvert
    FILE *test_fichier = fopen(argv[2], "r");
    if (test_fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier '%s'.\n", argv[2]);
        return 1;
    }
    fclose(test_fichier);

    //Lancement du mode demander
    if (strcmp(argv[1], "YEAR_DATA") == 0) {

        Accident tab[ANNEE];
        initialiser_tab(tab);
        lecture_doc(tab, argv[2]);
        display(tab);
    } 
    else if (strcmp(argv[1], "AGE_DATA") == 0) {

        AgeData *liste_age = NULL;
        lecture_doc_age(&liste_age, argv[2]);

        if (liste_age == NULL) {
            printf("Erreur : aucune donnee valide trouvee dans '%s'.\n", argv[2]);
            return 1;
        }

        menu_age_data(liste_age);
        liberer_liste_age(liste_age);
    } 
    else if (strcmp(argv[1], "CRASH_DATA") == 0) {

        Accident_AVL *arbre_accidents = lecture_doc_ch(argv[2]);

        if (arbre_accidents == NULL) {
            printf("Erreur : aucune donnee valide trouvee dans '%s'.\n", argv[2]);
            return 1;
        }

        menu_utilisateur_CH(arbre_accidents);
        liberer_avl(arbre_accidents);
    } 
    else {
        printf("Erreur : mode '%s' inconnu (modes valides : YEAR_DATA, AGE_DATA, CRASH_DATA).\n", argv[1]);
        return 1;
    }

    return 0;
}