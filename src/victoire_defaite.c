#include "victoire_defaite.h"
#include "constante.h"
#include "entite.h"

int verif_victoire(int map[LIGNES][COLONNES], int nb_ennemi){
    int i, j;
    int res = 0;
    for (i = 0; i < LIGNES; i++){
        for (j = 0; j < COLONNES; j++){
            if (map[i][j] == 1) res = 1;
        }
    }
    if (nb_ennemi > 0) res = 1;
    return res;
}

int verif_defaite(int t, entite j){
    int res = 0;
    if (t <= 0 || j.est_en_vie == 0) res = 1;
    return res;
}