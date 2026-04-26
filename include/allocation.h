#ifndef ALLOCATION_H
#define ALLOCATION_H


#include "structure.h"

#include "adversaire.h"
#include "pnj.h"
#include "quete.h"
#include "sorts.h"
#include "parametre.h"

Carte *allocCarte(int largeur, int hauteur);
void freeCarte(Carte *c);

Joueur *allocJoueur(const char *nom, Classe classe);
void freeJoueur(Joueur *j);

Inventory *allocInventaire(int capacite);
void freeInventaire(Inventory *inv);

Adversaire *allocAdversaire(const char *nom, int pvMax, int attaque, int defense, bool estBoss, int ileID);
void freeAdversaire(Adversaire *adv);

PNJ *allocPNJ(const char *nom, int x, int y, const char *dialogue);
void freePNJ(PNJ *pnj);

Quete *allocQuete(const char *titre, const char *description, int bossTotal, int recompenseXP);
void freeQuete(Quete *q);

Parametres *allocParametres(float tauxSpawnEnnemi);
void freeParametres(Parametres *p);

#endif
