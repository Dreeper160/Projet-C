#include "sauvegarde.h"
#include "constante.h"
#include "entite.h"
#include "level.h"
#include "types_jeu.h"
#include "gestion_lvl.h"
#include <stdio.h>

int sauvegarder_partie(Partie *p, int slot){
    int i, l;
    FILE *f = NULL;
    FILE *s = NULL;
    char *fichiers[4] = {
        "saves/sauvegarde1.txt",
        "saves/sauvegarde2.txt",
        "saves/sauvegarde3.txt",
        "saves/sauvegarde4.txt"
    };

    if (slot < 1 || slot > 4) {
        fprintf(stderr, "Erreur numéro de sauvegarde impossible\n");
        return -1;
    }
    if ((f = fopen(fichiers[slot - 1], "w")) == NULL) {
        fprintf(stderr, "Erreur ouverture sauvegarde\n");
        return -1;
    }
    if ((s = fopen("saves/best_score.txt", "w")) == NULL) {
        fprintf(stderr, "Erreur ouverture sauvegarde\n");
        fclose(f);
        return -1;
    }
    fprintf(f,"%d %f %f %d %d %d\n", p->joueur.est_en_vie, p->joueur.pos.x, p->joueur.pos.y, p->joueur.direction, p->joueur.en_mouvement, p->joueur.frame_actuelle);
    fprintf(f,"%d\n", p->nb_ennemis);
    for(i = 0; i < p->nb_ennemis; i++) fprintf(f,"%d %f %f %d %d %d\n", p->ennemis[i].est_en_vie, p->ennemis[i].pos.x, p->ennemis[i].pos.y, p->ennemis[i].direction, p->ennemis[i].en_mouvement, p->ennemis[i].frame_actuelle);
    fprintf(f,"%d\n", p->timer);
    for(i = 0; i < LIGNES; i++){
        for(l = 0; l < COLONNES; l++) fprintf(f,"%d ", p->map[i][l]);
        fprintf(f,"\n");
    }
    fprintf(f,"%d\n", p->niveau);
    fprintf(f,"%d\n", p->theme_actuel);
    fclose(f);
    fclose(s);
    return 0;
}

int charger_partie(Partie *p, int slot){
    int i, j;
    FILE *f = NULL;
    FILE *s = NULL;
    char *fichiers[4] = {
        "saves/sauvegarde1.txt",
        "saves/sauvegarde2.txt",
        "saves/sauvegarde3.txt",
        "saves/sauvegarde4.txt"
    };

    if (slot < 1 || slot > 4) {
        fprintf(stderr, "Erreur numéro de sauvegarde impossible\n");
        return -1;
    }
    if ((f = fopen(fichiers[slot - 1], "r")) == NULL) {
        fprintf(stderr, "Erreur ouverture sauvegarde\n");
        return -1;
    }
    if ((s = fopen("saves/best_score.txt", "r")) == NULL) {
        fprintf(stderr, "Erreur ouverture sauvegarde\n");
        fclose(f);
        return -1;
    }
    fscanf(f,"%d %f %f %d %d %d\n", &p->joueur.est_en_vie, &p->joueur.pos.x, &p->joueur.pos.y, &p->joueur.direction, &p->joueur.en_mouvement, &p->joueur.frame_actuelle);
    p->joueur.vitesse_anim = MLV_get_time();
    fscanf(f,"%d",&p->nb_ennemis);
    for(i = 0; i < p->nb_ennemis; i++) {
        fscanf(f,"%d %f %f %d %d %d\n", &p->ennemis[i].est_en_vie, &p->ennemis[i].pos.x, &p->ennemis[i].pos.y, &p->ennemis[i].direction, &p->ennemis[i].en_mouvement, &p->ennemis[i].frame_actuelle);
        p->ennemis[i].vitesse_anim = MLV_get_time();
    }
    fscanf(f,"%d\n", &p->timer);
    for(i = 0; i < LIGNES; i++){
        for(j = 0; j < COLONNES; j++) fscanf(f,"%d ", &p->map[i][j]);
    }
    fscanf(f,"%d\n", &p->niveau);
    fscanf(f,"%d\n", &p->theme_actuel);

    reinitialiser_etat_niveau(p);

    /* Recompte des ennemis vivants */
    p->nb_ennemis_vivants = 0;
    for (i = 0; i < p->nb_ennemis; i++) if (p->ennemis[i].est_en_vie) p->nb_ennemis_vivants++;
    if(p->nb_ennemis > 0) p->afficher_e = 1;
    else p->afficher_e = 0;
    p->debut_niveau = time(NULL) - (p->temps_max - p->timer); /* Soustrait le temps deja ecoule (temps_max - timer) pour reprendre le chrono sans le reinitialiser */
    fclose(f);
    fclose(s);
    return 0;
}

/* Ajout : initialise la grille des 4 slots, reprise de main */
Sauvegarde init_interface_charger_p_sauver(void){
    Sauvegarde t;
    int i;
    int pos_x[NB_MAX] = {180, 380, 180, 380};
    int pos_y[NB_MAX] = {180, 180, 400, 400};
    char *textes[NB_MAX] = {"Slot 1", "Slot 2", "Slot 3", "Slot 4"};
    for (i = 0; i < NB_MAX; i++){
        t.pos_x[i] = pos_x[i];
        t.pos_y[i] = pos_y[i];
        t.textes[i] = textes[i];
    }
    return t;
}

MessageBox init_interface_message_box(void){
    MessageBox t;
    int i;
    int pos_x[NB_MAX_S] = {180, 380};
    int pos_y[NB_MAX_S] = {180, 180};
    char *textes[NB_MAX_S] = {"Oui","Non"};
    for (i = 0; i < NB_MAX_S; i++){
        t.pos_x[i] = pos_x[i];
        t.pos_y[i] = pos_y[i];
        t.textes[i] = textes[i];
    }
    return t;
}

/* Ajout : affiche l'ecran de choix des 4 slots */
void afficher_charger_p_sauver(MLV_Font *font_titre, MLV_Font *font_boutons){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    Sauvegarde l;
    MLV_Image *fond;
    l = init_interface_charger_p_sauver();

    MLV_clear_window(MLV_COLOR_BLACK);
    fond = MLV_load_image("Ressources/30CF3D99-A218-4D1E-A230-D27B0C4E1571.jpg");
    if (fond != NULL){
        MLV_resize_image(fond, w, h);
        MLV_draw_image(fond, 0, 0);
        MLV_free_image(fond);
    }

    MLV_draw_text_with_font(150, 60, "Charger Partie", font_titre, MLV_COLOR_WHITE);
    for (i = 0; i < NB_MAX; i++){
        MLV_draw_adapted_text_box_with_font(
            l.pos_x[i], l.pos_y[i],
            l.textes[i],
            font_boutons,
            INTERLIGNE,
            MLV_COLOR_WHITE, MLV_COLOR_BLACK, MLV_COLOR_WHITE,
            MLV_TEXT_CENTER);
    }
    MLV_actualise_window();
}

void afficher_sauver(MLV_Font *font_titre, MLV_Font *font_boutons){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    Sauvegarde l;
    MLV_Image *fond;
    l = init_interface_charger_p_sauver();

    MLV_clear_window(MLV_COLOR_BLACK);
    fond = MLV_load_image("Ressources/30CF3D99-A218-4D1E-A230-D27B0C4E1571.jpg");
    if (fond != NULL){
        MLV_resize_image(fond, w, h);
        MLV_draw_image(fond, 0, 0);
        MLV_free_image(fond);
    }

    MLV_draw_text_with_font(130, 60, "Sauvegarder", font_titre, MLV_COLOR_WHITE);
    for (i = 0; i < NB_MAX; i++){
        MLV_draw_adapted_text_box_with_font(
            l.pos_x[i], l.pos_y[i],
            l.textes[i],
            font_boutons,
            INTERLIGNE,
            MLV_COLOR_WHITE, MLV_COLOR_BLACK, MLV_COLOR_WHITE,
            MLV_TEXT_CENTER);
    }
    MLV_actualise_window();
}

/* Ajout : attend un clic et renvoie le numero du slot choisi */
int interagir_charger_p_sauver(MLV_Font *font_boutons){
    int largeur[NB_MAX], hauteur[NB_MAX];
    int mx, my, i;
    int e;
    Slot slots[NB_MAX] = {Slot_1, Slot_2, Slot_3, Slot_4};
    Sauvegarde l;
    l = init_interface_charger_p_sauver();

    for (i = 0; i < NB_MAX; i++){
        MLV_get_size_of_adapted_text_box_with_font(
            l.textes[i], font_boutons, INTERLIGNE, &largeur[i], &hauteur[i]);
    }

    MLV_wait_mouse(&mx, &my);
    e = -1;
    for (i = 0; i < NB_MAX; i++){
        if (mx >= l.pos_x[i] && mx <= l.pos_x[i] + largeur[i] && my >= l.pos_y[i] && my <= l.pos_y[i] + hauteur[i]){
            e = slots[i];
        }
    }
    return e;
}

/* Ajout : boucle jusqu'a ce qu'un slot valide soit choisi */
int choisir_slot_chargement(MLV_Font *font_titre, MLV_Font *font_boutons){
    int slot = -1;
    afficher_charger_p_sauver(font_titre, font_boutons);
    while (slot == -1) slot = interagir_charger_p_sauver(font_boutons);
    return slot;
}

int choisir_slot_sauvegarde(MLV_Font *font_titre, MLV_Font *font_boutons){
    int slot = -1;
    afficher_sauver(font_titre, font_boutons);
    while (slot == -1) slot = interagir_charger_p_sauver(font_boutons);
    return slot;
}

/* Lit le top 10 ; */
int charger_best_scores(int t[]){
    FILE *f = NULL;
    int i;
    for (i = 0; i < 10; i++) t[i] = 0;
    if ((f = fopen("saves/best_score.txt", "r")) == NULL){
        fprintf(stderr, "Erreur ouverture sauvegarde\n"); 
        return - 1;
    }
    for (i = 0; i < 10; i++) fscanf(f, "%d", &t[i]);
    fclose(f);
    return 0;
}

int sauvegarder_best_scores(int t[]){
    FILE *f = NULL;
    int i;
    if ((f = fopen("saves/best_score.txt", "w")) == NULL){
        fprintf(stderr,"Erreur ouverture sauvegarde\n");
        return -1;
    }
    for (i = 0; i < 10; i++) fprintf(f, "%d ", t[i]);
    fprintf(f, "\n");
    fclose(f);
    return 0;
}

/*return 1 si le slot de sauvegarde est plein ou non*/
int est_plein(int slot){
    int e = 0;
    char *fichiers[4] = {
        "saves/sauvegarde1.txt",
        "saves/sauvegarde2.txt",
        "saves/sauvegarde3.txt",
        "saves/sauvegarde4.txt"
    };
    FILE *f = NULL;
    if (slot >= 1 && slot <= 4){
        f = fopen(fichiers[slot - 1], "r");
        if (f != NULL){
            e = 1;
            fclose(f);
        }
    }
    return e;
}

void afficher_message_box(MLV_Font *font_boutons){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    MessageBox l;
    MLV_Image *fond;
    l = init_interface_message_box();

    MLV_clear_window(MLV_COLOR_BLACK);
    fond = MLV_load_image("Ressources/30CF3D99-A218-4D1E-A230-D27B0C4E1571.jpg");
    if (fond != NULL){
        MLV_resize_image(fond, w, h);
        MLV_draw_image(fond, 0, 0);
        MLV_free_image(fond);
    }

    MLV_draw_text_with_font(210, 60, "Sauvegarde pleine !", font_boutons, MLV_COLOR_WHITE);
    MLV_draw_text_with_font(165, 115, "Voulez-vous l'ecraser ?", font_boutons, MLV_COLOR_WHITE);
    for (i = 0; i < NB_MAX_S; i++){
        MLV_draw_adapted_text_box_with_font(
            l.pos_x[i], l.pos_y[i],
            l.textes[i],
            font_boutons,
            INTERLIGNE,
            MLV_COLOR_WHITE, MLV_COLOR_BLACK, MLV_COLOR_WHITE,
            MLV_TEXT_CENTER);
    }
    MLV_actualise_window();
}


int interagir_message_box(MLV_Font *font_boutons){
    int largeur[NB_MAX_S], hauteur[NB_MAX_S];
    int mx, my, i;
    int e;
    boutons_s etat[NB_MAX_S] = {Oui,Non};
    MessageBox l;
    l = init_interface_message_box();

    for (i = 0; i < NB_MAX_S; i++){
        MLV_get_size_of_adapted_text_box_with_font(
            l.textes[i], font_boutons, INTERLIGNE, &largeur[i], &hauteur[i]);
    }

    MLV_wait_mouse(&mx, &my);
    e = -1;
    for (i = 0; i < NB_MAX_S; i++){
        if (mx >= l.pos_x[i] && mx <= l.pos_x[i] + largeur[i] && my >= l.pos_y[i] && my <= l.pos_y[i] + hauteur[i]){
            e = etat[i];
        }
    }
    return e;
}

int boucle_message_box(MLV_Font *font_boutons){
    int e = -1;
    afficher_message_box(font_boutons);
    MLV_actualise_window();
    while (e == -1) e = interagir_message_box(font_boutons);
    return e;
}