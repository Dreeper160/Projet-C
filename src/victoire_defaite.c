#include "victoire_defaite.h"
#include "constante.h"
#include "entite.h"

int verif_victoire(int map[LIGNES][COLONNES], int nb_ennemis){
    int i, j;
    int res = 0;
    for (i = 0; i < LIGNES; i++){
        for (j = 0; j < COLONNES; j++) if (map[i][j] == 1) res = 1;
    }
    if (nb_ennemis > 0) res = 1;
    return res;
}

int verif_defaite(int t, entite j){
    int res = 0;
    if (t <= 0 || j.est_en_vie == 0) res = 1;
    return res;
}

/* Repris de main : positions et textes des boutons de defaite */
defaite init_def(void){
    defaite t;
    int i;
    int pos_x_v[NB_MAX_V_D] = {270, 230};
    int pos_y_v[NB_MAX_V_D] = {230, 360};
    char *textes[NB_MAX_V_D] = {"Rejouer", "Menu principale"};

    for (i = 0; i < NB_MAX_V_D; i++){
        t.pos_x_v[i] = pos_x_v[i];
        t.pos_y_v[i] = pos_y_v[i];
        t.textes[i] = textes[i];
    }
    return t;
}

/* Repris de main : positions et textes des boutons de victoire */
victoire init_vic(void){
    victoire t;
    int i;
    int pos_x_v[NB_MAX_V_D] = {260, 230};
    int pos_y_v[NB_MAX_V_D] = {230, 360};
    char *textes[NB_MAX_V_D] = {"Continuer", "Menu principale"};

    for (i = 0; i < NB_MAX_V_D; i++){
        t.pos_x_v[i] = pos_x_v[i];
        t.pos_y_v[i] = pos_y_v[i];
        t.textes[i] = textes[i];
    }
    return t;
}

/* Repris de main : fond vert transparent, titre et boutons de victoire */
void interface_victoire(MLV_Font *font_titre, MLV_Font *font_boutons){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    victoire l;
    l = init_vic();

    MLV_draw_filled_rectangle(0, 0, w, h, MLV_rgba(0, 255, 0, 100));
    MLV_draw_text_with_font(230, 80, "Victoire", font_titre, MLV_COLOR_WHITE);

    for (i = 0; i < NB_MAX_V_D; i++){
        MLV_draw_adapted_text_box_with_font(
            l.pos_x_v[i], l.pos_y_v[i],
            l.textes[i],
            font_boutons,
            INTERLIGNE,
            MLV_COLOR_DIM_GREY, MLV_COLOR_WHITE, MLV_COLOR_GREY,
            MLV_TEXT_CENTER);
    }
    MLV_actualise_window();
}

/* Repris de main : fond rouge transparent, titre et boutons de defaite */
void interface_defaite(MLV_Font *font_titre, MLV_Font *font_boutons){
    defaite l;
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    l = init_def();

    MLV_draw_filled_rectangle(0, 0, w, h, MLV_rgba(255, 0, 0, 100));
    MLV_draw_text_with_font(250, 80, "Defaite", font_titre, MLV_COLOR_WHITE);

    for (i = 0; i < NB_MAX_V_D; i++){
        MLV_draw_adapted_text_box_with_font(
            l.pos_x_v[i], l.pos_y_v[i],
            l.textes[i],
            font_boutons,
            INTERLIGNE,
            MLV_COLOR_DIM_GREY, MLV_COLOR_WHITE, MLV_COLOR_GREY,
            MLV_TEXT_CENTER);
    }
    MLV_actualise_window();
}

/* Repris de main : attend un clic et renvoie le bouton choisi (-1 sinon) */
int interagir_v(MLV_Font *font_boutons){
    int largeur[NB_MAX_V_D], hauteur[NB_MAX_V_D];
    int mx, my, i;
    int e;
    Etats_victoire etats[NB_MAX_V_D] = {Continuer_v, Menu_principale_v};
    victoire l;
    l = init_vic();

    for (i = 0; i < NB_MAX_V_D; i++){
        MLV_get_size_of_adapted_text_box_with_font(
            l.textes[i], font_boutons, INTERLIGNE, &largeur[i], &hauteur[i]);
    }

    MLV_wait_mouse(&mx, &my);
    e = -1;
    for (i = 0; i < NB_MAX_V_D; i++){
        if (mx >= l.pos_x_v[i] && mx <= l.pos_x_v[i] + largeur[i] &&
            my >= l.pos_y_v[i] && my <= l.pos_y_v[i] + hauteur[i]){
            e = etats[i];
        }
    }
    return e;
}

/* Repris de main : attend un clic et renvoie le bouton choisi (-1 sinon) */
int interagir_d(MLV_Font *font_boutons){
    int largeur[NB_MAX_V_D], hauteur[NB_MAX_V_D];
    int mx, my, i;
    int e;
    Etats_defaite etats[NB_MAX_V_D] = {Rejouer, Menu_principale_d};
    defaite l;
    l = init_def();

    for (i = 0; i < NB_MAX_V_D; i++){
        MLV_get_size_of_adapted_text_box_with_font(
            l.textes[i], font_boutons, INTERLIGNE, &largeur[i], &hauteur[i]);
    }

    MLV_wait_mouse(&mx, &my);
    e = -1;
    for (i = 0; i < NB_MAX_V_D; i++){
        if (mx >= l.pos_x_v[i] && mx <= l.pos_x_v[i] + largeur[i] &&
            my >= l.pos_y_v[i] && my <= l.pos_y_v[i] + hauteur[i]){
            e = etats[i];
        }
    }
    return e;
}
