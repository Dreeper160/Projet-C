#ifndef RESSOURCES_H
#define RESSOURCES_H
#include "types_jeu.h"

/* Charge les sprites, decors et polices. Renvoie 0 si succes, -1 sinon. */
int charger_ressources(Ressources *res);
/* Initialise le systeme audio et charge la musique du bonus. */
void initialiser_audio(Ressources *res);
/* Libere toute la memoire graphique et audio allouee. */
void liberer_ressources(Ressources *res);

#endif