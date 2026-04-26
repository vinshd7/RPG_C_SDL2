#ifndef ADVERSAIRE_H
#define ADVERSAIRE_H

#include <stdbool.h>
#include <structure.h>

void personnaliserAdversaire(Adversaire *adv, int ileID, int modeDifficulte);

bool adversairePrendDegats(Adversaire *adv, int degats);

bool adversaireEstVaincu(const Adversaire *adv);

#endif 
