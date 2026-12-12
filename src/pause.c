#include "pause.h"
#include "constante.h"


void init_pause(Pause *m){
    int i;
    int pos_x[NB_MAX_P] = {260, 250, 235};
    int pos_y[NB_MAX_P] = {180, 280, 380};
    char *textes[NB_MAX_P] = {"Continuer", "Sauvegarder", "Menu principal"};
    for (i = 0; i < NB_MAX_P; i++){
        m->pos_x[i] = pos_x[i];
        m->pos_y[i] = pos_y[i];
        m->textes[i] = textes[i];
    }
}

void verification_font_exist_pause(int x, int y,char *texte, MLV_Font *font_boutons){
    if (font_boutons != NULL)
        MLV_draw_adapted_text_box_with_font(
            x, y, texte, font_boutons,INTERLIGNE,
            MLV_COLOR_WHITE, MLV_COLOR_WHITE, MLV_COLOR_BLACK, 
            MLV_TEXT_CENTER); /*Si le font réussi à charger adapted box a le parametre with_font*/
    else
        MLV_draw_adapted_text_box(
            x, y, texte, INTERLIGNE,
            MLV_COLOR_WHITE, MLV_COLOR_WHITE, MLV_COLOR_BLACK, 
            MLV_TEXT_CENTER); /*Sinon il n'a pas la parametre with_font donc police par défault*/
}

/*L'autre fonction vu que j'utilise la fonction getsize of adapted box with font*/
void taille_boite_pause(char *texte, MLV_Font *font_boutons, int *w, int *h){
    if (font_boutons != NULL)
        MLV_get_size_of_adapted_text_box_with_font(texte, font_boutons, INTERLIGNE, w, h);
    else
        MLV_get_size_of_adapted_text_box(texte, INTERLIGNE, w, h);
}

void afficher_pause(Pause *m, Ressources *res){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    MLV_clear_window(MLV_COLOR_BLACK); /*Par défault si le fond ne charger pas on a un fond noir*/
  
    if (res->fond != NULL){ /*Si le fichier du fond existe on le charge*/
        MLV_resize_image(res->fond, w, h);
        MLV_draw_image(res->fond, 0, 0);
    } 

    if(res->police_titre != NULL) MLV_draw_text_with_font(270, 80, "Pause", res->police_titre, MLV_COLOR_WHITE);
    else MLV_draw_text(270, 80, "Pause", MLV_COLOR_WHITE);
    
    for (i = 0; i < NB_MAX_P; i++){
        verification_font_exist_pause(m->pos_x[i],m->pos_y[i],m->textes[i],res->police_bouton);
    }
    MLV_actualise_window();
}


int detecter_clic_pause(Pause *m, MLV_Font *font_boutons){
    int largeur[NB_MAX_P], hauteur[NB_MAX_P];
    int mx, my, i;
    int e;
    Boutons_Pause boutons[NB_MAX_P] = {Continuer, Sauvegarder, menu};

    for (i = 0; i < NB_MAX_P; i++)
    {
        taille_boite_pause(m->textes[i], font_boutons, &largeur[i], &hauteur[i]);
    }

    MLV_wait_mouse(&mx, &my);
    e = -1;
    for (i = 0; i < NB_MAX_P; i++)
    {
        if (mx >= m->pos_x[i] && mx <= m->pos_x[i] + largeur[i] &&
            my >= m->pos_y[i] && my <= m->pos_y[i] + hauteur[i])
        {
            e = boutons[i];
        }
    }

    return e;
}
