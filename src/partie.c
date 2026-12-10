#include <SDL/SDL_mixer.h>
#include "partie.h"
#include "joueur.h"
#include "ennemi.h"
#include "bombe/bombe.h"
#include "bombe/explosion.h"
#include "bombe/bonus.h"

void initialiser_partie(Partie *p){
    int i;
    for (i = 0; i < 10; i++) p->best_score[i] = 0;
    p->theme_actuel = 0;
    p->niveau = 1;
    p->score = 0;
    p->temps_max = DUREE_PARTIE;
    p->timer = p->temps_max;
    p->debut_niveau = 0;
    p->bombe_joueur.rayon = RAYON_BOMBE_BASE;
    p->bombe_joueur.b.est_en_vie = 0;
    p->bombe_joueur.state = BOMBE_MECHE;
    initialiser_bonus(&p->bonus_jeu);
    p->explosion_joueur.active = 0;
    p->explosion_joueur.nb_cases = 0;
    p->nb_ennemis = 0;
    p->nb_ennemis_vivants = 0;
    p->afficher_e = 0;
    p->victoire_affichee = 0;
    p->defaite_affichee = 0;
    p->fin_jeu = 0;
    p->touche_deplacement = MLV_KEYBOARD_NONE;
    p->touche_bombe = 0;
    p->touche_save = 0;
    p->touche_load = 0;
    p->touche_rand = 0;
    p->touche_lvl1 = 0;
    p->touche_victoire = 0;
    p->touche_bonus_force = 0; /* Ajout : verrou anti-rebond de la touche P */
    p->duree_image_ms = 1000.0 / 60.0;
}

/* Met a jour la bombe, son explosion et la duree du bonus actif */
void mettre_a_jour_bombes_et_bonus(Partie *p, Ressources *res){
    int bonus_actif_precedent;
    if (p->bombe_joueur.b.est_en_vie == 1 && bombe_expiree(&p->bombe_joueur) == 1){
        p->score += executer_explosion(&p->explosion_joueur, &p->bombe_joueur,p->map, &p->bonus_jeu) * SCORE_MUR_DETRUIT;
    }
    bonus_actif_precedent = p->bonus_jeu.effet.actif;
    actualiser_bonus(&p->bonus_jeu);
    /* Arret du boost et fondu musical a la fin du bonus */
    if (bonus_actif_precedent == 1 && p->bonus_jeu.effet.actif == 0){
        p->bombe_joueur.rayon = RAYON_BOMBE_BASE;
        if (res->musique_bonus != NULL) Mix_FadeOutMusic(4000);
    }
    actualiser_explosion(&p->explosion_joueur);
}

/* Deplace tous les ennemis encore vivants sur le plateau */
void deplacer_tous_les_ennemis(Partie *p){
    int j;
    if (p->afficher_e){
        for (j = 0; j < p->nb_ennemis; j++){
            if (p->ennemis[j].est_en_vie) deplacer_ennemi(&p->ennemis[j], p->map);
        }
    }
}

void mettre_a_jour_partie(Partie *p, Ressources *res){
    deplacer_joueur(&p->joueur, p->touche_deplacement, p->map);
    mettre_a_jour_bombes_et_bonus(p, res);
    deplacer_tous_les_ennemis(p);
}