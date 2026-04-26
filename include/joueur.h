#ifndef JOUEUR_H
#define JOUEUR_H

#include <stdbool.h>
#include "structure.h"


int calculerExperiencePourProchainNiveau(int niveau);

Joueur initJoueur(const char* nom, Classe classe);

bool joueurPrendDegats(Joueur *j, int degats);

void joueurGagneExperience(Joueur *j, int exp);

void joueurSeSoigne(Joueur *j, int quantite);

#endif 
