#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "joueur.h"
#include "classes.h"
#include "sorts.h"


int calculerExperiencePourProchainNiveau(int niveau)
{
    return 100 + (niveau - 1) * 50;
}

bool joueurPrendDegats(Joueur *j, int degats)
{
    if (!j) return false;

    int degatsReduits = degats - j->stats.defense / 2;
    if (degatsReduits < 0) {
        degatsReduits = 0;
    }

    j->pvActuels -= degatsReduits;
    if (j->pvActuels < 0) {
        j->pvActuels = 0;
    }
    
    return (j->pvActuels > 0);
}

void joueurGagneExperience(Joueur *j, int exp)
{
    if (!j) return;

    j->experience += exp;
    printf("%s gagne %d points d'expérience !\n", j->nom, exp);

   
    while (j->experience >= calculerExperiencePourProchainNiveau(j->stats.niveau))
    {
        j->experience -= calculerExperiencePourProchainNiveau(j->stats.niveau);
        j->stats.niveau++;
        j->stats.pvMax     += 5;
        j->stats.manaMax   += 5;
        j->stats.attaque   += 2;
        j->stats.defense   += 2;
        j->stats.specialClass = 1;
        j->pvActuels  = j->stats.pvMax;
        j->manaActuel = j->stats.manaMax;
        
        initSortsEtCoups(j);
        
        printf("Bravo, %s est maintenant niveau %d !\n", j->nom, j->stats.niveau);
    }
}

void joueurSeSoigne(Joueur *j, int quantite)
{
    if (!j) return;

    j->pvActuels += quantite;
    if (j->pvActuels > j->stats.pvMax) {
        j->pvActuels = j->stats.pvMax;
    }
}
