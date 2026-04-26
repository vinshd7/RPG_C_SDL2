#ifndef MENU_H
#define MENU_H

#include "states.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

GameState afficherMenuPrincipal(SDL_Renderer *renderer);

GameState afficherSousMenuNouvellePartie(SDL_Renderer *renderer);

#endif
