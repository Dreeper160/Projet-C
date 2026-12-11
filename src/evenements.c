#include <time.h>
#include "evenements.h"
#include "pause.h"
#include "gestion_lvl.h"
#include "bombe/bombe.h"
#include "sauvegarde.h"
#include "menu_du_jeu.h"
#include "best_score.h"
#include "victoire_defaite.h"

void gerer_pause(Partie *p, Ressources *res)
{
    int continue_p = 1;
    int etat_p;
    time_t debut_pause = time(NULL);
    int slot;
    MLV_clear_window(MLV_COLOR_BLACK);
    interface_pause(res->police_titre, res->police_bouton);
    MLV_actualise_window();
    while (continue_p)
    {
        etat_p = interagir_pause(res->police_bouton);
        if (etat_p == Continuer)
        {
            /* Compense le temps passe en pause pour ne pas penaliser le timer */
            p->debut_niveau += time(NULL) - debut_pause;
            continue_p = 0;
        }
        else if (etat_p == Sauvegarder)
        {
            slot = choisir_slot_sauvegarde(res->police_titre, res->police_bouton);
            if (!est_plein(slot) ||
                boucle_message_box(res->police_bouton) == Oui){
                sauvegarder_partie(p, slot);
            }
            /* On reaffiche l'ecran de pause et efface par l'ecran des slots */
            MLV_clear_window(MLV_COLOR_BLACK);
            interface_pause(res->police_titre, res->police_bouton);
            MLV_actualise_window();
        }
        else if (etat_p == Menu)
        {
            enregistrer_score(p->best_score, p->score);
            continue_p = 0;
            p->mtop = 1;
        }
    }
    if (p->mtop == 1)
    {
        p->mtop = 0;
        interagir_menu(p, res);
    }
}

void gerer_directions_et_pause(Partie *p, Ressources *res)
{
    p->touche_deplacement = MLV_KEYBOARD_NONE;
    if (MLV_get_keyboard_state(MLV_KEYBOARD_ESCAPE) == MLV_PRESSED)
        gerer_pause(p, res);
    else if (MLV_get_keyboard_state(MLV_KEYBOARD_UP) == MLV_PRESSED ||
             MLV_get_keyboard_state(MLV_KEYBOARD_z) == MLV_PRESSED)
    {
        p->touche_deplacement = MLV_KEYBOARD_UP;
    }
    else if (MLV_get_keyboard_state(MLV_KEYBOARD_DOWN) == MLV_PRESSED ||
             MLV_get_keyboard_state(MLV_KEYBOARD_s) == MLV_PRESSED)
    {
        p->touche_deplacement = MLV_KEYBOARD_DOWN;
    }
    else if (MLV_get_keyboard_state(MLV_KEYBOARD_LEFT) == MLV_PRESSED ||
             MLV_get_keyboard_state(MLV_KEYBOARD_q) == MLV_PRESSED)
    {
        p->touche_deplacement = MLV_KEYBOARD_LEFT;
    }
    else if (MLV_get_keyboard_state(MLV_KEYBOARD_RIGHT) == MLV_PRESSED ||
             MLV_get_keyboard_state(MLV_KEYBOARD_d) == MLV_PRESSED)
    {
        p->touche_deplacement = MLV_KEYBOARD_RIGHT;
    }
}

void gerer_pose_bombe(Partie *p)
{
    if (MLV_get_keyboard_state(MLV_KEYBOARD_e) == MLV_PRESSED)
    {
        if (!p->touche_bombe && p->bombe_joueur.b.est_en_vie == 0)
        {
            placer_bombe(&p->bombe_joueur, p->joueur);
            p->touche_bombe = 1;
        }
    }
    else
        p->touche_bombe = 0;
}

void gerer_raccourcis_test(Partie *p)
{
    if (MLV_get_keyboard_state(MLV_KEYBOARD_k) == MLV_PRESSED)
    {
        /* Repris de main : une seule sauvegarde par appui sur K */
        if (!p->touche_save)
        {
            sauvegarder_partie(p, 1);
            p->touche_save = 1;
        }
    }
    else
        p->touche_save = 0;
    if (MLV_get_keyboard_state(MLV_KEYBOARD_l) == MLV_PRESSED)
    {
        if (!p->touche_load)
            charger_partie(p, 1);
        p->touche_load = 1;
    }
    else
        p->touche_load = 0;
    if (MLV_get_keyboard_state(MLV_KEYBOARD_r) == MLV_PRESSED)
    {
        if (!p->touche_rand)
            demarrer_niveau_aleatoire(p);
        p->touche_rand = 1;
    }
    else
        p->touche_rand = 0;
    if (MLV_get_keyboard_state(MLV_KEYBOARD_n) == MLV_PRESSED)
    {
        if (!p->touche_lvl1)
            demarrer_niveau_1(p);
        p->touche_lvl1 = 1;
    }
    else
        p->touche_lvl1 = 0;
}

void gerer_evenements(Partie *p, Ressources *res)
{
    int choix_d;
    int choix_v;
    /* Ajout : la touche P force le prochain drop de trefle */
    if (MLV_get_keyboard_state(MLV_KEYBOARD_p) == MLV_PRESSED)
    {
        if (!p->touche_bonus_force)
        {
            p->bonus_jeu.forcer_prochain_drop = 1;
            p->touche_bonus_force = 1;
        }
    }
    else
        p->touche_bonus_force = 0;
    gerer_pose_bombe(p);
    gerer_raccourcis_test(p);
    if (p->defaite_affichee)
    {
        choix_d = interagir_d(res->police_bouton);
        if (choix_d == Rejouer)
        {
            demarrer_niveau_1(p);
            /*p->timer = p->temps_max;*/
        }
        else if (choix_d == Menu_principale_d)
        {
            {
                enregistrer_score(p->best_score, p->score);
                interagir_menu(p, res);
            }
        }
    }
    if (p->victoire_affichee)
    {
        choix_v = interagir_v(res->police_bouton);
        if (choix_v == Continuer_v)
        {
            demarrer_niveau_aleatoire(p);
        }
        else if (choix_v == Menu_principale_v)
        {
            enregistrer_score(p->best_score, p->score);
            interagir_menu(p, res);
        }
    }
}
