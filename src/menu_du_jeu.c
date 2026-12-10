#include <MLV/MLV_all.h>
#include "constante.h"
#include "menu_du_jeu.h"

/* Initialisation du texte et positions des boutons dans une struct */
menu initialiser_menu(){
    menu t;
    int i;
    int pos_x[NB_MAX] = {280, 220, 220, 0};
    int pos_y[NB_MAX] = {160, 280, 400, 600};
    char *textes[NB_MAX] = {"Jouer", "Charger une partie", "Meilleurs Scores", "Quitter"};
    for (i=0;i<NB_MAX;i++){
        t.pos_x[i] = pos_x[i];
        t.pos_y[i] = pos_y[i];
        t.textes[i] = textes[i];
    }
    return t;
}
void afficher_menu(MLV_Font *font_titre, MLV_Font *font_boutons)
{
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    menu l;
    l = initialiser_menu(); /*On init la structure dans les fonction ou on a besoin des infos*/

    MLV_Image *fond = MLV_load_image("Ressources/30CF3D99-A218-4D1E-A230-D27B0C4E1571.jpg");

    if (fond != NULL)
    {
        MLV_resize_image(fond, w, h);
        MLV_draw_image(fond, 0, 0);
        MLV_free_image(fond);
    }

    MLV_draw_text_with_font(217, 40, "BomberMan", font_titre, MLV_COLOR_WHITE);

    for (i = 0; i < NB_MAX; i++)
    {
        MLV_draw_adapted_text_box_with_font(
            l.pos_x[i], l.pos_y[i],
            l.textes[i],
            font_boutons,
            INTERLIGNE,
            MLV_COLOR_WHITE, MLV_COLOR_WHITE, MLV_COLOR_BLACK,
            MLV_TEXT_CENTER);
    }

}

/**
 * @brief Attend un clic et renvoie l'état correspondant au bouton cliqué. Renvoie -1 si le clic est en dehors de tous les boutons.
 *
 * @param font_boutons
 * @return int
 */
int interagir_menu(MLV_Font *font_boutons)
{
    int largeur[NB_MAX], hauteur[NB_MAX];
    int mx, my, i;
    int e;
    Etat etats[NB_MAX] = {jouer, charger, meilleurs_score, quitter};
    menu l;
    l = initialiser_menu();

    for (i = 0; i < NB_MAX; i++)
    {
        MLV_get_size_of_adapted_text_box_with_font(
            l.textes[i], font_boutons, INTERLIGNE, &largeur[i], &hauteur[i]);
    }

    MLV_wait_mouse(&mx, &my);
    e = -1;
    for (i = 0; i < NB_MAX; i++)
    {
        if (mx >= l.pos_x[i] && mx <= l.pos_x[i] + largeur[i] && my >= l.pos_y[i] && my <= l.pos_y[i] + hauteur[i])
        {
            e = etats[i];
        }
    }
    return e;
}

