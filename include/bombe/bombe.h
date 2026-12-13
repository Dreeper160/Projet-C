#ifndef _BOMBE_H_
#define _BOMBE_H_
#include <time.h>
#include "entite.h" /* Définition du type entite*/

/**
 * @brief Représente une Bombe
 *
 */

typedef enum
{
    BOMBE_MECHE,
    BOMBE_IGNITE
    
} etat_bombe;

typedef struct
{
    entite b;                   /* Entité représentant la bombe*/
    int rayon;                  /* Rayon de l'explosion*/
    struct timespec temps_pose; /* Moment où la bombe a été posée*/
    etat_bombe state;
    struct timespec temps_explosion;
} bombe;

/**
 * @brief Représente une explosion
 *
 */
/**
 * @brief Permet de charger l'image associé a la bombe si aucune image n'est trouvé la bombe aura une texture noire
 *
 *
 * @param chemin chemin d'acces au sprite sheet de la bombe
 */
void charger_images_bombe(void);
void liberer_images_bombe(void);
/**
 * @brief  Place une bombe à partir de la position de l'entité j
 *
 * @param b la bombe
 * @param j l'entite qui place la bombe
 */
void placer_bombe(bombe *bom, entite j);
/**
 * @brief Verifie les etapes de vie de la bombe et retourne 1 lorsqu'elle expire.
 *
 * @param bom Bombe dont le minuteur doit etre mis a jour.
 * @return 1 si la bombe doit produire une explosion, 0 sinon.
 */
int bombe_expiree(bombe *bom);
/**
 * @brief Affiche une bombe à l'écran
 *
 * @param bombe
 */
void afficher_bombe(bombe bombe, int bonus_actif);

#endif