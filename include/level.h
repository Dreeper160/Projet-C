#ifndef _LEVEL_H_
#define _LEVEL_H_
#include <MLV/MLV_all.h>
#include "constante.h"

typedef struct {
    MLV_Image *sol;
    MLV_Image *mur_cassable;
    MLV_Image *mur_incassable;
} Images_niveau;


/* Charge la configuration statique du premier niveau. */
void rempl_lvl_1(int map[LIGNES][COLONNES]);
/* Remplit une carte aleatoire tout en preservant les murs incassables. */
void rempl_lvl_rand(int map[LIGNES][COLONNES]);
/* Enregistre les cases libres utilisables pour le placement des ennemis. */
int detect_zeros(int tab_x[LIGNES*COLONNES],int tab_y[LIGNES*COLONNES],int map[LIGNES][COLONNES]);
/* Charge les images du sol, des murs cassables et incassables selon le theme. */
void charger_images_niveau(Images_niveau *imgs, int n);
/* Dessine la grille a partir des valeurs numeriques de la carte. */
void afficher_niveau(int map[LIGNES][COLONNES], Images_niveau imgs);
/* Libere les images associees au theme. */
void liberer_images_niveau(Images_niveau *imgs);

#endif