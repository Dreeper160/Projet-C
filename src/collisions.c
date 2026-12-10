#include "collisions.h"
#include "ennemi.h"
#include "sauvegarde.h"
#include "victoire_defaite.h"
#include "bombe/explosion.h"
#include "bombe/bonus.h"
#include "hud.h"
#include "best_score.h"
#include "temps.h"

/* Verifie si le joueur ramasse le bonus Trifolium */
void verifier_collision_bonus(Partie *p, Ressources *res){
    if (ramasser_trifolium(&p->bonus_jeu, &p->joueur) == 1){
        if (res->musique_bonus != NULL) MLV_play_music(res->musique_bonus, 1.0, -1);
        p->bombe_joueur.rayon = RAYON_BONUS;
    }
}

/* Verifie les collisions entre explosions, joueur et ennemis */
void verifier_collisions_entites(Partie *p)
{
    int i;
    /* Joueur touché par une explosion
       (hors invincibilité du bonus) */
    if (p->bonus_jeu.effet.actif == 0 && entite_touche_explosion(&p->explosion_joueur, &p->joueur)) p->joueur.est_en_vie = 0;

    /* On vérifie les ennemis uniquement si l'affichage est activé */
    if (p->afficher_e){
        /* Ennemis touchés par une explosion
           ou au contact du joueur */
        for (i = 0; i < p->nb_ennemis; i++){
            if (p->ennemis[i].est_en_vie){
                if (entite_touche_explosion(&p->explosion_joueur, &p->ennemis[i])){
                    p->ennemis[i].est_en_vie = 0;
                    p->nb_ennemis_vivants--;
                    p->score += SCORE_MORT_ENNEMI;
                }
                else if (p->bonus_jeu.effet.actif == 0) joueur_touche_ennemi(p->ennemis[i], &p->joueur);  
            }
        }
    }
}

/* Met à jour le timer et détecte la victoire ou la défaite */
void verifier_conditions_fin(Partie *p){
    if (!p->victoire_affichee && !p->defaite_affichee){
        p->timer = calculer_temps_restant(p->debut_niveau, p->temps_max);
        if (verif_victoire(p->map, p->nb_ennemis_vivants) == 0){
            p->victoire_affichee = 1;
            p->score += p->timer * 10; 
        }
        else if (verif_defaite(p->timer, p->joueur) == 1){
            p->defaite_affichee = 1;
            enregistrer_score(p->best_score, p->score);   /* la partie est finie */
        }
    }
}

void resoudre_collisions(Partie *p, Ressources *res){
    verifier_collision_bonus(p, res);
    verifier_collisions_entites(p);
    verifier_conditions_fin(p);
}