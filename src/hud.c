#include "hud.h"
#include "constante.h"

void afficher_hud(int lvl, int score, int timer, MLV_Font *font_hud)
{
    int min, sec;

    if (timer < 0)
        timer = 0;

    min = timer / 60;
    sec = timer % 60;

    /* Bandeau sombre semi-transparent pour garder le texte lisible sur les murs */
    MLV_draw_filled_rectangle(0, 0, COLONNES * TAILLE_CASE, TAILLE_CASE, MLV_rgba(0, 0, 0, 160));

    MLV_draw_text_with_font(20, 12, "Level %d", font_hud, MLV_COLOR_WHITE, lvl);
    MLV_draw_text_with_font(250, 12, "%02d:%02d", font_hud, MLV_COLOR_WHITE, min, sec);
    MLV_draw_text_with_font(490, 12, "Score : %d", font_hud, MLV_COLOR_WHITE, score);
}

int calculer_temps_restant(time_t debut_niveau, int duree_max)
{
    int ecoule;
    int restant;

    ecoule = (int)(time(NULL) - debut_niveau);
    restant = duree_max - ecoule;

    if (restant < 0)
        restant = 0;

    return restant;
}