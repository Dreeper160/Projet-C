#ifndef _ENNEMI_H
#define _ENNEMI_H
#include "constante.h"
#include "entite.h"
#include <MLV/MLV_all.h>
#include <stdlib.h>

void init_ennemi(entite *e, int x_depart, int y_depart);
void charger_images_ennemi(MLV_Image **sprite_ennemi, int n);
void afficher_ennemi(entite e, MLV_Image *sprite_ennemi);
void deplacer_ennemi(entite *e, int map[LIGNES][COLONNES]);
void joueur_touche_ennemi(entite e, entite *j);
void liberer_images_ennemi(MLV_Image *sprite_ennemi);

#endif