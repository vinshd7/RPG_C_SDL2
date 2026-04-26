#include <stdio.h>
#include "classes.h"

PlayerStats initPlayerStats(Classe classe)
{
    PlayerStats stats = {0};
    stats.niveau = 1;
    stats.specialEffect = 0;
    stats.specialClass = 1;

    switch(classe)
    {
        case CLASSE_GUERRIER:
            stats.className = "Guerrier";
            stats.attaque   = 7;
            stats.defense   = 8;
            stats.pvMax     = 45;
            stats.manaMax   = 50;
            break;

        case CLASSE_MAGE:
            stats.className = "Mage";
            stats.attaque   = 6;
            stats.defense   = 4;
            stats.pvMax     = 30;
            stats.manaMax   = 50;
            break;


        default:
            stats.className = "Inconnu";
            stats.attaque   = 5;
            stats.defense   = 5;
            stats.pvMax     = 30;
            stats.manaMax   = 0;
            break;
    }

    return stats;
}
