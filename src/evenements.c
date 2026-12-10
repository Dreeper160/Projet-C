#include <time.h>
#include "evenements.h"
#include "pause.h"
#include "gestion_lvl.h"
#include "bombe/bombe.h"
#include "sauvegarde.h"
#include "victoire_defaite.h"

void gerer_pause(Partie *p, Ressources *res){
    int continue_p = 1;
    int etat_p;
    time_t debut_pause = time(NULL);
    MLV_clear_window(MLV_COLOR_BLACK);
    interface_pause(res->police_titre, res->police_bouton);
    MLV_actualise_window();
    while (continue_p){
        etat_p = interagir_pause(res->police_bouton);
        if (etat_p == Continuer){
            /* Compense le temps passe en pause pour ne pas penaliser le timer */
            p->debut_niveau += time(NULL) - debut_pause;
            continue_p = 0;
        }
        else if (etat_p == Sauvegarder) sauvegarder_partie(p, 1);
        else if (etat_p == Menu){
            continue_p = 0;
            p->retour_menu = 1;
        }
    }
}

void gerer_directions_et_pause(Partie *p, Ressources *res){
    p->touche_deplacement = MLV_KEYBOARD_NONE;
    if (MLV_get_keyboard_state(MLV_KEYBOARD_ESCAPE) == MLV_PRESSED) gerer_pause(p, res);
    else if (MLV_get_keyboard_state(MLV_KEYBOARD_UP) == MLV_PRESSED ||
             MLV_get_keyboard_state(MLV_KEYBOARD_z) == MLV_PRESSED){
        p->touche_deplacement = MLV_KEYBOARD_UP;
             }
    else if (MLV_get_keyboard_state(MLV_KEYBOARD_DOWN) == MLV_PRESSED ||
             MLV_get_keyboard_state(MLV_KEYBOARD_s) == MLV_PRESSED){
        p->touche_deplacement = MLV_KEYBOARD_DOWN;
             }
    else if (MLV_get_keyboard_state(MLV_KEYBOARD_LEFT) == MLV_PRESSED ||
             MLV_get_keyboard_state(MLV_KEYBOARD_q) == MLV_PRESSED){
        p->touche_deplacement = MLV_KEYBOARD_LEFT;
             }
    else if (MLV_get_keyboard_state(MLV_KEYBOARD_RIGHT) == MLV_PRESSED ||
             MLV_get_keyboard_state(MLV_KEYBOARD_d) == MLV_PRESSED){
        p->touche_deplacement = MLV_KEYBOARD_RIGHT;
             }
}

void gerer_pose_bombe(Partie *p){
    if (MLV_get_keyboard_state(MLV_KEYBOARD_e) == MLV_PRESSED){
        if (!p->touche_bombe && p->bombe_joueur.b.est_en_vie == 0){
            placer_bombe(&p->bombe_joueur, p->joueur);
            p->touche_bombe = 1;
        }
    }
    else p->touche_bombe = 0;
}

void gerer_fin_de_partie(Partie *p, Ressources *res){
    int etat;
    int score;

    if (p->victoire_affichee){
        etat = interagir_v(res->police_bouton);
        if (etat == Continuer_v){
            score = p->score;
            demarrer_niveau_aleatoire(p);
            p->score = score;
        }
        else if (etat == Menu_principale_v) p->retour_menu = 1;
    }
    else if (p->defaite_affichee){
        etat = interagir_d(res->police_bouton);
        if (etat == Rejouer) demarrer_niveau_1(p);
        else if (etat == Menu_principale_d) p->retour_menu = 1;
    }
}

void gerer_raccourcis_test(Partie *p){
    if (MLV_get_keyboard_state(MLV_KEYBOARD_k) == MLV_PRESSED){
        if (!p->touche_save){
            sauvegarder_partie(p, 1);
            p->touche_save = 1;
        }
    }
    else p->touche_save = 0;
    if (MLV_get_keyboard_state(MLV_KEYBOARD_l) == MLV_PRESSED){
        if (!p->touche_load){
            charger_partie(p, 1);
            p->touche_load = 1;
        }
    }
    else p->touche_load = 0;
    if (MLV_get_keyboard_state(MLV_KEYBOARD_r) == MLV_PRESSED){
        if (!p->touche_rand) demarrer_niveau_aleatoire(p);
        p->touche_rand = 1;
    }
    else p->touche_rand = 0;
    if (MLV_get_keyboard_state(MLV_KEYBOARD_n) == MLV_PRESSED){
        if (!p->touche_lvl1) demarrer_niveau_1(p);
        p->touche_lvl1 = 1;
    }
    else p->touche_lvl1 = 0;
}

void gerer_evenements(Partie *p, Ressources *res){
    (void)res;
    if (MLV_get_keyboard_state(MLV_KEYBOARD_p) == MLV_PRESSED){
        if (!p->touche_bonus_force){
            p->bonus_jeu.forcer_prochain_drop = 1;
            p->touche_bonus_force = 1;
        }
    }
    else p->touche_bonus_force = 0;
    gerer_pose_bombe(p);
    gerer_raccourcis_test(p);
}
