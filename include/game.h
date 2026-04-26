#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include "states.h"
#include "carte.h"
#include "combat.h"
#include "quete.h"
#include "structure.h"
#include <SDL2/SDL.h>


void déplacerJoueur(Joueur *joueur, Carte *carte, int deltaX, int deltaY);

bool initGame(void);

void runGameLoop(SDL_Renderer *renderer);

void cleanupGame(void);

#endif 
