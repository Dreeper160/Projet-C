# Projet Bomberman 
## Présentation
Le but de ce projet est de créer un jeu inspré de la célèbre license Bomberman et mettre en pratique les regles de programmation structuré et de l'utilisation d'une bibliothèque externe .
Le jeu utilise la bibliothèque graphique MLV pour l'affichage.


## Features

### Fonctionalités classiques/obligatoires
- Pose de bombe avec un timer modulable en une macro.
- Propagation des explosions.
- Capacité du jeu a pouvoir se lancer en l'absence des ressources nécessaire. (Les textures sont remplacées par des formes génériques de la bibliotheque MLV ).
- Deplacement du joueur en 4 directions sur une grille.
- Menu Principal fonctionnel.
- Gestion de sauvegarde et de Chargement de partie.
- Menu pause fonctionnel.
- Animations + textures customisé.
- HUD possédant un timer le niveau actuelle.
- Gestion de génération aléatoire de niveau a parir du niveau 2.
- Implémentation d'un système de victoire et de défaite.
- Systèmes de classement pour voir les meilleurs scores.

### Fonctionalités Personnalisé

- Thème du jeu: Undertale de Toby Fox.
-  Ajout d'ennemis pour les niveau 2+
- Ajout du Bonus Trifolium a taux d'appartion modulable (par defaut 1%) qui rends le joueur invincible pendant 15 secondes et donne au joueur une bombe Dodoco qui explose dans un rayon plus large
- Ajout de SFX , de musique d'ambiance et de bonus.


## Build
Prérequis :

- Bibliothèque MLV
- Compliateur GCC compatible C89
## Compilation & nettoyage

```bash
make # pour compiler
make re # recompiler
make clean # pour nettoyer

./build/Bomberman #lancer le jeu
```
## Limites connues
- Les touches ne sont pas modifiables . 
- 


## How to play

### Gameplay Classique
Le jeu se joue de manieres relativement simple:

ZQSD : Haut-Bas-Gauche-Droite

E: placer une bombe (une bombe a la fois)

### Debug 

R: passé au niveau suivant

P : garantit le prochain drop de trèfle. Si un bonus est déjà visible ou actif, la demande reste en attente.
