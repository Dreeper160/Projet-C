CC = gcc
CFLAGS = -std=c89 -pedantic-errors -Wall -Wextra -Werror=implicit-function-declaration -Wdeclaration-after-statement -Werror=declaration-after-statement -D_POSIX_C_SOURCE=199309L -Iinclude -Iinclude/bombe
LDLIBS = -lMLV -lSDL -lSDL_image -lSDL_ttf -lSDL_gfx -lxml2 -lglib-2.0

Bomberman: temps.o ressources.o bonus.o bombe.o explosion.o sauvegarde.o joueur.o partie.o evenements.o main.o affichage.o best_score.o pause.o level.o menu_du_jeu.o collisions.o ennemi.o gestion_lvl.o victoire_defaite.o hud.o
	$(CC) temps.o ressources.o bonus.o bombe.o explosion.o sauvegarde.o joueur.o partie.o evenements.o main.o affichage.o best_score.o pause.o level.o menu_du_jeu.o collisions.o ennemi.o gestion_lvl.o victoire_defaite.o hud.o -o Bomberman $(LDLIBS)

temps.o: src/temps.c
	$(CC) $(CFLAGS) -c src/temps.c -o temps.o

ressources.o: src/ressources.c
	$(CC) $(CFLAGS) -c src/ressources.c -o ressources.o

bonus.o: src/bombe/bonus.c
	$(CC) $(CFLAGS) -c src/bombe/bonus.c -o bonus.o

bombe.o: src/bombe/bombe.c
	$(CC) $(CFLAGS) -c src/bombe/bombe.c -o bombe.o

explosion.o: src/bombe/explosion.c
	$(CC) $(CFLAGS) -c src/bombe/explosion.c -o explosion.o

sauvegarde.o: src/sauvegarde.c
	$(CC) $(CFLAGS) -c src/sauvegarde.c -o sauvegarde.o

joueur.o: src/joueur.c
	$(CC) $(CFLAGS) -c src/joueur.c -o joueur.o

partie.o: src/partie.c
	$(CC) $(CFLAGS) -c src/partie.c -o partie.o

evenements.o: src/evenements.c
	$(CC) $(CFLAGS) -c src/evenements.c -o evenements.o

main.o: src/main.c
	$(CC) $(CFLAGS) -c src/main.c -o main.o

affichage.o: src/affichage.c
	$(CC) $(CFLAGS) -c src/affichage.c -o affichage.o

best_score.o: src/best_score.c
	$(CC) $(CFLAGS) -c src/best_score.c -o best_score.o

pause.o: src/pause.c
	$(CC) $(CFLAGS) -c src/pause.c -o pause.o

level.o: src/level.c
	$(CC) $(CFLAGS) -c src/level.c -o level.o

menu_du_jeu.o: src/menu_du_jeu.c
	$(CC) $(CFLAGS) -c src/menu_du_jeu.c -o menu_du_jeu.o

collisions.o: src/collisions.c
	$(CC) $(CFLAGS) -c src/collisions.c -o collisions.o

ennemi.o: src/ennemi.c
	$(CC) $(CFLAGS) -c src/ennemi.c -o ennemi.o

gestion_lvl.o: src/gestion_lvl.c
	$(CC) $(CFLAGS) -c src/gestion_lvl.c -o gestion_lvl.o

victoire_defaite.o: src/victoire_defaite.c
	$(CC) $(CFLAGS) -c src/victoire_defaite.c -o victoire_defaite.o

hud.o: src/hud.c
	$(CC) $(CFLAGS) -c src/hud.c -o hud.o

clean:
	rm -f Bomberman temps.o ressources.o bonus.o bombe.o explosion.o sauvegarde.o joueur.o partie.o evenements.o main.o affichage.o best_score.o pause.o level.o menu_du_jeu.o collisions.o ennemi.o gestion_lvl.o victoire_defaite.o hud.o

re: clean
	$(MAKE) Bomberman

.PHONY: clean re
