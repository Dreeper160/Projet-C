#ifndef _HUD_H_
#define _HUD_H_
#include "constante.h"
#include <MLV/MLV_all.h>
#include <time.h>

void afficher_hud(int lvl, int score, int timer, MLV_Font *font_hud);
int calculer_temps_restant(time_t debut_niveau, int duree_max);


#endif
