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
    for(i = 0; i < 10; i++) fprintf(s,"%d ",p->best_score[i]);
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
    for(i = 0; i < 10; i++) fscanf(s,"%d ", &p->best_score[i]);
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