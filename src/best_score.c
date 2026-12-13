#include "best_score.h"
#include "sauvegarde.h"



void maj_score(int t[], int score_actuel)
{
    int i;
    int res = 0;
    /* Le tableau est trie par ordre decroissant et conserve les dix meilleurs scores. */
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

void verification_font_exist_score(int x, int y, int nb, int s, MLV_Font *font_boutons) {
    if (font_boutons != NULL)
        MLV_draw_text_with_font( x, y, "-%d                                               Score : %d",font_boutons,
            MLV_COLOR_WHITE,nb,s); /*Si le font réussi à charger adapted box a le parametre with_font*/
    else
        MLV_draw_text( x, y, "-%d                                               Score : %d",
            MLV_COLOR_WHITE,nb,s); /*Sinon il n'a pas la parametre with_font donc police par défault*/
}

/* affiche le classement des 10 meilleurs scores. */
void interface_best_score(Ressources *res, int t[])
{
    int i, x = 200, y = 160, nb = 1;
    MLV_clear_window(MLV_COLOR_BLACK);

    if(res->police_titre != NULL){
        MLV_draw_text_with_font(120, 20, "Meilleurs  Scores", res->police_titre, MLV_COLOR_WHITE);
        MLV_draw_text_with_font(0, 635, "Cliquez pour quitter", res->police_bouton, MLV_COLOR_WHITE);
    }
    else{
        MLV_draw_text(120, 20, "Meilleurs  Scores", MLV_COLOR_WHITE);
        MLV_draw_text(0, 635, "Cliquez pour quitter", MLV_COLOR_WHITE);
    }

    for (i = 0; i < 9; i++)
    {
        verification_font_exist_score(x, y, nb, t[i], res->police_bouton);
        y += 40;
        nb++;
    }

    /* Affiche separement le dixieme score pour conserver une numerotation allant de 1 a 10. */
    if (res->police_bouton != NULL) MLV_draw_text_with_font(x, y, "-10                                           Score : %d", res->police_bouton, MLV_COLOR_WHITE, t[9]);
    else MLV_draw_text(x, y, "-10                                           Score : %d", MLV_COLOR_WHITE, t[9]);

    MLV_actualise_window();
}
