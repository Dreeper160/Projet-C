#ifndef _MENU_DU_JEU_H_
#define _MENU_DU_JEU_H_
#include <MLV/MLV_all.h>
#include "constante.h"

typedef enum{
    quitter = 0,
    jouer = 1,
    charger = 2,
    meilleurs_score = 3,
    menu_pause = 4
} Etat;

typedef struct{
    int pos_x[NB_MAX];
    int pos_y[NB_MAX];
    char *textes[NB_MAX];
}menu;

menu initialiser_menu();
void afficher_menu(MLV_Font *font_titre, MLV_Font *font_boutons);
int interagir_menu(MLV_Font *font_boutons);

#endif
