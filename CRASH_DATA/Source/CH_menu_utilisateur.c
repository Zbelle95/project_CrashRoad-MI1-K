#include "CH_menu_utilisateur.h"
#include "CH_stats.h"
#include <stdio.h>

void afficher_trajet(int trajet) {
    switch (trajet) {
        case 1:
            printf("Domicile - travail");
            break;
        case 2:
            printf("Domicile - ecole");
            break;
        case 3:
            printf("Courses");
            break;
        case 4:
            printf("Deplacement professionnel");
            break;
        case 5:
            printf("Loisirs");
            break;
        default:
            if (trajet >= 6) {
                printf("Autre");
            } else {
                printf("Non renseigne");
            }
            break;
    }
}

void afficher_type_usager(int type) {
    switch (type) {
        case 1:
            printf("Conducteur");
            break;
        case 2:
            printf("Passager");
            break;
        case 3:
            printf("Pieton");
            break;
        default:
            printf("Inconnu");
            break;
    }
}

void afficher_genre(int genre) {
    switch (genre) {
        case 1:
            printf("Homme");
            break;
        case 2:
            printf("Femme");
            break;
        default:
            printf("Sexe Inconnu");
            break;
    }
}

void afficher_gravite(int gravite) {
    switch (gravite) {
        case 1:
            printf("Indemne");
            break;
        case 2:
            printf("Tue");
            break;
        case 3:
            printf("Blesse grave");
            break;
        case 4:
            printf("Blesse leger");
            break;
        default:
            printf("Inconnue");
            break;
    }
}

void afficher_details_accident (Accident_AVL *accident) {

    if (accident == NULL) {
        printf("Aucun accident trouve pour cette annee et cet ID.\n");
        return;
    }

    printf("\n\n========== DETAILS DE L'ACCIDENT (Cle : %ld) ==========\n", accident->IDdate);

    Vehicule *vehicule = accident->vehicules;

    if (vehicule == NULL) {
        printf("Aucun vehicule enregistre pour cet accident.\n");
        return;
    }

    while (vehicule != NULL) {
        printf("\nVehicule ID : %d | Trajet : ", vehicule->vehicule_ID);
        afficher_trajet(vehicule->trajet);
        printf("\n");

        Victime *victime = vehicule->victime;

        while (victime != NULL) {
            printf("  -> ");
            afficher_type_usager(victime->type);
            printf(" | ");
            afficher_genre(victime->genre);

            if (victime->age == -1) {
                printf(" | Age : Non renseigne");
            } 
            else {
                printf(" | Age : %d ans", victime->age);
            }

            printf(" | Gravite : ");
            afficher_gravite(victime->gravite);
            printf("\n\n");

            victime = victime->suivant;
        }
        vehicule = vehicule->suivant;
    }
}

void menu_utilisateur_CH (Accident_AVL *arbre_accidents) {

    if (arbre_accidents == NULL) {
        printf("Aucune donnee d'accident n'a ete chargee.\n");
        return;
    }

    int annee = -1;
    long accident_ID = 0;

    while (annee != 0) {

        printf("\n========== RECHERCHE D'ACCIDENT ==========\n\n");
        printf("Entrez l'annee de l'accident (ou 0 pour quitter) : ");

        int valide = 0;

        while (!valide) {

            if (scanf("%d", &annee) != 1) {
                printf("Saisie invalide. Entrez une annee : ");
                while (getchar() != '\n');
            } 
            else if (getchar() != '\n') {
                printf("Saisie invalide (pas de lettres). Entrez une annee : ");
                while (getchar() != '\n');
            } 
            else {
                valide = 1;
            }
        }

        if (annee != 0) {
            printf("Entrez l'ID de l'accident (collision_id) : ");

            valide = 0;
            while (!valide) {

                if (scanf("%ld", &accident_ID) != 1) {
                    printf("Saisie invalide. Entrez un ID : ");
                    while (getchar() != '\n');
                } 
                else if (getchar() != '\n') {
                    printf("Saisie invalide (pas de lettres). Entrez un ID : ");
                    while (getchar() != '\n');
                } 
                else {
                    valide = 1;
                }
            }

            long cle = cleAVL(annee, accident_ID);
            Accident_AVL *accident = rechercher_accident(arbre_accidents, cle);
            afficher_details_accident(accident);
        }
    }
}