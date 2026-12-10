#include <stdio.h>
#include "ressources.h"
#include "joueur.h"
#include "ennemi.h"
#include "level.h"
#include "bombe/bombe.h"
#include "bombe/explosion.h"
#include "bombe/bonus.h"

int charger_ressources(Ressources *res)
{
    int i;
    /* Mise a NULL preventive pour une liberation sure en cas d'erreur */
    res->sprite_joueur = NULL;
    res->police_bouton = NULL;
    res->police_titre = NULL;
    res->musique_bonus = NULL;
    res->audio_initialise = 0;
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
    res->police_bouton = MLV_load_font(FONT, 20);
    res->police_titre = MLV_load_font(FONT, 50);
    if (res->police_bouton == NULL || res->police_titre == NULL)
    {
        fprintf(stderr, "Erreur : impossible de charger la police (%s).\n", FONT);
        liberer_ressources(res);
        return -1;
    }
    return 0;
}

void initialiser_audio(Ressources *res)
{
    if (res->audio_initialise)
        return;
    MLV_init_audio();
    res->audio_initialise = 1;
    res->musique_bonus = MLV_load_music(
        "Ressources/sounds/Yu-Peng_Chen_HOYO-MiX_-_Let_s_Go_Crimson_Knight.ogg");
    if (res->musique_bonus == NULL)
        fprintf(stderr, "Impossible de charger la musique du bonus; partie sans musique.\n");
}

void liberer_ressources(Ressources *res)
{
    int i;
    if (res->police_bouton != NULL)
        MLV_free_font(res->police_bouton);
    if (res->police_titre != NULL)
        MLV_free_font(res->police_titre);
    liberer_images_joueur(res->sprite_joueur);
    liberer_images_bombe();
    liberer_images_explosion();
    liberer_images_trifolium();
    for (i = 0; i < 3; i++)
    {
        liberer_images_niveau(&res->themes[i]);
        liberer_images_ennemi(res->sprites_ennemis[i]);
    }
    if (res->audio_initialise)
    {
        if (res->musique_bonus != NULL)
        {
            MLV_stop_music();
            MLV_free_music(res->musique_bonus);
        }
        MLV_free_audio();
    }
}