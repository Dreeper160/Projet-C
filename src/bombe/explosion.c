#include "explosion.h"
#include <MLV/MLV_all.h>
#define HAUT 0
#define BAS 1
#define GAUCHE 2
#define DROITE 3
#define FRAMES_EXPLOSION 12

static MLV_Image *sprite_explosion = NULL;

void charger_images_explosion(void)
{
    sprite_explosion = MLV_load_image("Ressources/bomb/Explosion-Sheet.png");
}

void liberer_images_explosion(void)
{
    if (sprite_explosion != NULL)
    {
        MLV_free_image(sprite_explosion);
        sprite_explosion = NULL;
    }
}

int executer_explosion(explosion *exp, const bombe *b, int map[LIGNES][COLONNES], bonus *bonus_jeu)
{
    int rayon;
    int i, j;
    int bloque;
    int nb_bloc_casser;

    int ligne, colonne;
    int centre_ligne = (int)(b->b.pos.y / TAILLE_CASE);
    int centre_colonne = (int)(b->b.pos.x / TAILLE_CASE);
    rayon = b->rayon;
    /**
     * chaque direction est representé par un nombre si possible un jour je ferai mieux
     * haut : 0
     * bas : 1
     * gauche : 2
     * droite: 3
     */
    nb_bloc_casser = 0;
    exp->nb_cases = 0;

    /* Ajoute le centre une seule fois */
    exp->cases[exp->nb_cases].ligne = centre_ligne;
    exp->cases[exp->nb_cases].colonne = centre_colonne;
    exp->nb_cases++;

    for (j = 0; j < 4; j++)
    {
        bloque = 0;
        for (i = 1; i <= rayon && bloque == 0; i++)
        {
            ligne = centre_ligne;
            colonne = centre_colonne;

            if (j == HAUT)
                ligne -= i;

            else if (j == BAS)
                ligne += i;
            else if (j == GAUCHE)
                colonne -= i;
            else if (j == DROITE)
                colonne += i;

            if (ligne < 0 || ligne >= LIGNES || colonne < 0 || colonne >= COLONNES)
            {
                bloque = 1;
            }
            else if (map[ligne][colonne] == 2)
            {
                bloque = 1;
            }
            else
            {
                /* Cette case est touchée */
                exp->cases[exp->nb_cases].ligne = ligne;
                exp->cases[exp->nb_cases].colonne = colonne;
                exp->nb_cases++;

                if (map[ligne][colonne] == 1)

                {
                    map[ligne][colonne] = 0;
                    nb_bloc_casser += 1;
                    spawn_trifolium(bonus_jeu, ligne, colonne);
                }
            }
        }
    }
    exp->active = 1;
    clock_gettime(CLOCK_MONOTONIC, &exp->temps_apparition);
    return nb_bloc_casser;
}

void afficher_explosion(const explosion *exp)
{
    int i;
    int x;
    int y;
    int frame;
    struct timespec maintenant;
    double secondes_ecoulees;

    if (exp->active != 0)
    {
        if (sprite_explosion != NULL)
        {
            clock_gettime(CLOCK_MONOTONIC, &maintenant);
            secondes_ecoulees =
                (maintenant.tv_sec - exp->temps_apparition.tv_sec) +
                (maintenant.tv_nsec - exp->temps_apparition.tv_nsec) / 1e9;
            if (secondes_ecoulees < 0.0)
                secondes_ecoulees = 0.0;

            frame = (int)(secondes_ecoulees / DUREE_EXPLOSION * FRAMES_EXPLOSION);
            if (frame >= FRAMES_EXPLOSION)
                frame = FRAMES_EXPLOSION - 1;
        }

        for (i = 0; i < exp->nb_cases; i++)
        {
            x = exp->cases[i].colonne * TAILLE_CASE;
            y = exp->cases[i].ligne * TAILLE_CASE;
            if (sprite_explosion != NULL)
            {
                MLV_draw_partial_image(
                    sprite_explosion,
                    frame * TAILLE_CASE,
                    0,
                    TAILLE_CASE,
                    TAILLE_CASE,
                    x,
                    y);
            }
            else
            {
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE,
                                          MLV_COLOR_ORANGE);
            }
        }
    }
}

int entite_touche_explosion(const explosion *exp, const entite *e)
{
    int ligne_entite;
    int colonne_entite;
    int i;
    int touche;
    int sortir;
    touche = 0;
    sortir = 0;
    if (exp->active == 0 || e->est_en_vie == 0)
        sortir = 1;

    ligne_entite = (int)(e->pos.y / TAILLE_CASE);
    colonne_entite = (int)(e->pos.x / TAILLE_CASE);

    for (i = 0; i < exp->nb_cases && sortir != 1; i++)
    {
        if (exp->cases[i].ligne == ligne_entite &&
            exp->cases[i].colonne == colonne_entite)
        {
            touche = 1;
        }
    }

    return touche;
}

void actualiser_explosion(explosion *exp)
{
    struct timespec maintenant;
    double duree_ecoulee;

    if (exp->active == 1)
    {
        clock_gettime(CLOCK_MONOTONIC, &maintenant);
        duree_ecoulee =
            (maintenant.tv_sec - exp->temps_apparition.tv_sec) +
            (maintenant.tv_nsec - exp->temps_apparition.tv_nsec) / 1e9;

        if (duree_ecoulee >= DUREE_EXPLOSION)
        {
            exp->active = 0;
            exp->nb_cases = 0;
        }
    }
}