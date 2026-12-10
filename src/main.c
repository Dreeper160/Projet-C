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
#include "sauvegarde.h"

int main(void){
    Ressources res;
    Partie partie;
    struct timespec debut, fin;

    srand(time(NULL));
    MLV_create_window("Bomberman", "Bomberman", COLONNES * TAILLE_CASE, LIGNES * TAILLE_CASE);
    if (charger_ressources(&res) != 0){
        MLV_free_window();
        exit(EXIT_FAILURE);
    }
    initialiser_partie(&partie);
    charger_best_scores(partie.best_score);

    while (1){
        interagir_menu(&partie, &res);
        if (partie.fin_jeu) break;
        partie.retour_menu = 0;

        while (!partie.fin_jeu && !partie.retour_menu){
            clock_gettime(CLOCK_REALTIME, &debut);
            afficher_jeu(&partie, &res);

            if (partie.victoire_affichee || partie.defaite_affichee){
                gerer_fin_de_partie(&partie, &res);
                if (partie.fin_jeu || partie.retour_menu) break;
                continue;
            }

            gerer_directions_et_pause(&partie, &res);
            if (partie.retour_menu) break;
            gerer_evenements(&partie, &res);
            mettre_a_jour_partie(&partie, &res);
            resoudre_collisions(&partie, &res);

            clock_gettime(CLOCK_REALTIME, &fin);
            /* Calcule le temps ecoule entre debut et fin en millisecondes. */
            partie.temps_ecoule_ms = (fin.tv_sec - debut.tv_sec) * 1000.0 + (fin.tv_nsec - debut.tv_nsec) / 1000000.0;
            if (partie.temps_ecoule_ms < partie.duree_image_ms){
                partie.attente_ms = (int)(partie.duree_image_ms - partie.temps_ecoule_ms);
                if (partie.attente_ms > 0) MLV_wait_milliseconds(partie.attente_ms);
            }
        }
    }

    liberer_ressources(&res);
    MLV_free_window();
    exit(EXIT_SUCCESS);
}
