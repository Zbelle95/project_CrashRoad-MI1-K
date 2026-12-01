#ifndef AD_MENU_UTILISATEUR_H
#define AD_MENU_UTILISATEUR_H

#include "AD_stats.h"

int lire_choix (void);
void afficher_barre (int longueur);
void afficher_pyramide_comparative (AgeData *liste_age, int filtre_place);
void afficher_pyramide_filtree (AgeData *liste_age, int filtre_genre, int filtre_place);
void menu_age_data(AgeData *liste_age);

#endif
