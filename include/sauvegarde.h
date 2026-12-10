#ifndef _SAUVEGARDE_H_
#define _SAUVEGARDE_H_
#include "types_jeu.h"

int sauvegarder_partie(Partie *p, int slot);
int charger_partie(Partie *p, int slot);

#endif