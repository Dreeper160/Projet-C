#ifndef _MENU_DU_JEU_H_
#define _MENU_DU_JEU_H_
#include <MLV/MLV_all.h>
#include "constante.h"
#include "types_jeu.h"

typedef enum{
    quitter = 0,
    jouer = 1,
    charger = 2,
    meilleurs_score = 3, /* Ajout : remplace Options par Meilleurs Scores */
    menu_pause = 4
} Etat;

typedef struct{
    int pos_x[NB_MAX];
    int pos_y[NB_MAX];
    char *textes[NB_MAX];
}menu;

void initialiser_menu();
void afficher_menu(menu *m, MLV_Font *font_titre, MLV_Font *font_boutons);
void interagir_menu(Partie *p, Ressources *res);

#endif
