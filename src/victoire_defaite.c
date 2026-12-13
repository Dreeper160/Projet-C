#include "victoire_defaite.h"

int verif_victoire(int map[LIGNES][COLONNES], int nb_ennemis){
    int i, j;
    int res = 0;
    /* Cette fonction retourne 1 tant que la victoire n'est pas obtenue. */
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

/* positions et textes des boutons de defaite */
void init_def(defaite *m){
    int i;
    int pos_x_v[NB_MAX_V_D] = {270, 230};
    int pos_y_v[NB_MAX_V_D] = {230, 360};
    char *textes[NB_MAX_V_D] = {"Rejouer", "Menu principale"};

    for (i = 0; i < NB_MAX_V_D; i++){
        m->pos_x_v[i] = pos_x_v[i];
        m->pos_y_v[i] = pos_y_v[i];
        m->textes[i] = textes[i];
    }
}

/* Positions et textes des boutons de victoire */
void init_vic(victoire *m){
    int i;
    int pos_x_v[NB_MAX_V_D] = {260, 230};
    int pos_y_v[NB_MAX_V_D] = {230, 360};
    char *textes[NB_MAX_V_D] = {"Continuer", "Menu principale"};

    for (i = 0; i < NB_MAX_V_D; i++){
        m->pos_x_v[i] = pos_x_v[i];
        m->pos_y_v[i] = pos_y_v[i];
        m->textes[i] = textes[i];
    }
}

void verification_font_exist_vic_def(int x, int y, char *textes, MLV_Font *font_boutons){
    if (font_boutons != NULL)
        MLV_draw_adapted_text_box_with_font(
            x, y, textes, font_boutons, INTERLIGNE,
            MLV_COLOR_DIM_GREY, MLV_COLOR_WHITE, MLV_COLOR_GREY,
            MLV_TEXT_CENTER);
    else
        MLV_draw_adapted_text_box(
            x, y, textes, INTERLIGNE,
            MLV_COLOR_DIM_GREY, MLV_COLOR_WHITE, MLV_COLOR_GREY,
            MLV_TEXT_CENTER);
}

void taille_boite_vic_def(char *texte, MLV_Font *font_boutons, int *w, int *h){
    if (font_boutons != NULL)
        MLV_get_size_of_adapted_text_box_with_font(texte, font_boutons, INTERLIGNE, w, h);
    else
        MLV_get_size_of_adapted_text_box(texte, INTERLIGNE, w, h);
}

void afficher_victoire(victoire *m, Ressources *res){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();

    MLV_draw_filled_rectangle(0, 0, w, h, MLV_rgba(0, 255, 0, 100));
    if (res->police_titre != NULL)
        MLV_draw_text_with_font(230, 80, "Victoire", res->police_titre, MLV_COLOR_WHITE);
    else
        MLV_draw_text(230, 80, "Victoire", MLV_COLOR_WHITE);

    for (i = 0; i < NB_MAX_V_D; i++){
        verification_font_exist_vic_def(m->pos_x_v[i], m->pos_y_v[i], m->textes[i], res->police_bouton);
    }
    MLV_actualise_window();
}

void afficher_defaite(defaite *m, Ressources *res){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();

    MLV_draw_filled_rectangle(0, 0, w, h, MLV_rgba(255, 0, 0, 100));
    if (res->police_titre != NULL)
        MLV_draw_text_with_font(230, 80, "Defaite", res->police_titre, MLV_COLOR_WHITE);
    else
        MLV_draw_text(230, 80, "Defaite", MLV_COLOR_WHITE);

    for (i = 0; i < NB_MAX_V_D; i++){
        verification_font_exist_vic_def(m->pos_x_v[i], m->pos_y_v[i], m->textes[i], res->police_bouton);
    }
    MLV_actualise_window();
}

/* attend un clic et renvoie le bouton choisi (-1 sinon) */
int detecter_clic_defaite(defaite *m, MLV_Font *font_boutons){
    int largeur[NB_MAX_V_D], hauteur[NB_MAX_V_D];
    int mx, my, i;
    int e;
    Etats_defaite etats[NB_MAX_V_D] = {Rejouer, Menu_principale_d};

    for (i = 0; i < NB_MAX_V_D; i++)
    {
        taille_boite_vic_def(m->textes[i], font_boutons, &largeur[i], &hauteur[i]);
    }

    MLV_wait_mouse(&mx, &my);
    e = -1;
    for (i = 0; i < NB_MAX_V_D; i++)
    {
        if (mx >= m->pos_x_v[i] && mx <= m->pos_x_v[i] + largeur[i] &&
            my >= m->pos_y_v[i] && my <= m->pos_y_v[i] + hauteur[i])
        {
            e = etats[i];
        }
    }

    return e;
}

/* attend un clic et renvoie le bouton choisi (-1 sinon) */
int detecter_clic_victoire(victoire *m, MLV_Font *font_boutons){
    int largeur[NB_MAX_V_D], hauteur[NB_MAX_V_D];
    int mx, my, i;
    int e;
    Etats_victoire etats[NB_MAX_V_D] = {Continuer_v, Menu_principale_v};

    for (i = 0; i < NB_MAX_V_D; i++)
    {
        taille_boite_vic_def(m->textes[i], font_boutons, &largeur[i], &hauteur[i]);
    }

    MLV_wait_mouse(&mx, &my);
    e = -1;
    for (i = 0; i < NB_MAX_V_D; i++)
    {
        if (mx >= m->pos_x_v[i] && mx <= m->pos_x_v[i] + largeur[i] &&
            my >= m->pos_y_v[i] && my <= m->pos_y_v[i] + hauteur[i])
        {
            e = etats[i];
        }
    }

    return e;
}