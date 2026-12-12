#ifndef _BEST_SCORE_H_
#define _BEST_SCORE_H_
#include <MLV/MLV_all.h>
#include "ressources.h"

void maj_score(int t[], int score_actuel);
/* Ajout : affiche le classement des 10 meilleurs scores. */
void verification_font_exist_score(int x, int y, int nb, int s, MLV_Font *font_boutons); /*voir explication menu_du_jeu.c*/
void interface_best_score(Ressources *res, int t[]);
void enregistrer_score(int t[], int score);

#endif
