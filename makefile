CC = gcc
CFLAGS = -std=c89 -pedantic-errors -Wall -Wextra -Werror=implicit-function-declaration -Wdeclaration-after-statement -Werror=declaration-after-statement -D_POSIX_C_SOURCE=199309L -Iinclude -Iinclude/bombe
LDLIBS = -lMLV -lSDL -lSDL_image -lSDL_ttf -lSDL_gfx -lxml2 -lglib-2.0

build/Bomberman: build/temps.o build/ressources.o build/bonus.o build/bombe.o build/explosion.o build/sauvegarde.o build/joueur.o build/partie.o build/evenements.o build/main.o build/affichage.o build/best_score.o build/pause.o build/level.o build/menu_du_jeu.o build/collisions.o build/ennemi.o build/gestion_lvl.o build/victoire_defaite.o build/hud.o
	$(CC) build/temps.o build/ressources.o build/bonus.o build/bombe.o build/explosion.o build/sauvegarde.o build/joueur.o build/partie.o build/evenements.o build/main.o build/affichage.o build/best_score.o build/pause.o build/level.o build/menu_du_jeu.o build/collisions.o build/ennemi.o build/gestion_lvl.o build/victoire_defaite.o build/hud.o -o build/Bomberman $(LDLIBS)

build/temps.o: src/temps.c | build
	$(CC) $(CFLAGS) -c src/temps.c -o build/temps.o

build/ressources.o: src/ressources.c | build
	$(CC) $(CFLAGS) -c src/ressources.c -o build/ressources.o

build/bonus.o: src/bombe/bonus.c | build
	$(CC) $(CFLAGS) -c src/bombe/bonus.c -o build/bonus.o

build/bombe.o: src/bombe/bombe.c | build
	$(CC) $(CFLAGS) -c src/bombe/bombe.c -o build/bombe.o

build/explosion.o: src/bombe/explosion.c | build
	$(CC) $(CFLAGS) -c src/bombe/explosion.c -o build/explosion.o

build/sauvegarde.o: src/sauvegarde.c | build
	$(CC) $(CFLAGS) -c src/sauvegarde.c -o build/sauvegarde.o

build/joueur.o: src/joueur.c | build
	$(CC) $(CFLAGS) -c src/joueur.c -o build/joueur.o

build/partie.o: src/partie.c | build
	$(CC) $(CFLAGS) -c src/partie.c -o build/partie.o

build/evenements.o: src/evenements.c | build
	$(CC) $(CFLAGS) -c src/evenements.c -o build/evenements.o

build/main.o: src/main.c | build
	$(CC) $(CFLAGS) -c src/main.c -o build/main.o

build/affichage.o: src/affichage.c | build
	$(CC) $(CFLAGS) -c src/affichage.c -o build/affichage.o

build/best_score.o: src/best_score.c | build
	$(CC) $(CFLAGS) -c src/best_score.c -o build/best_score.o

build/pause.o: src/pause.c | build
	$(CC) $(CFLAGS) -c src/pause.c -o build/pause.o

build/level.o: src/level.c | build
	$(CC) $(CFLAGS) -c src/level.c -o build/level.o

build/menu_du_jeu.o: src/menu_du_jeu.c | build
	$(CC) $(CFLAGS) -c src/menu_du_jeu.c -o build/menu_du_jeu.o

build/collisions.o: src/collisions.c | build
	$(CC) $(CFLAGS) -c src/collisions.c -o build/collisions.o

build/ennemi.o: src/ennemi.c | build
	$(CC) $(CFLAGS) -c src/ennemi.c -o build/ennemi.o

build/gestion_lvl.o: src/gestion_lvl.c | build
	$(CC) $(CFLAGS) -c src/gestion_lvl.c -o build/gestion_lvl.o

build/victoire_defaite.o: src/victoire_defaite.c | build
	$(CC) $(CFLAGS) -c src/victoire_defaite.c -o build/victoire_defaite.o

build/hud.o: src/hud.c | build
	$(CC) $(CFLAGS) -c src/hud.c -o build/hud.o

build:
	mkdir -p build

clean:
	rm -f build/Bomberman build/temps.o build/ressources.o build/bonus.o build/bombe.o build/explosion.o build/sauvegarde.o build/joueur.o build/partie.o build/evenements.o build/main.o build/affichage.o build/best_score.o build/pause.o build/level.o build/menu_du_jeu.o build/collisions.o build/ennemi.o build/gestion_lvl.o build/victoire_defaite.o build/hud.o

re: clean
	$(MAKE) build/Bomberman

.PHONY: clean re
