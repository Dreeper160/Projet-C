#ifndef _ENEMIS_H
#define _ENEMIS_H
#include <MLV/MLV_all.h>

void init_enemis(entite *e, int x_depart, int y_depart);

void afficher_enemis(entite tab[], int nb);

void deplacer_enemis(entite *e, int map[LIGNES][COLONNES]);

#endif