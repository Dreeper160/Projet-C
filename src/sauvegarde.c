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