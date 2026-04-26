#ifndef QUETE_H
#define QUETE_H

#include <stdbool.h>
#include "carte.h"
#include "structure.h"

extern Quete queteActuelle;
extern Joueur *joueurActuel;

void lancerQuete(Quete *q);

void terminerQuete(Joueur *j, Quete *q);

void afficherQuete(SDL_Renderer *renderer, Quete *q);

void verifierQueteBoss(SDL_Renderer *renderer, Quete *q, Joueur *joueurActuel);

void nouvelleQuete(Quete *q);

#endif 
