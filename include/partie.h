#ifndef _PARTIE_H_
#define _PARTIE_H_
#include "types_jeu.h"

/* Initialise tous les champs de Partie a leurs valeurs de depart. */
void initialiser_partie(Partie *p);
/* Met a jour les deplacements, bombes, bonus et explosions. */
void mettre_a_jour_partie(Partie *p);

#endif