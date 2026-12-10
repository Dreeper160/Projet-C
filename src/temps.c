#include "temps.h"


int calculer_temps_restant(time_t debut_niveau, int duree_max){
    int ecoule;
    int restant;
    ecoule = time(NULL) - debut_niveau;
    restant = duree_max - ecoule;
    if (restant < 0) restant = 0;
    return restant;
}