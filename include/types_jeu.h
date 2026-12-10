#ifndef TYPES_JEU_H
#define TYPES_JEU_H

#include <time.h>
#include <MLV/MLV_all.h>
#include "constante.h"
#include "entite.h"
#include "level.h"
#include "bombe/bombe.h"
#include "bombe/explosion.h"
#include "bombe/bonus.h"

/* Regroupe les ressources chargees une seule fois (images, polices, audio) */
typedef struct {
    Images_niveau themes[3];
    MLV_Image *sprites_ennemis[3];
    MLV_Image *sprite_joueur;
    MLV_Font *police_bouton;
    MLV_Font *police_titre;
    MLV_Music *musique_bonus;
    int audio_initialise;
} Ressources;

/* Regroupe l'ensemble de l'etat evolutif d'une partie */
typedef struct {
    int map[LIGNES][COLONNES];
    int theme_actuel;           /* 0 = ruins, 1 = waterfall, 2 = snowdin */
    int niveau;
    int score;
    int best_score[10];
    int temps_max;
    int timer;
    time_t debut_niveau;
    entite joueur;
    bombe bombe_joueur;
    explosion explosion_joueur;
    bonus bonus_jeu;
    entite ennemis[NB_MAX];
    int nb_ennemis;
    int nb_ennemis_vivants;
    int afficher_e;
    int victoire_affichee;
    int defaite_affichee;
    int fin_jeu;
    MLV_Keyboard_button touche_deplacement;
    int touche_bombe;           /* Verrous anti-rebond pour les touches */
    int touche_save;
    int touche_load;
    int touche_rand;
    int touche_lvl1;
    int touche_victoire;
    int touche_bonus_force;     /* Ajout : verrou anti-rebond de la touche P */
    float duree_image_ms;
    float temps_ecoule_ms;
    int attente_ms;
    int mtop;
} Partie;

#endif