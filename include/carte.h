#ifndef CARTE_H
#define CARTE_H

#include <SDL2/SDL.h>
#include "structure.h"

void initCarte(Carte *c, const Parametres *param, Joueur *joueur, int *pnjX, int *pnjY);

int determineIsland(int x, int y, int center1X, int center1Y, int center2X, int center2Y, int center3X, int center3Y);

void afficherCarte(SDL_Renderer *renderer, const Carte *c, int joueurX, int joueurY, Classe joueurClasse);

void afficherMinimap(SDL_Renderer *renderer, Carte *carte, int joueurX, int joueurY, bool fullMap);

#endif 
