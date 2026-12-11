#ifndef _AFFICHAGE_H_
#define _AFFICHAGE_H_
#include "types_jeu.h"
#include "ressources.h"

/* Dessine tous les elements de la scene et actualise la fenetre une seule fois. */
void afficher_ennemis(Partie *p, Ressources *res);
void afficher_jeu(Partie *p, Ressources *res);

#endif