#include "affichage.h"
#include "level.h"
#include "joueur.h"
#include "ennemi.h"
#include "hud.h"
#include "bombe/bombe.h"
#include "bombe/explosion.h"
#include "bombe/bonus.h"
#include "victoire_defaite.h"
#include "types_jeu.h"

/* Affiche tous les ennemis encore en vie */
void afficher_ennemis(Partie *p, Ressources *res){
    int i;
    for (i = 0; i < p->nb_ennemis; i++){
        if (p->ennemis[i].est_en_vie) afficher_ennemi(p->ennemis[i], res->sprites_ennemis[p->theme_actuel]);
    }
}

void afficher_jeu(Partie *p, Ressources *res){
    MLV_clear_window(MLV_COLOR_BLACK);
    afficher_niveau(p->map, res->themes[p->theme_actuel]);
    afficher_trifolium(&p->bonus_jeu);
    afficher_explosion(&p->explosion_joueur);
    if (p->bombe_joueur.b.est_en_vie == 1) afficher_bombe(p->bombe_joueur, p->bonus_jeu.effet.actif);
    afficher_joueur(p->joueur, res->sprite_joueur);
    afficher_ennemis(p, res);
    afficher_hud(p->niveau, p->score, p->timer, res->police_bouton);

    if (p->victoire_affichee){
        interface_victoire(res->police_titre, res->police_bouton);
        return;
    }
    if (p->defaite_affichee){
        interface_defaite(res->police_titre, res->police_bouton);
        return;
    }
    MLV_actualise_window();
}
