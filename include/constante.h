#ifndef _CONSTANTE_H_
#define _CONSTANTE_H_
/*LVL*/
#define LIGNES 15
#define COLONNES 15
#define TAILLE_CASE 45
#define NB_MAX 4
/*Nombre de boutons de message_box et sauvegarde/charger*/
#define NB_MAX_S 2   /*Message box*/
#define NB_MAX_S_C 5 /*Charger et Sauvegarde*/
/*Nombre de boutons de pause*/
#define NB_MAX_P 3
/* nombre de boutons des ecrans de victoire et de defaite */
#define NB_MAX_V_D 2
#define INTERLIGNE 30
#define LARGEUR_HUD 250
/*Joueur*/
#define VITESSE_JOUEUR 3
#define HAUTEUR_JOUEUR (TAILLE_CASE - 8)
#define LARGEUR_JOUEUR ((HAUTEUR_JOUEUR * 2) / 3) /* ratio 2/3 pour respecter les proportions des sprites */
/*Bombe et explosion*/
#define RAYON_BONUS 3
#define FRAME_TRIFOLIUM 4
#define DUREE_EFFET_TRIFOLIUM 15 /*durée du boost*/
#define TEMPS_APPARITION 5
#define TAUX_DE_DROP 1 /*equivaut a 1% */
#define RAYON_BOMBE_BASE 1
#define T_MAX 0.8 /* Temps avant explosion de la bombe */
#define FRAMES_MECHE 6
#define FRAMES_IGNITE 5
#define T_IGNITE 0.250      /* Le temps d'ignition */
#define DUREE_EXPLOSION 0.5 /** Durée d'affichage, en secondes. */
#define HAUT 0
#define BAS 1
#define GAUCHE 2
#define DROITE 3
#define FRAMES_EXPLOSION 12
/*score*/
#define SCORE_MORT_ENNEMI 150
#define SCORE_MUR_DETRUIT 50
#define DUREE_PARTIE 180
/*ressources*/
#define FONT "Ressources/fonts/ARCADECLASSIC.TTF"

#endif