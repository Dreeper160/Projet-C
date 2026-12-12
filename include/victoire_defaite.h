#ifndef _VICTOIRE_DEFAITE_H_
#define _VICTOIRE_DEFAITE_H_
#include "constante.h"
#include "entite.h"
#include <MLV/MLV_all.h>

/* Repris de main : boutons de l'ecran de defaite */
typedef struct{
    int pos_x_v[NB_MAX_V_D];
    int pos_y_v[NB_MAX_V_D];
    char *textes[NB_MAX_V_D];
}defaite;

/* Repris de main : boutons de l'ecran de victoire */
typedef struct{
    int pos_x_v[NB_MAX_V_D];
    int pos_y_v[NB_MAX_V_D];
    char *textes[NB_MAX_V_D];
}victoire;

/* Repris de main : choix possibles sur l'ecran de victoire */
typedef enum{
    Continuer_v = 1,
    Menu_principale_v = 2
} Etats_victoire;

/* Repris de main : choix possibles sur l'ecran de defaite */
typedef enum{
    Rejouer = 1,
    Menu_principale_d = 2
}Etats_defaite;

int verif_victoire(int map[LIGNES][COLONNES], int nb_ennemi);
int verif_defaite(int t, entite j);

/* Repris de main : preparation et affichage des ecrans */
defaite init_def(void);
victoire init_vic(void);
void interface_victoire(MLV_Font *font_titre, MLV_Font *font_boutons);
void interface_defaite(MLV_Font *font_titre, MLV_Font *font_boutons);
int interagir_v(MLV_Font *font_boutons);
int interagir_d(MLV_Font *font_boutons);

#endif
