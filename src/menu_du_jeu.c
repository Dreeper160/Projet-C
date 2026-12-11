#include "menu_du_jeu.h"
#include "gestion_lvl.h"
#include "sauvegarde.h"
#include "best_score.h"
#include <stdio.h>

void afficher_menu(menu *m, Ressources *res){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    MLV_clear_window(MLV_COLOR_BLACK);
    
    if (res->fond != NULL){
        MLV_resize_image(res->fond, w, h);
        MLV_draw_image(res->fond, 0, 0);
    }

    MLV_draw_text_with_font(217, 40, "BomberMan", res->police_titre, MLV_COLOR_WHITE);
    for (i = 0; i < NB_MAX; i++){
        MLV_draw_adapted_text_box_with_font(
            m->pos_x[i], m->pos_y[i],
            m->textes[i],
            res->police_bouton,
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
        afficher_menu(&m, res);
        etat_jeu = detecter_clic_menu(&m, res->police_bouton);

        if (etat_jeu == jouer){
            demarrer_niveau_1(p);
            en_menu = 0;
        }
        else if (etat_jeu == charger){
            /* Ajout : choix du slot de chargement repris de main */
            slot = choisir_slot_chargement(res->police_titre, res->police_bouton);
            if (charger_partie(p, slot) == 0){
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

}

void charger_fond_et_police(Ressources *res){
    FILE *f = fopen(FONT,"r");
    char police_secours[] = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";
    res->fond = MLV_load_image("Ressources/30CF3D99-A218-4D1E-A230-D27B0C4E1571.jpg");
    if (f != NULL){
        fclose(f);
        res->police_bouton = MLV_load_font(FONT, 20);
        res->police_titre = MLV_load_font(FONT, 50);
    }
    else{
        res->police_bouton = MLV_load_font(police_secours, 20);
        res->police_titre = MLV_load_font(police_secours, 50);
    }
}

void liberer_fond_et_police(Ressources *res){
    if (res->police_bouton != NULL) MLV_free_font(res->police_bouton);
    if (res->police_titre != NULL) MLV_free_font(res->police_titre);
    if (res->fond != NULL) MLV_free_image(res->fond);
}