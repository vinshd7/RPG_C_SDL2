#ifndef COMBAT_H
#define COMBAT_H

#include <stdbool.h>
#include "joueur.h"
#include "adversaire.h"
#include "inventory.h"
#include "carte.h"
#include "sorts.h"
#include "states.h"
#include "structure.h"
#include <SDL2/SDL.h>

typedef enum {
    ACTION_SORT,
    ACTION_COUP,
    ACTION_MENU,
    ACTION_OBJET,
    ACTION_FUIR
} ActionCombat;

bool lancerCombat(Joueur *j, Adversaire *adv, Carte *carte, int x, int y, SDL_Renderer *renderer);

void supprimerAdversaireSurTuile(Joueur *joueur, SDL_Renderer *renderer, Carte *carte, int x, int y, Adversaire *adversaire, ListeCoffres *listeCoffres);

void appliquerCapaciteSpeciale(Adversaire *adv, Joueur *j);

#endif 
