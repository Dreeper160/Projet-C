# Projet Bomberman
## Présentation
Le but de ce projet est de créer un jeu inspiré de la célèbre licence Bomberman et de mettre en pratique les règles de programmation structurée et l'utilisation d'une bibliothèque externe.
Le jeu utilise la bibliothèque graphique MLV pour l'affichage.

## Features

### Fonctionnalités classiques/obligatoires
- Pose de bombe avec un timer modulable en une macro.
- Propagation des explosions, avec arrêt sur les murs cassables et incassables.
- Capacité du jeu à pouvoir se lancer en l'absence des ressources nécessaires. Les textures sont remplacées par des formes génériques de la bibliothèque MLV.
- Déplacement du joueur en 4 directions sur une grille.
- Menu principal fonctionnel : Jouer, Charger une partie, Meilleurs Scores, Quitter.
- Gestion de sauvegarde et de chargement de partie sur 4 slots.
- Menu pause fonctionnel.
- Animations + textures personnalisées.
- HUD possédant un timer, le niveau actuel et le score.
- Gestion de génération aléatoire de niveau à partir du niveau 2.
- Système de victoire et de défaite avec écrans d'affichage.
- Système de classement pour voir les meilleurs scores.
--- 
### Calcul du score
 50 = mur cassable détruit

 150 = ennemi tué
 

### Fonctionnalités personnalisées
- Thème du jeu : Undertale de Toby Fox.
- Ajout d'ennemis pour les niveaux 2+.
- Ajout du bonus Trifolium à taux d'apparition modulable (par défaut 1 %). Il rend le joueur invincible pendant 15 secondes et donne une bombe Dodoco qui explose dans un rayon plus large.

## Build
Prérequis :

- Bibliothèque MLV
- Compilateur GCC compatible C89

## Compilation & nettoyage

```bash
make # pour compiler
make re # recompiler
make clean # pour nettoyer

./build/Bomberman # lancer le jeu compilé par make
```

## Limites connues
- Les touches ne sont pas modifiables.
- La musique du jeu a été désactivé car leur lecture provoquait une erreur mémoire dans la chaine audio utilisé par MLV. AdressSanitizer détecte une lecture hors limites dans SDL_mixer pendant l'encodage de fichier audio. Pour eviter des crash intempestifs nous avaons préférer retirer entirement la musique.
## How to play

### Gameplay classique
Le jeu se joue de manière relativement simple :

- ZQSD : Haut-Bas-Gauche-Droite
- E : placer une bombe (une bombe à la fois)
- Échap : pause

### Debug

- R : passer au niveau suivant (niveau aléatoire).
- N : revenir au niveau 1.
- K : sauvegarder la partie dans le slot 1.
- L : charger la partie du slot 1.
- P : garantir le prochain drop de trèfle. Si un bonus est déjà visible ou actif, la demande reste en attente.
