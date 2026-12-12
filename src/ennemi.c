#include "ennemi.h"
#include "constante.h"
#include "entite.h"
#include <stdlib.h>


/*Ces fonctions ressemble pratiquement toute aux fonction du fichier joueur.c (à une fonction près). S/o samy 
pour les travaux !*/

void init_ennemi(entite *e, int x_depart, int y_depart) {
    e->pos.x = x_depart * TAILLE_CASE + TAILLE_CASE / 2.0;
    e->pos.y = y_depart * TAILLE_CASE + TAILLE_CASE / 2.0;
    e->est_en_vie = 1;
    e->direction = 0;
    e->en_mouvement = 0;
    e->frame_actuelle = 0;
    e->vitesse_anim = MLV_get_time();
}

void charger_images_ennemi(MLV_Image **sprite_ennemi, int n) {
    switch (n) {
        case 0: /* Ruins */
            *sprite_ennemi = MLV_load_image("Ressources/Ennemis/undertale_napstablook.png");
            break;
        case 1: /* Waterfall */
            *sprite_ennemi = MLV_load_image("Ressources/Ennemis/undertale_undyne.png");
            break;
        case 2: /* Snowdin */
            *sprite_ennemi = MLV_load_image("Ressources/Ennemis/undertale_papyrus.png");
            break;
        default:
            *sprite_ennemi = NULL;
    }
    if (*sprite_ennemi != NULL) MLV_resize_image(*sprite_ennemi, LARGEUR_JOUEUR * 4, HAUTEUR_JOUEUR * 4);
}

void afficher_ennemi(entite e, MLV_Image *sprite_ennemi) {
    /* dimensions d'une seule cellule d'animation du sprite */
    int largeur = LARGEUR_JOUEUR;
    int hauteur = HAUTEUR_JOUEUR;
    int frame_a_dessiner, direction;

    if (e.en_mouvement == 1) {
        frame_a_dessiner = e.frame_actuelle;
        direction = e.direction;
    }
    else{ /* si le joueur est a l'arret, on force la frame 1 du perso vers le bas */
        frame_a_dessiner = 1;
        direction = 1;
    }

    if (sprite_ennemi == NULL) MLV_draw_filled_rectangle(e.pos.x - (largeur / 2), e.pos.y - (hauteur / 2), largeur, hauteur, MLV_COLOR_BLACK);
    else {
        MLV_draw_partial_image(
            sprite_ennemi,
            frame_a_dessiner * largeur,
            direction * hauteur,
            largeur,
            hauteur,
            e.pos.x - (largeur / 2),
            e.pos.y - (hauteur / 2)
        );
    }
}

void deplacer_ennemi(entite *e, int map[LIGNES][COLONNES]){
    float futur_x, futur_y;
    float vitesse = 1.0;
    int rayon_x = (HAUTEUR_JOUEUR / 2) + 2;
    int rayon_y = (LARGEUR_JOUEUR / 2) + 2;
    int coter_gauche, coter_droite, coter_haut, coter_bas;
    int direction, essai;
    int max_frames = 4; /* correspond au nb d'image dans le sprite */
    /* on réinitialise le mouvement pour que le joueur s'arrête si on ne touche à rien */
    e->en_mouvement = 0;
    direction = e->direction;

    for (essai = 0; essai < 4; essai++)
    {
        futur_x = e->pos.x;
        futur_y = e->pos.y;

        if (direction == 0){
            futur_y -= vitesse;
            e->en_mouvement = 1;
        }
        if (direction == 1){
            futur_y += vitesse;
            e->en_mouvement = 1;
        }
        if (direction == 2){
            futur_x -= vitesse;
            e->en_mouvement = 1;
        }
        if (direction == 3){
            futur_x += vitesse;
            e->en_mouvement = 1;
        }

        coter_gauche = (futur_x - rayon_y) / TAILLE_CASE;
        coter_droite = (futur_x + rayon_y) / TAILLE_CASE;
        coter_haut = (futur_y - rayon_x) / TAILLE_CASE;
        coter_bas = (futur_y + rayon_x) / TAILLE_CASE;

        if (map[coter_haut][coter_gauche] == 0 &&
            map[coter_haut][coter_droite] == 0 &&
            map[coter_bas][coter_gauche] == 0 &&
            map[coter_bas][coter_droite] == 0)
        {
            
            /* gestion de l'annimation */
            if (e->en_mouvement == 1){
                int temps_actuel = MLV_get_time();

                /* On soustrait l'heure actuelle à l'ancienne heure pour voir le temps écoulé pour ne pas dépendre du nb de fps
                le temps 200ms est choisit arbitrairement pour avoir une animation fluide */
                if (temps_actuel - e->vitesse_anim >= 200)
                {
                    /* On met à jour l'heure du dernier changement d'image */
                    e->vitesse_anim = temps_actuel;
                    e->frame_actuelle++;

                    if (e->frame_actuelle >= max_frames) e->frame_actuelle = 0;
                }
            }
            else e->vitesse_anim = MLV_get_time(); /* on garde le temps actuelle si le joueur est à l'arret pour ne pas faire bugger l'animation */
            e->pos.x = futur_x;
            e->pos.y = futur_y;
            e->direction = direction;
            e->en_mouvement = 1;
            return;
        }

        direction = rand() % 4;
    }
}

void joueur_touche_ennemi(entite e, entite *j){
    int rayon_x = (HAUTEUR_JOUEUR / 2) + 2;
    int rayon_y = (LARGEUR_JOUEUR / 2) + 2;
    float pos_x_j = j->pos.x;
    float pos_y_j = j->pos.y;
    float pos_x_e = e.pos.x;
    float pos_y_e = e.pos.y;
    float coter_gauche_j, coter_droite_j, coter_haut_j, coter_bas_j;
    float coter_gauche_e, coter_droite_e, coter_haut_e, coter_bas_e;

    coter_gauche_j = (pos_x_j - rayon_y);
    coter_droite_j = (pos_x_j + rayon_y);
    coter_haut_j   = (pos_y_j - rayon_x);
    coter_bas_j    = (pos_y_j + rayon_x);
    coter_gauche_e = (pos_x_e - rayon_y);
    coter_droite_e = (pos_x_e + rayon_y);
    coter_haut_e   = (pos_y_e - rayon_x);
    coter_bas_e    = (pos_y_e + rayon_x);

    if (e.est_en_vie == 1){
        if (coter_gauche_j <= coter_droite_e && coter_droite_j >= coter_gauche_e 
            && coter_haut_j <= coter_bas_e && coter_bas_j >= coter_haut_e)
                j->est_en_vie = 0;
    }
}

void liberer_images_ennemi(MLV_Image *sprite_ennemi) {
    if (sprite_ennemi != NULL) MLV_free_image(sprite_ennemi);
}