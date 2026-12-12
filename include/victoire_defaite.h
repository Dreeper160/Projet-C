#ifndef _VICTOIRE_DEFAITE_H_
#define _VICTOIRE_DEFAITE_H_
#include "constante.h"
#include "entite.h"
#include <MLV/MLV_all.h>
#include "ressources.h"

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
void init_def(defaite *m);
void init_vic(victoire *m);
void verification_font_exist_vic_def(int x, int y, char *textes, MLV_Font *font_boutons);
void taille_boite_vic_def(char *texte, MLV_Font *font_boutons, int *w, int *h);
void afficher_victoire(victoire *m, Ressources *res);
void afficher_defaite(defaite *m, Ressources *res);
int detecter_clic_defaite(defaite *m, MLV_Font *font_boutons);
int detecter_clic_victoire(victoire *m, MLV_Font *font_boutons);
#endif
