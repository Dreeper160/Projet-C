#include "best_score.h"
#include "sauvegarde.h"

void maj_score(int t[], int score_actuel)
{
    int i;
    int res = 0;
    if (score_actuel <= t[9])
        res = 1;
    for (i = 0; i < 10 && res != 1; i++)
        if (t[i] == score_actuel)
            res = 1;
    if (res == 0)
    {
        i = 9;
        while (i > 0 && score_actuel > t[i - 1])
        {
            t[i] = t[i - 1];
            i--;
        }
        t[i] = score_actuel;
    }
}

/* Insere le score dans le classement puis sauvegarde le fichier */
void enregistrer_score(int t[], int score){
    maj_score(t, score);
    sauvegarder_best_scores(t);
}

/* Ajout : affiche le classement des 10 meilleurs scores. */
void interface_best_score(MLV_Font *font_titre, MLV_Font *font_boutons, int t[])
{
    int i, x = 200, y = 160, nb = 1;
    MLV_clear_window(MLV_COLOR_BLACK);
    MLV_draw_text_with_font(120, 20, "Meilleurs  Scores", font_titre, MLV_COLOR_WHITE);
    for (i = 0; i < 9; i++)
    {
        MLV_draw_text_with_font(x, y, "-%d                                               Score : %d", font_boutons, MLV_COLOR_WHITE, nb, t[i]);
        y += 40;
        nb++;
    }
    MLV_draw_text_with_font(x, y, "-10                                           Score : %d", font_boutons, MLV_COLOR_WHITE, t[9]);
    MLV_actualise_window();
}
