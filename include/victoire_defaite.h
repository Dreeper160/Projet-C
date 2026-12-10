#ifndef _VICTOIRE_DEFAITE_H_
#define _VICTOIRE_DEFAITE_H_
#include "constante.h"
#include "entite.h"

typedef struct{
    int pos_x_v[NB_MAX_V_D];
    int pos_y_v[NB_MAX_V_D];
    char *textes[NB_MAX_V_D];
}defaite;

typedef struct{
    int pos_x_v[NB_MAX_V_D];
    int pos_y_v[NB_MAX_V_D];
    char *textes[NB_MAX_V_D];
}victoire;

typedef enum{
    Continuer_v = 1,
    Menu_principale_v = 2
} Etats_victoire;

typedef enum{
    Rejouer = 1,
    Menu_principale_d = 2
}Etats_defaite;

int verif_victoire(int map[LIGNES][COLONNES], int nb_ennemis);
int verif_defaite(int t, entite j);
defaite init_def(void);
victoire init_vic(void);
void interface_victoire(MLV_Font *font_titre, MLV_Font *font_boutons);
void interface_defaite(MLV_Font *font_titre, MLV_Font *font_boutons);
int interagir_v(MLV_Font *font_boutons);
int interagir_d(MLV_Font *font_boutons);

#endif
