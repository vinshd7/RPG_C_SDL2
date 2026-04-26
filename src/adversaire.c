#include "adversaire.h"
#include <stdio.h>
#include <string.h>

void personnaliserAdversaire(Adversaire *adv, int ileID, int modeDifficulte) {
    // la difficulté ajuste les stats des ennemis et des boss
    float facteurDifficulte;
    switch (modeDifficulte) {
        case 0:
            facteurDifficulte = 0.85;
            break;
        case 1:
            facteurDifficulte = 1.0;
            break;
        case 2:
            facteurDifficulte = 1.15;
            break;
        default:
            facteurDifficulte = 1.0;
            break;
    }
    if (adv->estBoss) {
        switch (ileID) {
            case 1:
                adv->pvMax = (int)(100 * facteurDifficulte);
                adv->attaque = (int)(15 * facteurDifficulte);
                adv->defense = (int)(5 * facteurDifficulte);
                strncpy(adv->nom, "Boss de l'ile 1", sizeof(adv->nom) - 1);
                break;
            case 2:
                adv->pvMax = (int)(150 * facteurDifficulte);
                adv->attaque = (int)(20 * facteurDifficulte);
                adv->defense = (int)(10 * facteurDifficulte);
                strncpy(adv->nom, "Boss de l'ile 2", sizeof(adv->nom) - 1);
                break;
            case 3:
                adv->pvMax = (int)(200 * facteurDifficulte);
                adv->attaque = (int)(25 * facteurDifficulte);
                adv->defense = (int)(15 * facteurDifficulte);
                strncpy(adv->nom, "Boss de l'ile 3", sizeof(adv->nom) - 1);
                break;
        }
    } else {
        switch (ileID) {
            case 1:
                adv->pvMax = (int)(50 * facteurDifficulte);
                adv->attaque = (int)(5 * facteurDifficulte);
                adv->defense = (int)(2 * facteurDifficulte);
                strncpy(adv->nom, "Sbire de l'ile 1", sizeof(adv->nom) - 1);
                break;
            case 2:
                adv->pvMax = (int)(75 * facteurDifficulte);
                adv->attaque = (int)(10 * facteurDifficulte);
                adv->defense = (int)(4 * facteurDifficulte);
                strncpy(adv->nom, "Sbire de l'ile 2", sizeof(adv->nom) - 1);
                break;
            case 3:
                adv->pvMax = (int)(100 * facteurDifficulte);
                adv->attaque = (int)(15 * facteurDifficulte);
                adv->defense = (int)(6 * facteurDifficulte);
                strncpy(adv->nom, "Sbire de l'ile 3", sizeof(adv->nom) - 1);
                break;
        }
    }
    adv->pvActuels = adv->pvMax;
}

bool adversairePrendDegats(Adversaire *adv, int degats)
{
    if (!adv) return false;

    int degatsEffectifs = degats - adv->defense / 2;
    if (degatsEffectifs < 0) degatsEffectifs = 0;

    adv->pvActuels -= degatsEffectifs;
    if (adv->pvActuels <= 0) {
        adv->pvActuels = 0;
        adv->estVaincu = true;
    }
    return !adv->estVaincu;
}

bool adversaireEstVaincu(const Adversaire *adv)
{
    return adv ? adv->estVaincu : false;
}
