#ifndef _BEST_SCORE_H_
#define _BEST_SCORE_H_
#include <MLV/MLV_all.h>

void maj_score(int t[], int score_actuel);
/* Ajout : affiche le classement des 10 meilleurs scores. */
void interface_best_score(MLV_Font *font_titre, MLV_Font *font_boutons, int t[]);
void enregistrer_score(int t[], int score);

#endif
