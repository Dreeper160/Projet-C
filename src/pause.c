#include <MLV/MLV_all.h>
#include "constante.h"
#include "pause.h"


pause initialiser_pause(){
    pause t;
    int pos_x[NB_MAX] = {260, 250, 230};
    int pos_y[NB_MAX] = {180, 280, 380};
    char *textes[NB_MAX] = {"Continuer", "Sauvegarder", "Menu principale"};
    int i;

    for (i=0;i<NB_MAX;i++){
        t.pos_x[i] = pos_x[i];
        t.pos_y[i] = pos_y[i];
        t.textes[i] = textes[i];
    }
    return t;
}

void interface_pause(MLV_Font *font_titre,MLV_Font *font_boutons){
    int i;
    pause l;
    l = initialiser_pause();

    MLV_draw_text_with_font(270, 80, "Pause", font_titre, MLV_COLOR_WHITE);

    for (i = 0; i < NB_MAX - 1; i++)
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

int interagir_pause(MLV_Font *font_boutons)
{
    int largeur[NB_MAX], hauteur[NB_MAX];
    int mx, my, i;
    int e;
    Pause etats[NB_MAX] = {Continuer, Sauvegarder, Menu};
    pause l;
    l = initialiser_pause(); 
  

    for (i = 0; i < NB_MAX - 1; i++)
    {
        MLV_get_size_of_adapted_text_box_with_font(
            l.textes[i], font_boutons, INTERLIGNE, &largeur[i], &hauteur[i]);
    }

    MLV_wait_mouse(&mx, &my);
    e = -1;
    for (i = 0; i < NB_MAX - 1; i++)
    {
        if (mx >= l.pos_x[i] && mx <= l.pos_x[i] + largeur[i] && my >= l.pos_y[i] && my <= l.pos_y[i] + hauteur[i])
        {
            e = etats[i];
        }
    }
    return e;
}
