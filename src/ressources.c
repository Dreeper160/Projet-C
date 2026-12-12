#include "ressources.h"
#include "joueur.h"
#include "ennemi.h"
#include "level.h"
#include "bombe/bombe.h"
#include "bombe/explosion.h"
#include "bombe/bonus.h"
#include "menu_du_jeu.h"

void charger_ressources(Ressources *res)
{
    int i;
    res->sprite_joueur = NULL;
    res->police_bouton = NULL;
    res->police_titre = NULL;
    res->fond = NULL;
    for (i = 0; i < 3; i++)
    {
        res->sprites_ennemis[i] = NULL;
        charger_images_niveau(&res->themes[i], i);
        charger_images_ennemi(&res->sprites_ennemis[i], i);
    }
    charger_images_joueur(&res->sprite_joueur);
    charger_images_bombe();
    charger_images_explosion();
    charger_images_trifolium();
    charger_fond_et_police(res);
}

void liberer_ressources(Ressources *res)
{
    int i;
    for (i = 0; i < 3; i++)
    {
        liberer_images_niveau(&res->themes[i]);
        liberer_images_ennemi(res->sprites_ennemis[i]);
    }
    liberer_images_joueur(res->sprite_joueur);
    liberer_images_bombe();
    liberer_images_explosion();
    liberer_images_trifolium();
    liberer_fond_et_police(res);
}