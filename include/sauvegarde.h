#ifndef _SAUVEGARDE_H_
#define _SAUVEGARDE_H_
#include "types_jeu.h"
#include <MLV/MLV_all.h>

int sauvegarder_partie(Partie *p, int slot);
int charger_partie(Partie *p, int slot);

/* Ajout : interface de choix des 4 slots, reprise de main */
typedef struct {
    int pos_x[NB_MAX];
    int pos_y[NB_MAX];
    char *textes[NB_MAX];
} Sauvegarde;

typedef struct {
    int pos_x[NB_MAX_S];
    int pos_y[NB_MAX_S];
    char *textes[NB_MAX_S];
} MessageBox;

typedef enum{
    Slot_1 = 1,
    Slot_2 = 2,
    Slot_3 = 3,
    Slot_4 = 4
} Slot;

typedef enum{
    Oui = 1,
    Non = 2
} boutons_s;

Sauvegarde init_interface_charger_p_sauver(void);
void afficher_charger_p_sauver(MLV_Font *font_titre, MLV_Font *font_boutons);
void afficher_sauver(MLV_Font *font_titre, MLV_Font *font_boutons);
int interagir_charger_p_sauver(MLV_Font *font_boutons);
int choisir_slot_chargement(MLV_Font *font_titre, MLV_Font *font_boutons);
int choisir_slot_sauvegarde(MLV_Font *font_titre, MLV_Font *font_boutons);
int charger_best_scores(int t[]);
int sauvegarder_best_scores(int t[]);
int est_plein(int slot);
void afficher_message_box(MLV_Font *font_boutons);
int interagir_message_box(MLV_Font *font_boutons);
int boucle_message_box(MLV_Font *font_boutons);

#endif