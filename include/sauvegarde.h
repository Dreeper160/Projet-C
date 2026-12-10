#ifndef _SAUVEGARDE_H_
#define _SAUVEGARDE_H_
#include "types_jeu.h"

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

int sauvegarder_partie(Partie *p, int slot);
int charger_partie(Partie *p, int slot);

Sauvegarde init_interface_charger_p_sauver(void);
int afficher_charger_p_sauver(MLV_Font *font_titre, MLV_Font *font_boutons);
int interagir_charger_p_sauver(MLV_Font *font_boutons);
int choisir_slot_chargement(MLV_Font *font_titre, MLV_Font *font_boutons);

void charger_best_scores(int t[]);
int sauvegarder_best_scores(int t[]);

#endif
