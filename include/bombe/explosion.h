#ifndef _EXPLOSION_H_
#define _EXPLOSION_H_
#include "entite.h"
#include <time.h>
#include "bombe.h"
#include "bonus.h"
#include "constante.h"

/** @brief Coordonnées d'une case touchée par une explosion. */
typedef struct
{
    int ligne;
    int colonne;
} case_explosion;

/** @brief Représente une explosion active sur la grille. */
typedef struct
{
    case_explosion cases[LIGNES * COLONNES]; /** Cases touchées par les flammes. */
    int nb_cases;                            /** Nombre de cases touché valide dans cases. */
    int active;                              /** Indique si l'explosion est encore active. */
    struct timespec temps_apparition;        /** Heure d'apparition, avec CLOCK_MONOTONIC. */
} explosion;
/**
 * @brief Charge les images utilisees pour afficher les explosions.
 *
 */
void charger_images_explosion(void);
void liberer_images_explosion(void);
/* Execute une explosion depuis la bombe et met a jour les murs touches. */
int executer_explosion(explosion *exp, const bombe *b, int map[LIGNES][COLONNES], bonus *bonus_jeu);
/* Indique si une entite se trouve dans une case touchee par l'explosion. */
int entite_touche_explosion(const explosion *exp, const entite *e);
/* Desactive une explosion lorsque sa duree d'affichage est ecoule. */
void actualiser_explosion(explosion *exp);
/**
 * @brief Affiche toutes les cases actuellement touchees par l'explosion.
 *
 * @param exp represente l'explosion
 */
void afficher_explosion(const explosion *exp);

#endif
