#include "constante.h"
#include "entite.h"


/*Ces fonctions ressemble pratiquement toute aux fonction du fichier joueur.c (à une fonction près). S/o samy 
pour les travaux !*/

void init_enemis(entite *e, int x_depart, int y_depart) {
    e->pos.x = x_depart * TAILLE_CASE + TAILLE_CASE / 2.0;
    e->pos.y = y_depart * TAILLE_CASE + TAILLE_CASE / 2.0;
    e->est_en_vie = 1;
    e->direction = 0;
    e->en_mouvement = 0;
    e->frame_actuelle = 0;
    e->vitesse_anim = MLV_get_time();
}

void afficher_enemis(entite tab[NB_MAX],int nb) {
    int i;
    int largeur = LARGEUR_JOUEUR;
    int hauteur = HAUTEUR_JOUEUR;
    for(i=0;i<nb;i++){
        MLV_draw_filled_rectangle(tab[i].pos.x - (largeur / 2), tab[i].pos.y - (hauteur / 2), largeur, hauteur, MLV_COLOR_BLUE); /*Prototype*/
    } /*Prototype c'est pour ça qu'il n'y a pas d'images. Je m'en chargerai dès que vous avez valider.*/
}

void deplacer_enemis(entite *e, int map[LIGNES][COLONNES]){
    float futur_x, futur_y;
    float vitesse = 1.0;
    int rayon_x = (HAUTEUR_JOUEUR / 2) + 2;
    int rayon_y = (LARGEUR_JOUEUR / 2) + 2;
    int coter_gauche, coter_droite, coter_haut, coter_bas;
    int direction, essai;

    e->en_mouvement = 0;
    direction = e->direction;

    for (essai = 0; essai < 4; essai++)
    {
        futur_x = e->pos.x;
        futur_y = e->pos.y;

        if (direction == 0)
            futur_y -= vitesse;
        else if (direction == 1)
            futur_y += vitesse;
        else if (direction == 2)
            futur_x -= vitesse;
        else
            futur_x += vitesse;

        coter_gauche = (futur_x - rayon_y) / TAILLE_CASE;
        coter_droite = (futur_x + rayon_y) / TAILLE_CASE;
        coter_haut = (futur_y - rayon_x) / TAILLE_CASE;
        coter_bas = (futur_y + rayon_x) / TAILLE_CASE;

        if (map[coter_haut][coter_gauche] == 0 &&
            map[coter_haut][coter_droite] == 0 &&
            map[coter_bas][coter_gauche] == 0 &&
            map[coter_bas][coter_droite] == 0)
        {
            e->pos.x = futur_x;
            e->pos.y = futur_y;
            e->direction = direction;
            e->en_mouvement = 1;
            return;
        }

        direction = rand() % 4;
    }
}

