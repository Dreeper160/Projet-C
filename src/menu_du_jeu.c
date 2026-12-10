#include <stdio.h>
#include <MLV/MLV_all.h>
#include "constante.h"
#include "menu_du_jeu.h"
#include "gestion_lvl.h"
#include "ressources.h"
#include "sauvegarde.h"
#include "best_score.h"

void afficher_menu(menu *m, MLV_Font *font_titre, MLV_Font *font_boutons){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    MLV_Image *fond;

    MLV_clear_window(MLV_COLOR_BLACK);
    /* Ajout : fond du menu repris de main */
    fond = MLV_load_image("Ressources/30CF3D99-A218-4D1E-A230-D27B0C4E1571.jpg");
    if (fond != NULL){
        MLV_resize_image(fond, w, h);
        MLV_draw_image(fond, 0, 0);
        MLV_free_image(fond);
    }

    MLV_draw_text_with_font(217, 40, "BomberMan", font_titre, MLV_COLOR_WHITE);
    for (i = 0; i < NB_MAX; i++){
        MLV_draw_adapted_text_box_with_font(
            m->pos_x[i], m->pos_y[i],
            m->textes[i],
            font_boutons,
            INTERLIGNE,
            MLV_COLOR_WHITE, MLV_COLOR_WHITE, MLV_COLOR_BLACK,
            MLV_TEXT_CENTER);
    }
    MLV_actualise_window();
}

/* Attend un clic souris et renvoie l'etat du bouton clique (-1 si hors bouton). */
int detecter_clic_menu(menu *m, MLV_Font *font_boutons){
    int largeur[NB_MAX], hauteur[NB_MAX];
    int mx, my, i;
    int e;
    Etat etats[NB_MAX] = {jouer, charger, meilleurs_score, quitter};

    for (i = 0; i < NB_MAX; i++)
    {
        MLV_get_size_of_adapted_text_box_with_font(
            m->textes[i], font_boutons, INTERLIGNE, &largeur[i], &hauteur[i]);
    }

    MLV_wait_mouse(&mx, &my);
    e = -1;
    for (i = 0; i < NB_MAX; i++)
    {
        if (mx >= m->pos_x[i] && mx <= m->pos_x[i] + largeur[i] &&
            my >= m->pos_y[i] && my <= m->pos_y[i] + hauteur[i])
        {
            e = etats[i];
        }
    }

    return e;
}

void interagir_menu(Partie *p, Ressources *res){
    menu m = {
        {280, 220, 220, 0},
        {160, 280, 400, 600},
        {"Jouer", "Charger une partie", "Meilleurs Scores", "Quitter"}
    };
    int en_menu = 1;
    int etat_jeu;
    int slot;
    int mx, my;

    while (en_menu){
        afficher_menu(&m, res->police_titre, res->police_bouton);
        etat_jeu = detecter_clic_menu(&m, res->police_bouton);

        if (etat_jeu == jouer){
            demarrer_niveau_1(p);
            en_menu = 0;
        }
        else if (etat_jeu == charger){
            /* Ajout : choix du slot de chargement repris de main */
            slot = choisir_slot_chargement(res->police_titre, res->police_bouton);
            if (charger_partie(p, slot) == 0){
                p->score = 0;
                en_menu = 0;
            }
        }
        else if (etat_jeu == meilleurs_score){
            /* Ajout : ecran des meilleurs scores repris de main */
            interface_best_score(res->police_titre, res->police_bouton, p->best_score);
            MLV_wait_mouse(&mx, &my);
        }
        else if (etat_jeu == quitter){
            p->fin_jeu = 1;
            en_menu = 0;
        }
    }

    if (!p->fin_jeu)
        initialiser_audio(res);
}
