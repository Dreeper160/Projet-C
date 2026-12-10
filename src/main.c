#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 199309L
#endif

#include <stdlib.h>
#include <time.h>
#include "types_jeu.h"
#include "ressources.h"
#include "temps.h"
#include "partie.h"
#include "evenements.h"
#include "collisions.h"
#include "affichage.h"
#include "menu_du_jeu.h"
#include "pause.h"

int main(){
    Ressources res;
    Partie partie;
    struct timespec debut, fin;
    float duree_image_ms = 1000.0 / 60.0; /* ~16.67 ms par image a 60 FPS */
    srand(time(NULL));
    MLV_create_window("Bomberman", "Bomberman", COLONNES * TAILLE_CASE, LIGNES * TAILLE_CASE);
    charger_ressources(&res);
    initialiser_partie(&partie);
    interagir_menu(&partie, &res);
    while (!partie.fin_jeu){
        clock_gettime(CLOCK_REALTIME, &debut);
        afficher_jeu(&partie, &res);
        gerer_directions_et_pause(&partie, &res);
        gerer_evenements(&partie, &res);
        mettre_a_jour_partie(&partie, &res);
        resoudre_collisions(&partie, &res);
        clock_gettime(CLOCK_REALTIME, &fin);
        /* Calcule le temps ecoule entre debut et fin en millisecondes. */
        partie.temps_ecoule_ms = (fin.tv_sec - debut.tv_sec) * 1000.0 + (fin.tv_nsec - debut.tv_nsec) / 1000000.0;
        if (partie.temps_ecoule_ms < partie.duree_image_ms){
            partie.attente_ms = partie.duree_image_ms - partie.temps_ecoule_ms;
            if (partie.attente_ms > 0) MLV_wait_milliseconds(partie.attente_ms);
        }
    }
    liberer_ressources(&res);
    MLV_free_window();
    exit(EXIT_SUCCESS);
}
/*
while (! quitter) {
Récupération du temps au début de l'image 
clock_gettime(CLOCK_REALTIME, &debut);
Affichage de l'image courante 
Puis récupération d'au plus un événement de clavier par image 
Résolution des événements 
Mise à jour du jeu 
Résolution des collisions 
Récupération du temps à la fin de l'image 
clock_gettime(CLOCK_REALTIME, &fin);
Calcul du temps passé sur l'image courante 
Attente si l'image a été trop rapide 
}
*/