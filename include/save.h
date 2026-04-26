#ifndef SAVE_H
#define SAVE_H
#include "structure.h"
#include "carte.h"

Item* trouverItem(Inventory *inventaire, const char *nom);

bool sauvegarderJoueur(Joueur *joueur);

bool chargerJoueur(Joueur *joueur);

bool sauvegarderCarte(Carte *carte, ListeCoffres *coffres, Quete *quete, Joueur *joueur);

bool chargerCarte(Carte *carte, ListeCoffres *coffres, Quete *quete, Joueur *joueur);

#endif
