#ifndef _JOUEUR_H_
#define _JOUEUR_H_
#include "entite.h"
#include "constante.h"
#include <MLV/MLV_all.h>

/* Charge le sprite du joueur ou laisse sa texture disponible via une forme par defaut. */
void charger_images_joueur(MLV_Image **sprite_joueur);
/* Libere le sprite charge pour le joueur. */
void liberer_images_joueur(MLV_Image *sprite_joueur);
/* Initialise le joueur au centre de la case de depart. */
void initialiser_joueur(entite *j, int x_depart, int y_depart);
/* Affiche le joueur selon son animation et sa direction. */
void afficher_joueur(entite j, MLV_Image *sprite_joueur);
/* Deplace le joueur en verifiant les collisions avec les murs de la grille. */
void deplacer_joueur(entite *j, MLV_Keyboard_button touche, int map[LIGNES][COLONNES]);

#endif