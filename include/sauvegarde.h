#ifndef _SAUVEGARDE_H_
#define _SAUVEGARDE_H_
#include <stdio.h>
#include "constante.h"
#include "entite.h"

typedef struct {
    int pos_x[NB_MAX];
    int pos_y[NB_MAX];
    char *textes[NB_MAX];
} Sauvegarde;

typedef enum{
    Slot_1 = 1,
    Slot_2 = 2,
    Slot_3 = 3,
    Slot_4 = 4
} Slot;

int sauvegarder_partie(int nb, int map[LIGNES][COLONNES], int nb_lvl, entite j, entite e[], int nb_ennemi, int timer, int theme_actuel, int best_score[]);
int charger_partie(int nb, int map[LIGNES][COLONNES], int *nb_lvl, entite *j, entite e[], int *nb_ennemi, int *timer, int *theme_actuel, int best_score[]);
Sauvegarde init_interface_charger_p_sauver();
int afficher_charger_p_sauver(MLV_Font *font_titre, MLV_Font* font_boutons);
int interagir_charger_p_sauver(MLV_Font *font_boutons);
void boucle_aff(MLV_Font *font_titre, MLV_Font *font_boutons);

#endif