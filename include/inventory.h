#ifndef INVENTORY_H
#define INVENTORY_H

#include <stdbool.h>
#include <SDL2/SDL.h>
#include "structure.h"

#define MAX_ITEMS 20


bool addItem(Joueur *joueur, Item item);

bool removeItem(Joueur *joueur, int index);

void afficherInventaire(SDL_Renderer *renderer, const Inventory *inv, int selectedIndex, const Joueur *joueur);

void desequiperItem(Joueur *j, Item *item);

void initItemsDisponibles(Item items[], Classe classe);

int choisirItem(const Inventory *inv);

bool equiperItem(Joueur *j, Item *item);

bool afficherInventaireEtStats(SDL_Renderer *renderer, Joueur *joueur, SDL_Texture *backgroundTexture);

#endif 
