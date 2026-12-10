#ifndef _SAUVEGARDE_H_
#define _SAUVEGARDE_H_
#include <stdio.h>
#include "constante.h"
#include "entite.h"

int sauvegarder_partie(int nb, int map[LIGNES][COLONNES], int nb_lvl, entite j, entite e[], int nb_ennemi, int timer, int theme_actuel, int best_score[]);
int charger_partie(int nb, int map[LIGNES][COLONNES], int *nb_lvl, entite *j, entite e[], int *nb_ennemi, int *timer, int *theme_actuel, int best_score[]);

#endif