#ifndef EVENEMENTS_H
#define EVENEMENTS_H
#include "types_jeu.h"

/* Met la partie en pause et attend le choix du joueur. */
void gerer_pause(Partie *p, Ressources *res);
/* Detecte la pause (Echap) ou une direction (Fleches / ZQSD). */
void gerer_directions_et_pause(Partie *p, Ressources *res);
/* Gere la pose de bombe avec anti-rebond sur la touche E. */
void gerer_pose_bombe(Partie *p);
/* Raccourcis clavier de test (a retirer pour le rendu final). */
void gerer_raccourcis_test(Partie *p);
/* Gere les boutons des ecrans de victoire et de defaite. */
void gerer_fin_de_partie(Partie *p, Ressources *res);
/* Recupere et traite toutes les commandes clavier pour l'image courante. */
void gerer_evenements(Partie *p, Ressources *res);

#endif