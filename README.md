# Projet Bomberman
## Présentation
Le but de ce projet est de créer un jeu inspiré de la célèbre licence Bomberman, tout en mettant en pratique les règles de programmation structurée et en utilisant une bibliothèque externe.
Le jeu utilise la bibliothèque graphique MLV pour l'affichage.

## Fonctionnalités

### Fonctionnalités classiques/obligatoires
- Pose de bombes avec un minuteur configurable à l'aide d'une macro.
- Propagation des explosions, avec arrêt sur les murs incassables.
- Le jeu peut se lancer même en l'absence des ressources nécessaires. Les textures sont alors remplacées par des formes génériques de la bibliothèque MLV.
- Déplacement du joueur dans les quatre directions sur une grille.
- Menu principal fonctionnel : Jouer, Charger une partie, Meilleurs Scores, Quitter.
- Sauvegarde et chargement de parties sur quatre emplacements.
- Menu de pause fonctionnel.
- Animations et textures personnalisées.
- Interface (HUD) affichant un chronomètre, le niveau actuel et le score.
- Génération aléatoire des niveaux à partir du niveau 2.
- Écrans de victoire et de défaite.
- Classement des meilleurs scores.
- Les sauvegardes sont stockées dans `saves/sauvegardeX.txt` (X allant de 1 à 4). Une confirmation est demandée avant l'écrasement d'une sauvegarde.

### Calcul du score
- 50 points : destruction d'un mur cassable.
- 150 points : élimination d'un ennemi.
- Score final : score + 10 × temps restant (en cas de victoire).

### Fonctionnalités personnalisées
- Thème du jeu : Undertale de Toby Fox.
- Ajout d'ennemis à partir du niveau 2.
- Le bonus Trifolium, dont le taux d'apparition est configurable (1 % par défaut), rend le joueur invincible pendant 15 secondes et lui octroie une bombe Dodoco. Celle-ci explose dans un rayon plus large et peut traverser les murs.

## Compilation
Prérequis :

- Bibliothèque MLV
- Compilateur GCC compatible avec la norme C89

## Compilation et nettoyage

```bash
make # pour compiler
make re # recompiler
make clean # pour nettoyer

./build/Bomberman # lancer le jeu
```

## Limites connues
- Les touches ne sont pas modifiables.
- La musique du jeu a été désactivée, car sa lecture provoquait une erreur mémoire dans la chaîne audio utilisée par MLV. AddressSanitizer détectait une lecture hors limites dans SDL_mixer. Pour éviter les plantages intempestifs, la musique a été entièrement supprimée.

## Comment jouer

### Commandes de jeu
Commandes :

- Z, Q, S, D ou les flèches directionnelles : déplacer le joueur vers le haut, le bas, la gauche ou la droite.
- E : placer une bombe (une bombe à la fois).
- Échap : mettre le jeu en pause.

### Débogage

- R : passer au niveau suivant (généré aléatoirement).
## Sources

- Bombe :
    - Bombe Normal
        - ![Bombe Normal](Ressources/bomb/bombe_normal-Sheet.png)
        - Dessiné par Damessonou KOMBATE sur Aseprite
    - Bombe Ignite
        - ![Bombe Ignite](Ressources/bomb/bombe_normal_ignite-Sheet.png)
        - Dessiné par Damessonou KOMBATE sur Aseprite
    - Bombe Dodoco
        - ![Bombe Dodoco](Ressources/bomb/Bombe2-Sheet.png)
        - Dessiné par Damessonou KOMBATE sur Aseprite
    - Bonus
        -![Bonus](Ressources/bomb/Trifolium-Sheet.png)
        - Dessiné par Damessonou KOMBATE sur Aseprite
    - Explosion
        - ![Explosion](Ressources/bomb/Explosion-Sheet.png)
        - Dessiné par Damessonou KOMBATE sur Aseprite

- Images de la carte :
    - `Ressources/Map/undertale_soil_ruins.png` — trouvée via Google Images.
    - `Ressources/Map/undertale_soil_snowdin.png` — trouvée via Google Images.
    - `Ressources/Map/undertale_soil_waterfall.png` — trouvée via Google Images.
    - `Ressources/Map/undertale_wall_ruins.png` — trouvée via Google Images.
    - `Ressources/Map/undertale_wall_snowdin.png` — trouvée via Google Images.
    - `Ressources/Map/undertale_wall_waterfall.png` — trouvée via Google Images.
    - `Ressources/Map/undertale_wall_ind_ruins.png` — trouvée via Google Images.
    - `Ressources/Map/undertale_wall_ind_snowdin.png` — trouvée via Google Images.
    - `Ressources/Map/undertale_wall_ind_waterfall.png` — trouvée via Google Images.
    - Fond du menu principal (`Ressources/30CF3D99-A218-4D1E-A230-D27B0C4E1571.jpg`) — trouvé via Google Images.

- Frisk (`Ressources/frisk_mlv.png`) : 
    - [source — The Spriters Resource](https://www.spriters-resource.com/pc_computer/undertale/).
- Police d'écriture ArcadeClassic (`Ressources/fonts/ARCADECLASSIC.TTF`) :
    - [Source : 1001 Fonts](https://www.1001fonts.com/arcadeclassic-font.html)

- Ennemis :
    - Papyrus
        - ![Papyrus](Ressources/Ennemis/undertale_papyrus.png)
        - Image générée par intelligence artificielle.
    - Napstablook
        - ![Napstablook](Ressources/Ennemis/undertale_napstablook.png)
        - Image générée par intelligence artificielle.
    - Undyne
        - ![Undyne](Ressources/Ennemis/undertale_undyne.png)
        - Image générée par intelligence artificielle.
