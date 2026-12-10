#ifndef _PAUSE_H_
#define _PAUSE_H_
#include <MLV/MLV_all.h>
#include "constante.h"

typedef struct{
    int pos_x[NB_MAX];
    int pos_y[NB_MAX];
    char *textes[NB_MAX];
}pause;

typedef enum{
    Continuer = 1,
    Sauvegarder = 2,
    Menu = 3
} Pause;

pause initialiser_pause();

void interface_pause(MLV_Font *font_titre,MLV_Font *font_boutons);

int interagir_pause(MLV_Font *font_boutons);

#endif
