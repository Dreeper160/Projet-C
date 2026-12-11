#ifndef _MENU_DU_JEU_H_
#define _MENU_DU_JEU_H_
#include "constante.h"
#include "types_jeu.h"
#include "ressources.h"
#include <MLV/MLV_all.h>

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

void afficher_menu(menu *m, Ressources *res);
void interagir_menu(Partie *p, Ressources *res);
void charger_fond_et_police(Ressources *res);
void liberer_fond_et_police(Ressources *res);

#endif
