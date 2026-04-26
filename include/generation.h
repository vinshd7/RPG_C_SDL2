#ifndef GENERATION_H
#define GENERATION_H

#include "carte.h"
#include "structure.h"
#include <stdbool.h>


void ajouterCoffre(ListeCoffres *liste, int x, int y, int itemID, Classe classe);

void supprimerCoffre(ListeCoffres *liste, int x, int y);

Coffre *trouverCoffre(ListeCoffres *liste, int x, int y);

void genererCoffre(Joueur *joueur, ListeCoffres *liste, int x, int y, bool isBoss, int ileID, bool pnj);

void interagirAvecCoffre(ListeCoffres *liste, Joueur *joueur, Carte *carte, int x, int y);

#endif
