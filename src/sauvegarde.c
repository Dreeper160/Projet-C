#include "sauvegarde.h"
#include "constante.h"
#include "entite.h"
#include "level.h"
#include <stdio.h>

int sauvegarder_partie(int nb, int map[LIGNES][COLONNES], int nb_lvl, entite j, entite e[], int nb_ennemi, int timer, int theme_actuel, int best_score[]) {
    int i, l;
    FILE *f = NULL;
    FILE *s = NULL;
    char *fichiers[4] = {
        "saves/sauvegarde1.txt",
        "saves/sauvegarde2.txt",
        "saves/sauvegarde3.txt",
        "saves/sauvegarde4.txt"
    };

    if (nb < 1 || nb > 4) {
        fprintf(stderr, "Erreur numéro de sauvegarde impossible\n");
        return -1;
    }
    if ((f = fopen(fichiers[nb - 1], "w")) == NULL) {
        fprintf(stderr, "Erreur ouverture sauvegarde\n");
        return -1;
    }
    if ((s = fopen("saves/best_score.txt", "w")) == NULL) {
        fprintf(stderr, "Erreur ouverture sauvegarde\n");
        fclose(f);
        return -1;
    }
    fprintf(f,"%d %f %f %d %d %d\n", j.est_en_vie, j.pos.x, j.pos.y, j.direction, j.en_mouvement, j.frame_actuelle);
    fprintf(f,"%d\n", nb_ennemi);
    for(i = 0; i < nb_ennemi; i++) fprintf(f,"%d %f %f %d %d %d\n", e[i].est_en_vie, e[i].pos.x, e[i].pos.y, e[i].direction, e[i].en_mouvement, e[i].frame_actuelle);
    for(i = 0; i < 10; i++) fprintf(s,"%d ",best_score[i]);
    fprintf(f,"%d\n", timer);
    for(i = 0; i < LIGNES; i++){
        for(l = 0; l < COLONNES; l++) fprintf(f,"%d ",map[i][l]);
        fprintf(f,"\n");
    }
    fprintf(f,"%d\n",nb_lvl);
    fprintf(f,"%d\n",theme_actuel);
    fclose(f);
    fclose(s);
    return 0;
}

int charger_partie(int nb, int map[LIGNES][COLONNES], int *nb_lvl, entite *j, entite e[], int *nb_ennemi, int *timer, int *theme_actuel, int best_score[]){
    int i, l;
    FILE *f = NULL;
    FILE *s = NULL;
    char *fichiers[4] = {
        "saves/sauvegarde1.txt",
        "saves/sauvegarde2.txt",
        "saves/sauvegarde3.txt",
        "saves/sauvegarde4.txt"
    };

    if (nb < 1 || nb > 4) {
        fprintf(stderr, "Erreur numéro de sauvegarde impossible\n");
        return -1;
    }
    if ((f = fopen(fichiers[nb - 1], "r")) == NULL) {
        fprintf(stderr, "Erreur ouverture sauvegarde\n");
        return -1;
    }
    if ((s = fopen("saves/best_score.txt", "r")) == NULL) {
        fprintf(stderr, "Erreur ouverture sauvegarde\n");
        fclose(f);
        return -1;
    }
    fscanf(f,"%d %f %f %d %d %d\n", &j->est_en_vie, &j->pos.x, &j->pos.y, &j->direction, &j->en_mouvement, &j->frame_actuelle);
    j->vitesse_anim = MLV_get_time();
    fscanf(f,"%d",&*nb_ennemi);
    for(i = 0; i < *nb_ennemi; i++) {
        fscanf(f,"%d %f %f %d %d %d\n", &e[i].est_en_vie, &e[i].pos.x, &e[i].pos.y, &e[i].direction, &e[i].en_mouvement, &e[i].frame_actuelle);
        e[i].vitesse_anim = MLV_get_time();
    }
    for(i = 0; i < 10; i++) fscanf(s,"%d ",&best_score[i]);
    fscanf(f,"%d\n",&*timer);
    for(i = 0; i < LIGNES; i++){
        for(l = 0; l < COLONNES; l++) fscanf(f,"%d ",&map[i][l]);
    }
    fscanf(f,"%d\n",&*nb_lvl);
    fscanf(f,"%d\n",&*theme_actuel);
    fclose(f);
    fclose(s);
    return 0;
}

Sauvegarde init_interface_charger_p_sauver(){
    Sauvegarde t;
    int i;
    int pos_x[NB_MAX] = {180, 380, 180, 380};
    int pos_y[NB_MAX] = {180, 180, 400, 400};
    char *textes[NB_MAX] = {"Slot 1", "Slot 2", "Slot 3", "Slot 4"};
    for (i=0;i<NB_MAX;i++){
        t.pos_x[i] = pos_x[i];
        t.pos_y[i] = pos_y[i];
        t.textes[i] = textes[i];
    }
    return t;
}


int afficher_charger_p_sauver(MLV_Font *font_titre, MLV_Font* font_boutons){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    Sauvegarde l;
    l = init_interface_charger_p_sauver(); /*On init la structure dans les fonction ou on a besoin des infos*/

    MLV_Image *fond = MLV_load_image("Ressources/30CF3D99-A218-4D1E-A230-D27B0C4E1571.jpg");

    if (fond != NULL)
    {
        MLV_resize_image(fond, w, h);
        MLV_draw_image(fond, 0, 0);
        MLV_free_image(fond);
    }

    MLV_draw_text_with_font(150, 60, "Charger Partie", font_titre, MLV_COLOR_WHITE);

    for (i = 0; i < NB_MAX; i++)
    {
        MLV_draw_adapted_text_box_with_font(
            l.pos_x[i], l.pos_y[i],
            l.textes[i],
            font_boutons,
            INTERLIGNE,
            MLV_COLOR_WHITE, MLV_COLOR_BLACK, MLV_COLOR_WHITE,
            MLV_TEXT_CENTER);
    }
    MLV_actualise_window();
    return 1;
}


int interagir_charger_p_sauver(MLV_Font *font_boutons){
    int largeur[NB_MAX], hauteur[NB_MAX];
    int mx, my, i;
    int e;
    Slot slots[NB_MAX] = {Slot_1, Slot_2, Slot_3, Slot_4};
    Sauvegarde l;
    l = init_interface_charger_p_sauver();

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
            e = slots[i];
        }
    }
    return e;
}


void boucle_aff(MLV_Font *font_titre, MLV_Font *font_boutons){
    int l =-1;
    afficher_charger_p_sauver(font_titre,font_boutons);
    while(l == -1){
        l = interagir_charger_p_sauver(font_boutons);
        switch(l){
            case 1:
                printf("slot1\n");
                break;
            case 2:
                printf("Slot2\n");
                break;
            case 3:
                printf("slot3\n");
                break;
            case 4:
                printf("Slot4\n");
                break;
            default:
                break;
            
        }
        
    }
}