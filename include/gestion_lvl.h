#ifndef _GESTION_LVL_H_
#define _GESTION_LVL_H_
#include "types_jeu.h"

void reinitialiser_etat_niveau(Partie *p);
/* Charge le niveau 1 fixe et reinitialise le joueur et le chronometre. */
void demarrer_niveau_1(Partie *p);
/* Genere un niveau aleatoire avec des ennemis et un theme aleatoire. */
void demarrer_niveau_aleatoire(Partie *p);

#endif