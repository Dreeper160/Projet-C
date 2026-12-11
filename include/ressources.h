#ifndef _RESSOURCES_H_
#define _RESSOURCES_H_
#include "level.h"

/* Regroupe les ressources chargees une seule fois (images et polices) */
typedef struct {
    Images_niveau themes[3];
    MLV_Image *sprites_ennemis[3];
    MLV_Image *sprite_joueur;
    MLV_Image *fond;
    MLV_Font *police_bouton;
    MLV_Font *police_titre;
} Ressources;

/* Charge les sprites, decors et polices. Renvoie 0 si succes, -1 sinon. */
void charger_ressources(Ressources *res);
/* Libere toute la memoire graphique allouee. */
void liberer_ressources(Ressources *res);

#endif