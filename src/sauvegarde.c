#include "sauvegarde.h"
#include "gestion_lvl.h"
#include <stdio.h>
#include <time.h>

int sauvegarder_partie(Partie *p, int slot){
    int i, l;
    FILE *f = NULL;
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
    fprintf(f, "%d\n", p->score);
    fclose(f);
    return 0;
}

int charger_partie(Partie *p, int slot){
    int i, j;
    FILE *f = NULL;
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
    /* Lit les entites, le timer, la grille, le niveau, le theme puis le score dans cet ordre. */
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
    if (fscanf(f, "%d", &p->score) != 1) p->score = 0;

    reinitialiser_etat_niveau(p);

    /* Recompte des ennemis vivants */
    p->nb_ennemis_vivants = 0;
    for (i = 0; i < p->nb_ennemis; i++) if (p->ennemis[i].est_en_vie) p->nb_ennemis_vivants++;
    if(p->nb_ennemis > 0) p->afficher_e = 1;
    else p->afficher_e = 0;
    p->debut_niveau = time(NULL) - (p->temps_max - p->timer); /* Soustrait le temps deja ecoule (temps_max - timer) pour reprendre le chrono sans le reinitialiser */
    fclose(f);
    return 0;
}

/* initialise la grille des 4 slots, reprise de main */
void init_sauvegarde_et_charger(Sauvegarde *m){
    int i;
    int pos_x[NB_MAX_S_C] = {180, 380, 180, 380,0};
    int pos_y[NB_MAX_S_C] = {180, 180, 400, 400,600};
    char *textes[NB_MAX_S_C] = {"Slot 1", "Slot 2", "Slot 3", "Slot 4", "Retour"};
    for (i = 0; i < NB_MAX_S_C; i++){
        m->pos_x[i] = pos_x[i];
        m->pos_y[i] = pos_y[i];
        m->textes[i] = textes[i];
    }
}

void init_message_box(MessageBox *m){
    int i;
    int pos_x[NB_MAX_S] = {200, 400};
    int pos_y[NB_MAX_S] = {200, 200};
    char *textes[NB_MAX_S] = {"Oui","Non"};
    for (i = 0; i < NB_MAX_S; i++){
        m->pos_x[i] = pos_x[i];
        m->pos_y[i] = pos_y[i];
        m->textes[i] = textes[i];
    }
}


/* affiche l'ecran de choix des 4 slots */
void verification_font_exist_sauv_et_charg_mess_box(int x, int y, char *textes, MLV_Font *font_boutons){
    if(font_boutons != NULL){
            MLV_draw_adapted_text_box_with_font(
                x, y,
                textes,
                font_boutons,
                INTERLIGNE,
                MLV_COLOR_WHITE, MLV_COLOR_BLACK, MLV_COLOR_WHITE,
                MLV_TEXT_CENTER);
    } 
    else{
            MLV_draw_adapted_text_box(
                x, y,
                textes,
                INTERLIGNE,
                MLV_COLOR_WHITE, MLV_COLOR_BLACK, MLV_COLOR_WHITE,
                MLV_TEXT_CENTER);
    } 
}

void taille_boite_sauv_et_charg_mess_b(char *texte, MLV_Font *font_boutons, int *w, int *h){
    if (font_boutons != NULL)
        MLV_get_size_of_adapted_text_box_with_font(texte, font_boutons, INTERLIGNE, w, h);
    else
        MLV_get_size_of_adapted_text_box(texte, INTERLIGNE, w, h);
}

void afficher_sauvegarder(Sauvegarde *m, Ressources *res){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    MLV_clear_window(MLV_COLOR_BLACK); /*Par défault si le fond ne charger pas on a un fond noir*/
  
    if (res->fond != NULL){ /*Si le fichier du fond existe on le charge*/
        MLV_resize_image(res->fond, w, h);
        MLV_draw_image(res->fond, 0, 0);
    } 

    if(res->police_titre != NULL) MLV_draw_text_with_font(190, 60, "Sauvegarder", res->police_titre, MLV_COLOR_WHITE);
    else MLV_draw_text(190, 60, "Sauvegarder", MLV_COLOR_WHITE);
    
    for (i = 0; i < NB_MAX_S_C; i++){
        verification_font_exist_sauv_et_charg_mess_box(m->pos_x[i],m->pos_y[i],m->textes[i],res->police_bouton);
    }
    MLV_actualise_window();
}

void afficher_charger_p(Sauvegarde *m, Ressources *res){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    MLV_clear_window(MLV_COLOR_BLACK); /*Par défault si le fond ne charger pas on a un fond noir*/
  
    if (res->fond != NULL){ /*Si le fichier du fond existe on le charge*/
        MLV_resize_image(res->fond, w, h);
        MLV_draw_image(res->fond, 0, 0);
    } 

    if(res->police_titre != NULL) MLV_draw_text_with_font(150, 60, "Charger Partie", res->police_titre, MLV_COLOR_WHITE);
    else MLV_draw_text(150, 60, "Charger Partie", MLV_COLOR_WHITE);
    
    for (i = 0; i < NB_MAX_S_C; i++){
        verification_font_exist_sauv_et_charg_mess_box(m->pos_x[i],m->pos_y[i],m->textes[i],res->police_bouton);
    }
    MLV_actualise_window();
}


/* attend un clic et renvoie le numero du slot choisi */
int detecter_clic_sauv_et_charg(Sauvegarde *m, MLV_Font *font_boutons){
    int largeur[NB_MAX_S_C], hauteur[NB_MAX_S_C];
    int mx, my, i;
    int e;
    Slot boutons[NB_MAX_S_C] = {Slot_1,Slot_2,Slot_3,Slot_4,Retour};

    for (i = 0; i < NB_MAX_S_C; i++)
    {
        taille_boite_sauv_et_charg_mess_b(m->textes[i], font_boutons, &largeur[i], &hauteur[i]);
    }

    MLV_wait_mouse(&mx, &my);
    e = -1;
    for (i = 0; i < NB_MAX_S_C; i++)
    {
        if (mx >= m->pos_x[i] && mx <= m->pos_x[i] + largeur[i] &&
            my >= m->pos_y[i] && my <= m->pos_y[i] + hauteur[i])
        {
            e = boutons[i];
        }
    }

    return e;
}

/* boucle jusqu'a ce qu'un slot valide soit choisi */
int choisir_slot_chargement(Ressources *res){
    int slot = -1;
    Sauvegarde m;
    init_sauvegarde_et_charger(&m);
    afficher_charger_p(&m, res);
    while (slot == -1) slot = detecter_clic_sauv_et_charg(&m,res->police_bouton);
    return slot;
}

int choisir_slot_sauvegarde(Ressources *res){
    int slot = -1;
    Sauvegarde m;
    init_sauvegarde_et_charger(&m);
    afficher_sauvegarder(&m,res);
    while (slot == -1) slot = detecter_clic_sauv_et_charg(&m,res->police_bouton);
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


void afficher_message_box(MessageBox *m, Ressources *res){
    int i;
    int w = MLV_get_window_width();
    int h = MLV_get_window_height();
    MLV_clear_window(MLV_COLOR_BLACK); /*Par défault si le fond ne charger pas on a un fond noir*/
  
    if (res->fond != NULL){ /*Si le fichier du fond existe on le charge*/
        MLV_resize_image(res->fond, w, h);
        MLV_draw_image(res->fond, 0, 0);
    } 

    if(res->police_bouton != NULL){
        MLV_draw_text_with_font(250, 60, "Sauvegarde pleine !", res->police_bouton, MLV_COLOR_WHITE);
        MLV_draw_text_with_font(230, 115, "Voulez-vous l'ecraser ?", res->police_bouton, MLV_COLOR_WHITE); 
    } 
    else{
        MLV_draw_text(240, 60, "Sauvegarde pleine !", MLV_COLOR_WHITE);
        MLV_draw_text(220, 115, "Voulez-vous l'ecraser ?", MLV_COLOR_WHITE); 
    }
    
    for (i = 0; i < NB_MAX_S; i++){
        verification_font_exist_sauv_et_charg_mess_box(m->pos_x[i],m->pos_y[i],m->textes[i],res->police_bouton);
    }
    MLV_actualise_window();
}


int detect_clic_message_box(MessageBox *m, MLV_Font *font_boutons){
    int largeur[NB_MAX_S], hauteur[NB_MAX_S];
    int mx, my, i;
    int e;
    boutons_s etat[NB_MAX_S] = {Oui,Non};

    for (i = 0; i < NB_MAX_S; i++){
        taille_boite_sauv_et_charg_mess_b(m->textes[i], font_boutons, &largeur[i], &hauteur[i]);
    }

    MLV_wait_mouse(&mx, &my);
    e = -1;
    for (i = 0; i < NB_MAX_S; i++){
        if (mx >= m->pos_x[i] && mx <= m->pos_x[i] + largeur[i] && my >= m->pos_y[i] && my <= m->pos_y[i] + hauteur[i]){
            e = etat[i];
        }
    }
    return e;
}

int boucle_message_box(Ressources *res){
    int e = -1;
    MessageBox m;
    init_message_box(&m);
    afficher_message_box(&m,res);
    while (e == -1) e = detect_clic_message_box(&m,res->police_bouton);
    return e;
}