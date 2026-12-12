#ifndef _PAUSE_H_
#define _PAUSE_H_
#include <MLV/MLV_all.h>
#include "ressources.h"

typedef enum{
    Continuer = 1,
    Sauvegarder = 2,
    menu = 3
 }Boutons_Pause;

typedef struct{
    int pos_x[NB_MAX_P];
    int pos_y[NB_MAX_P];
    char *textes[NB_MAX_P];
}Pause;

void init_pause(Pause *m);
void verification_font_exist_pause(int x, int y,char *texte, MLV_Font *font_boutons);
void taille_boite_pause(char *texte, MLV_Font *font_boutons, int *w, int *h);
void afficher_pause(Pause *m, Ressources *res);
int detecter_clic_pause(Pause *m, MLV_Font *font_boutons);

#endif
