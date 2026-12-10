#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "gestion_lvl.h"
#include "level.h"
#include "joueur.h"
#include "ennemi.h"
#include "sauvegarde.h"
#include "bombe/bonus.h"

/* Reinitialise les objets temporaires lors d'un changement de niveau */
void reinitialiser_etat_niveau(Partie *p){
    p->bombe_joueur.rayon = RAYON_BOMBE_BASE;
    p->bombe_joueur.b.est_en_vie = 0;
    p->bombe_joueur.state = BOMBE_MECHE;
    p->explosion_joueur.active = 0;
    p->explosion_joueur.nb_cases = 0;
    initialiser_bonus(&p->bonus_jeu);
    p->victoire_affichee = 0;
    p->defaite_affichee = 0;
}

void demarrer_niveau_1(Partie *p){
    rempl_lvl_1(p->map);
    reinitialiser_etat_niveau(p);
    p->timer = p->temps_max;
    p->theme_actuel = 0; /* Theme Ruins pour le premier niveau */
    p->niveau = 1;
    p->score = 0;
    p->nb_ennemis = 0;
    p->nb_ennemis_vivants = 0;
    p->afficher_e = 0;
    p->debut_niveau = time(NULL);
    initialiser_joueur(&p->joueur, 1, 1);
}

void demarrer_niveau_aleatoire(Partie *p){
    int pos_x[LIGNES * COLONNES];
    int pos_y[LIGNES * COLONNES];
    int nb_cases_libres;
    int i, j, nb_souhaite;
    rempl_lvl_rand(p->map);
    reinitialiser_etat_niveau(p);
    p->timer = p->temps_max;
    /* Placement aleatoire des ennemis sur les cases libres detectees */
    nb_cases_libres = detect_zeros(pos_x, pos_y, p->map);
    nb_souhaite = (rand() % 3) + 1;
    for (j = 0; j < nb_souhaite && nb_cases_libres > 0; j++){
        i = rand() % nb_cases_libres;
        init_ennemi(&p->ennemis[j], pos_x[i], pos_y[i]);
        nb_cases_libres--;
        pos_x[i] = pos_x[nb_cases_libres];
        pos_y[i] = pos_y[nb_cases_libres];
    }
    p->nb_ennemis = j;
    p->nb_ennemis_vivants = j;
    if(j > 0) p->afficher_e = 1;
    else p->afficher_e = 0;
    p->theme_actuel = rand() % 3;
    p->niveau++;
    p->score = 0;
    p->debut_niveau = time(NULL);
    initialiser_joueur(&p->joueur, 1, 1);
}