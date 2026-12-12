#ifndef _SAUVEGARDE_H_
#define _SAUVEGARDE_H_
#include "types_jeu.h"
#include <MLV/MLV_all.h>
#include "ressources.h"

int sauvegarder_partie(Partie *p, int slot);
int charger_partie(Partie *p, int slot);

/* Ajout : interface de choix des 4 slots, reprise de main */
typedef struct {
    int pos_x[NB_MAX_S_C];
    int pos_y[NB_MAX_S_C];
    char *textes[NB_MAX_S_C];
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
    Slot_4 = 4,
    Retour = 5
} Slot;

typedef enum{
    Oui = 1,
    Non = 2
} boutons_s;

void init_sauvegarde_et_charger(Sauvegarde *m);
void init_message_box(MessageBox *m);
void verification_font_exist_sauv_et_charg_mess_box(int x, int y, char *textes, MLV_Font *font_boutons);
void taille_boite_sauv_et_charg_mess_b(char *texte, MLV_Font *font_boutons, int *w, int *h);
void afficher_sauvegarder(Sauvegarde *m, Ressources *res);
void afficher_charger_p(Sauvegarde *m, Ressources *res);
int detecter_clic_sauv_et_charg(Sauvegarde *m, MLV_Font *font_boutons);
int choisir_slot_chargement(Ressources *res);
int choisir_slot_sauvegarde(Ressources *res);
int charger_best_scores(int t[]);
int sauvegarder_best_scores(int t[]);
int est_plein(int slot);
void afficher_message_box(MessageBox *m, Ressources *res);
int detect_clic_message_box(MessageBox *m, MLV_Font *font_boutons);
int boucle_message_box(Ressources *res);

#endif