#ifndef SORTS_H
#define SORTS_H

#include "structure.h"


void initSortsEtCoups(Joueur *joueur);


bool executerSort(Joueur *joueur, Adversaire *adversaire, Sort *sort, bool *advParalyse, int *advEnflammeTours);

bool executerCoup(Joueur *joueur, Adversaire *adversaire, Coup *coup, bool *advParalyse);

#endif 
