#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 199309L
#endif

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL/SDL_mixer.h>
#include "constante.h"
#include "entite.h"
#include "level.h"
#include "joueur.h"
#include "bombe/bombe.h"
#include "bombe/bonus.h"
#include "menu_du_jeu.h"
#include "bombe/explosion.h"
#include "sauvegarde.h"
#include "victoire_defaite.h"
#include "hud.h"
#include "pause.h"
#include "ennemi.h"
#include "best_score.h"

int main(void)
{
    int map[LIGNES][COLONNES];
    Images_niveau themes[3];
    MLV_Image *sprites_ennemis[3];
    int theme_actuel = 0; /* 0 = ruins, 1 = waterfall, 2 = snowdin */
    int niveau = 1;
    int score = 0;
    int best_score[10] = {0};
    int temps_max = DUREE_PARTIE;
    int timer;
    time_t debut_niveau = 0;
    struct timespec debut, fin;
    double temps_ecoule_ms;
    double duree_image_ms = 1000.0 / 60.0;
    int attente_ms;
    MLV_Image *sprite_joueur = NULL;
    entite joueur;
    bombe bombe_joueur;
    bonus bonus_jeu;
    entite enemis[NB_MAX];
    int fin_jeu = 0;
    int en_menu = 1;
    int etat_jeu = quitter;
    int etat_p;
    int touche_bombe = 0;
    int touche_bonus_force = 0;
    int touche_save = 0;
    int touche_load = 0;
    int touche_rand = 0;
    int touche_lvl1 = 0;
    int touche_victoire = 0;
    int victoire_affichee = 0;
    int defaite_affichee = 0;
    int audio_initialise = 0;
    int bonus_actif_precedent;
    int i, j, k = 0, l;
    int nb_ennemis_vivants = 0;
    int continue_p = 0;
    int afficher_e = 0;
    int pos_x[LIGNES * COLONNES];
    int pos_y[LIGNES * COLONNES];
    explosion explosion_joueur;
    MLV_Keyboard_button touche;
    MLV_Font *police_bouton;
    MLV_Font *police_titre;
    MLV_Music *musique_bonus = NULL;

    timer = temps_max;
    bombe_joueur.rayon = RAYON_BOMBE_BASE;
    bombe_joueur.b.est_en_vie = 0;
    bombe_joueur.state = BOMBE_MECHE;
    initialiser_bonus(&bonus_jeu);
    explosion_joueur.active = 0;
    explosion_joueur.nb_cases = 0;

    srand((unsigned int)time(NULL));

    MLV_create_window("Bomberman", "Bomberman", COLONNES * TAILLE_CASE, LIGNES * TAILLE_CASE);

    for (i = 0; i < 3; i++)
    {
        charger_images_niveau(&themes[i], i);
        charger_images_ennemi(&sprites_ennemis[i], i);
    }

    charger_images_joueur(&sprite_joueur);
    charger_images_bombe();
    charger_images_explosion();
    charger_images_trifolium();
    police_bouton = MLV_load_font(FONT, 20);
    police_titre = MLV_load_font(FONT, 50);

    if (police_bouton == NULL || police_titre == NULL)
    {
        fprintf(stderr, "Erreur : impossible de charger la police (%s).\n", FONT);
        if (police_bouton != NULL)
            MLV_free_font(police_bouton);
        if (police_titre != NULL)
            MLV_free_font(police_titre);
        liberer_images_joueur(sprite_joueur);
        liberer_images_bombe();
        liberer_images_explosion();
        liberer_images_trifolium();
        for (i = 0; i < 3; i++)
        {
            liberer_images_niveau(&themes[i]);
            liberer_images_ennemi(sprites_ennemis[i]);
        }
        MLV_free_window();
        return 1;
    }

    while (en_menu)
    {
        MLV_clear_window(MLV_COLOR_BLACK);
        afficher_menu(police_titre, police_bouton);
        MLV_actualise_window();
        etat_jeu = interagir_menu(police_bouton);

        if (etat_jeu == jouer)
        {
            rempl_lvl_1(map);
            theme_actuel = 0; /* Ruins pour le niveau 1 */
            niveau = 1;
            score = 0;
            k = 0;
            afficher_e = 0;
            nb_ennemis_vivants = 0;
            victoire_affichee = 0;
            defaite_affichee = 0;
            debut_niveau = time(NULL);
            initialiser_joueur(&joueur, 1, 1);
            en_menu = 0;
        }
        else if (etat_jeu == charger)
        {
            if (charger_partie(1, map, &niveau, &joueur, enemis, &k, &timer, &theme_actuel, best_score) == 0)
            {
                nb_ennemis_vivants = 0;
                for (j = 0; j < k; j++)
                {
                    if (enemis[j].est_en_vie)
                        nb_ennemis_vivants++;
                }
                afficher_e = (k > 0) ? 1 : 0;
                score = 0;
                victoire_affichee = 0;
                defaite_affichee = 0;
                debut_niveau = time(NULL) - (temps_max - timer);
                en_menu = 0;
            }
            else
            {
                fprintf(stderr, "Impossible de charger la sauvegarde 1.\n");
            }
        }
        else if (etat_jeu == options)
        {
            fprintf(stderr, "Le menu Options n'est pas encore implemente.\n");
        }
        else if (etat_jeu == quitter)
        {
            fin_jeu = 1;
            en_menu = 0;
        }
    }

    if (!fin_jeu)
    {
        MLV_init_audio();
        audio_initialise = 1;
        musique_bonus = MLV_load_music("Ressources/sounds/Yu-Peng_Chen_HOYO-MiX_-_Let_s_Go_Crimson_Knight.ogg");
        if (musique_bonus == NULL)
            fprintf(stderr, "Impossible de charger la musique du bonus; la partie continue sans musique.\n");
    }

    while (!fin_jeu)
    {
        clock_gettime(CLOCK_REALTIME, &debut);

        touche = MLV_KEYBOARD_NONE;

        if (MLV_get_keyboard_state(MLV_KEYBOARD_ESCAPE) == MLV_PRESSED)
        {
            continue_p = 1;
            MLV_clear_window(MLV_COLOR_BLACK);
            interface_pause(police_titre, police_bouton);
            MLV_actualise_window();

            while (continue_p)
            {
                etat_p = interagir_pause(police_bouton);
                if (etat_p == Continuer)
                {
                    continue_p = 0;
                }
                else if (etat_p == Menu)
                {
                    continue_p = 0;
                    fin_jeu = 1;
                }
            }
        }
        else if (MLV_get_keyboard_state(MLV_KEYBOARD_UP) == MLV_PRESSED ||
                 MLV_get_keyboard_state(MLV_KEYBOARD_z) == MLV_PRESSED)
        {
            touche = MLV_KEYBOARD_UP;
        }
        else if (MLV_get_keyboard_state(MLV_KEYBOARD_DOWN) == MLV_PRESSED ||
                 MLV_get_keyboard_state(MLV_KEYBOARD_s) == MLV_PRESSED)
        {
            touche = MLV_KEYBOARD_DOWN;
        }
        else if (MLV_get_keyboard_state(MLV_KEYBOARD_LEFT) == MLV_PRESSED ||
                 MLV_get_keyboard_state(MLV_KEYBOARD_q) == MLV_PRESSED)
        {
            touche = MLV_KEYBOARD_LEFT;
        }
        else if (MLV_get_keyboard_state(MLV_KEYBOARD_RIGHT) == MLV_PRESSED ||
                 MLV_get_keyboard_state(MLV_KEYBOARD_d) == MLV_PRESSED)
        {
            touche = MLV_KEYBOARD_RIGHT;
        }

        if (MLV_get_keyboard_state(MLV_KEYBOARD_p) == MLV_PRESSED)
        {
            if (!touche_bonus_force)
            {
                bonus_jeu.forcer_prochain_drop = 1;
                touche_bonus_force = 1;
            }
        }
        else
        {
            touche_bonus_force = 0;
        }

        deplacer_joueur(&joueur, touche, map);
        if (bombe_joueur.b.est_en_vie == 1 &&
            bombe_expiree(&bombe_joueur) == 1)
        {
            score += executer_explosion(&explosion_joueur, &bombe_joueur, map, &bonus_jeu) * SCORE_MUR_DETRUIT;
        }

        bonus_actif_precedent = bonus_jeu.effet.actif;
        actualiser_bonus(&bonus_jeu);
        if (bonus_actif_precedent == 1 && bonus_jeu.effet.actif == 0)
        {
            bombe_joueur.rayon = RAYON_BOMBE_BASE;
            if (musique_bonus != NULL)
                Mix_FadeOutMusic(4000);
        }

        if (ramasser_trifolium(&bonus_jeu, &joueur) == 1)
        {
            if (musique_bonus != NULL)
                MLV_play_music(musique_bonus, 1.0, -1);
            bombe_joueur.rayon = RAYON_BONUS;
        }

        actualiser_explosion(&explosion_joueur);
        if (bonus_jeu.effet.actif == 0 &&
            entite_touche_explosion(&explosion_joueur, &joueur))
            joueur.est_en_vie = 0;

        if (afficher_e)
        {
            for (j = 0; j < k; j++)
            {
                if (enemis[j].est_en_vie)
                {
                    deplacer_ennemi(&enemis[j], map);
                    if (entite_touche_explosion(&explosion_joueur, &enemis[j]))
                    {
                        enemis[j].est_en_vie = 0;
                        nb_ennemis_vivants--;
                        score += SCORE_MORT_ENNEMI;
                    }
                    else if (bonus_jeu.effet.actif == 0)
                    {
                        joueur_touche_ennemi(enemis[j], &joueur);
                    }
                }
            }
        }

        if (MLV_get_keyboard_state(MLV_KEYBOARD_e) == MLV_PRESSED)
        {
            if (!touche_bombe && bombe_joueur.b.est_en_vie == 0)
            {
                placer_bombe(&bombe_joueur, joueur);
                touche_bombe = 1;
            }
        }
        else
        {
            touche_bombe = 0;
        }

        if (MLV_get_keyboard_state(MLV_KEYBOARD_k) == MLV_PRESSED)
        {
            if (!touche_save)
            {
                if (sauvegarder_partie(1, map, niveau, joueur, enemis, k, timer, theme_actuel, best_score) == 0)
                    printf("Partie sauvegardee dans saves/sauvegarde1.txt.\n");
                touche_save = 1;
            }
        }
        else
        {
            touche_save = 0;
        }

        if (MLV_get_keyboard_state(MLV_KEYBOARD_l) == MLV_PRESSED)
        {
            if (!touche_load)
            {
                if (charger_partie(1, map, &niveau, &joueur, enemis, &k, &timer, &theme_actuel, best_score) == 0)
                {
                    nb_ennemis_vivants = 0;
                    for (j = 0; j < k; j++)
                    {
                        if (enemis[j].est_en_vie)
                            nb_ennemis_vivants++;
                    }
                    afficher_e = (k > 0) ? 1 : 0;
                    victoire_affichee = 0;
                    defaite_affichee = 0;
                    debut_niveau = time(NULL) - (temps_max - timer);
                }
                touche_load = 1;
            }
        }
        else
        {
            touche_load = 0;
        }

        if (MLV_get_keyboard_state(MLV_KEYBOARD_r) == MLV_PRESSED)
        {
            if (!touche_rand)
            {
                rempl_lvl_rand(map);
                l = detect_zeros(pos_x, pos_y, map);
                k = (rand() % (4 - 1)) + 1;
                for (j = 0; j < k && l > 0; j++)
                {
                    i = rand() % l;
                    init_ennemi(&enemis[j], pos_x[i], pos_y[i]);
                    l--;
                    pos_x[i] = pos_x[l];
                    pos_y[i] = pos_y[l];
                }
                k = j;
                nb_ennemis_vivants = k;
                theme_actuel = rand() % 3;
                niveau++;
                score = 0;
                debut_niveau = time(NULL);
                initialiser_joueur(&joueur, 1, 1);
                victoire_affichee = 0;
                defaite_affichee = 0;
                afficher_e = 1;
                touche_rand = 1;
            }
        }
        else
        {
            touche_rand = 0;
        }

        if (MLV_get_keyboard_state(MLV_KEYBOARD_n) == MLV_PRESSED)
        {
            if (!touche_lvl1)
            {
                rempl_lvl_1(map);
                theme_actuel = 0; /* Ruins pour le niveau 1 */
                niveau = 1;
                score = 0;
                k = 0;
                debut_niveau = time(NULL);
                initialiser_joueur(&joueur, 1, 1);
                victoire_affichee = 0;
                defaite_affichee = 0;
                afficher_e = 0;
                nb_ennemis_vivants = 0;
                touche_lvl1 = 1;
            }
        }
        else
        {
            touche_lvl1 = 0;
        }

        if (MLV_get_keyboard_state(MLV_KEYBOARD_v) == MLV_PRESSED)
        {
            if (!touche_victoire)
            {
                for (i = 0; i < LIGNES; i++)
                {
                    for (j = 0; j < COLONNES; j++)
                    {
                        if (map[i][j] == 1)
                            map[i][j] = 0;
                    }
                }
                for (j = 0; j < k; j++)
                    enemis[j].est_en_vie = 0;
                nb_ennemis_vivants = 0;
                touche_victoire = 1;
            }
        }
        else
        {
            touche_victoire = 0;
        }

        if (!victoire_affichee && !defaite_affichee)
        {
            timer = calculer_temps_restant(debut_niveau, temps_max);
            if (verif_victoire(map, nb_ennemis_vivants) == 0)
            {
                victoire_affichee = 1;
                maj_score(best_score, score);
            }
            else if (verif_defaite(timer, joueur) == 1)
                defaite_affichee = 1;
        }

        MLV_clear_window(MLV_COLOR_BLACK);
        afficher_niveau(map, themes[theme_actuel]);
        afficher_trifolium(&bonus_jeu);
        afficher_explosion(&explosion_joueur);
        if (bombe_joueur.b.est_en_vie == 1)
            afficher_bombe(bombe_joueur, bonus_jeu.effet.actif);
        afficher_joueur(joueur, sprite_joueur);
        if (afficher_e)
        {
            for (j = 0; j < k; j++)
            {
                if (enemis[j].est_en_vie)
                    afficher_ennemi(enemis[j], sprites_ennemis[theme_actuel]);
            }
        }
        afficher_hud(niveau, score, timer, police_bouton);
        if (victoire_affichee)
            MLV_draw_text_with_font(200, 300, "VICTOIRE !", police_titre, MLV_COLOR_YELLOW);
        else if (defaite_affichee)
            MLV_draw_text_with_font(200, 300, "DEFAITE !", police_titre, MLV_COLOR_YELLOW);
        MLV_actualise_window();

        clock_gettime(CLOCK_REALTIME, &fin);
        temps_ecoule_ms = (fin.tv_sec - debut.tv_sec) * 1000.0 +
                          (fin.tv_nsec - debut.tv_nsec) / 1000000.0;
        if (temps_ecoule_ms < duree_image_ms)
        {
            attente_ms = (int)(duree_image_ms - temps_ecoule_ms);
            if (attente_ms > 0)
                MLV_wait_milliseconds(attente_ms);
        }
    }

    liberer_images_joueur(sprite_joueur);
    liberer_images_bombe();
    liberer_images_explosion();
    liberer_images_trifolium();
    for (i = 0; i < 3; i++)
    {
        liberer_images_niveau(&themes[i]);
        liberer_images_ennemi(sprites_ennemis[i]);
    }
    MLV_free_font(police_bouton);
    MLV_free_font(police_titre);
    if (audio_initialise)
    {
        if (musique_bonus != NULL)
        {
            MLV_stop_music();
            MLV_free_music(musique_bonus);
        }
        MLV_free_audio();
    }
    MLV_free_window();

    return 0;
}