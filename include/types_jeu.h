#ifndef _TYPES_JEU_H_
#define _TYPES_JEU_H_
#include <time.h>
#include <MLV/MLV_all.h>
#include "constante.h"
#include "entite.h"
#include "bombe/bombe.h"
#include "bombe/explosion.h"
#include "bombe/bonus.h"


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
    int touche_bombe;   
    int touche_rand;       
    float duree_image_ms;
    float temps_ecoule_ms;
    int attente_ms;
    int mtop;
} Partie;

#endif