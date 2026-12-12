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
}Boutons_Menu;

typedef struct{
    int pos_x[NB_MAX];
    int pos_y[NB_MAX];
    char *textes[NB_MAX];
}Menu;

void init_menu(Menu *m);
void verification_font_exist(int x, int y,char *texte, MLV_Font *font_boutons);
void taille_boite(char *texte, MLV_Font *font_boutons, int *w, int *h);
void afficher_menu(Menu *m, Ressources *res);
int detecter_clic_menu(Menu *m, MLV_Font *font_boutons);
void interagir_menu(Partie *p, Ressources *res);
void charger_fond_et_police(Ressources *res);
void liberer_fond_et_police(Ressources *res);

#endif
