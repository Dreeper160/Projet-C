#include "menu_du_jeu.h"
#include "gestion_lvl.h"
#include "sauvegarde.h"
#include "best_score.h"
#include <stdio.h>

/*On initie en strcuture toute les position et texte dont on aura besoin*/
void init_menu(Menu *m){
    int i;
    int pos_x[NB_MAX] = {280, 220, 225, 0};
    int pos_y[NB_MAX] = {160, 280, 400, 600};
    char *textes[NB_MAX] = {"Jouer", "Charger une partie", "Meilleurs Scores", "Quitter"};
    for (i = 0; i < NB_MAX; i++){
        m->pos_x[i] = pos_x[i];
        m->pos_y[i] = pos_y[i];
        m->textes[i] = textes[i];
    }
}

void verification_font_exist(int x, int y,char *texte, MLV_Font *font_boutons) {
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
void taille_boite(char *texte, MLV_Font *font_boutons, int *w, int *h){
    if (font_boutons != NULL)
        MLV_get_size_of_adapted_text_box_with_font(texte, font_boutons, INTERLIGNE, w, h);
    else
        MLV_get_size_of_adapted_text_box(texte, INTERLIGNE, w, h);
}

void afficher_menu(Menu *m, Ressources *res){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    MLV_clear_window(MLV_COLOR_BLACK); /*Par défault si le fond ne charger pas on a un fond noir*/
  
    if (res->fond != NULL){ /*Si le fichier du fond existe on le charge*/
        MLV_resize_image(res->fond, w, h);
        MLV_draw_image(res->fond, 0, 0);
    } 

    if(res->police_titre != NULL) MLV_draw_text_with_font(217, 40, "BomberMan", res->police_titre, MLV_COLOR_WHITE);
    else MLV_draw_text(217, 40, "BomberMan", MLV_COLOR_WHITE);
    
    for (i = 0; i < NB_MAX; i++){
        verification_font_exist(m->pos_x[i],m->pos_y[i],m->textes[i],res->police_bouton);
    }
    MLV_actualise_window();
}

/* Attend un clic souris et renvoie l'etat du bouton clique (-1 si hors bouton). */
int detecter_clic_menu(Menu *m, MLV_Font *font_boutons){
    int largeur[NB_MAX], hauteur[NB_MAX];
    int mx, my, i;
    int e;
    Boutons_Menu boutons[NB_MAX] = {jouer, charger, meilleurs_score, quitter};

    for (i = 0; i < NB_MAX; i++)
    {
        taille_boite(m->textes[i], font_boutons, &largeur[i], &hauteur[i]);
    }

    MLV_wait_mouse(&mx, &my);
    e = -1;
    for (i = 0; i < NB_MAX; i++)
    {
        if (mx >= m->pos_x[i] && mx <= m->pos_x[i] + largeur[i] &&
            my >= m->pos_y[i] && my <= m->pos_y[i] + hauteur[i])
        {
            e = boutons[i];
        }
    }

    return e;
}

void interagir_menu(Partie *p, Ressources *res){
    int en_menu = 1;
    int etat_jeu;
    int slot;
    int mx, my;
    Menu m;
    init_menu(&m);

    while (en_menu){
        afficher_menu(&m, res);
        etat_jeu = detecter_clic_menu(&m, res->police_bouton);

        if (etat_jeu == jouer){
            demarrer_niveau_1(p);
            en_menu = 0;
        }
        else if (etat_jeu == charger){
            /* Ajout : choix du slot de chargement repris de main */
            slot = choisir_slot_chargement(res);
            if (slot >=1 && slot <=4){ /*Si slot = 5 on sort du if Retour = 5*/
                if (charger_partie(p, slot) == 0 ){
                en_menu = 0;
                }
            }
        }
        else if (etat_jeu == meilleurs_score){
            /* Ajout : ecran des meilleurs scores repris de main */
            interface_best_score(res, p->best_score);
            MLV_wait_mouse(&mx, &my);
        }
        else if (etat_jeu == quitter){
            p->fin_jeu = 1;
            en_menu = 0;
        }
    }

}

/*Si le load font n'a rien trouvé il exit automatiquement. Pour contourner ca, on fait un fopen sur notre chemin. 
Si le fopen return NULL on met les police a NULL pour init la police par default. Sinon on charge la police.*/
void charger_fond_et_police(Ressources *res){
    FILE *f = fopen(FONT,"r");
    res->fond = MLV_load_image("Ressources/30CF3D99-A218-4D1E-A230-D27B0C4E1571.jpg");
    if (f != NULL){
        fclose(f);
        res->police_bouton = MLV_load_font(FONT, 20);
        res->police_titre = MLV_load_font(FONT, 50);
    }
    else{
        res->police_bouton = NULL;
        res->police_titre = NULL;
    }
}

void liberer_fond_et_police(Ressources *res){
    if (res->police_bouton != NULL) MLV_free_font(res->police_bouton);
    if (res->police_titre != NULL) MLV_free_font(res->police_titre);
    if (res->fond != NULL) MLV_free_image(res->fond);
}