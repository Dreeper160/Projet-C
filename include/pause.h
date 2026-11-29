#ifndef _PAUSE_H_
#define _PAUSE_H_
#include <MLV/MLV_all.h>
#include "constante.h"

typedef enum{
    Continuer = 1,
    Sauvegarder = 2,
    Menu = 3
} Pause;

void interface_pause(MLV_Font *font_titre,MLV_Font *font_boutons);

int interagir_pause(MLV_Font *font_boutons);

#endif


