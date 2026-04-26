#include "sorts.h"
#include "joueur.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

void initSortsEtCoups(Joueur *joueur)
{
    if (!joueur) return;
    
    printf("DEBUG: Initialisation des capacités pour %s (Niveau %d, Classe %d)\n", joueur->nom, joueur->stats.niveau, joueur->classe);

    for (int i = 0; i < MAX_SORTS; i++) {

        joueur->sortsDisponibles[i].nom[0] = '\0';
        joueur->sortsDisponibles[i].description[0] = '\0';
        joueur->sortsDisponibles[i].degats = 0;
        joueur->sortsDisponibles[i].coutMana = 0;
        joueur->sortsDisponibles[i].niveauDebloque = 0;
    }
    for (int i = 0; i < MAX_COUPS; i++) {
        joueur->coupsDisponibles[i].nom[0] = '\0';
        joueur->coupsDisponibles[i].description[0] = '\0';
        joueur->coupsDisponibles[i].degats = 0;
        joueur->coupsDisponibles[i].coutEnergie = 0;
        joueur->coupsDisponibles[i].niveauDebloque = 0;
    }
    if (joueur->classe == CLASSE_GUERRIER) {
        if (joueur->stats.niveau >= 1) {
            joueur->coupsDisponibles[0] = (Coup){
                "Coup Rapide",
                "Une attaque rapide infligeant des degats moderes.",
                12, 0, 1
            };
            printf("DEBUG: Coup débloqué -> Coup Rapide (Guerrier)\n");
        }
        if (joueur->stats.niveau >= 2) {
            joueur->coupsDisponibles[1] = (Coup){
                "Coup Puissant",
                "Une attaque plus lente mais qui inflige de lourds degats.",
                17, 10, 2
            };
            printf("DEBUG: Coup débloqué -> Coup Puissant (Guerrier)\n");
        }
        if (joueur->stats.niveau >= 3) {
            joueur->coupsDisponibles[2] = (Coup){
                "Coup Critique",
                "Attaque avec 50% de chances d'infliger le double des degats.",
                20, 12, 3
            };
            printf("DEBUG: Coup débloqué -> Coup Critique (Guerrier)\n");
        }
        if (joueur->stats.niveau >= 4) {
            joueur->coupsDisponibles[3] = (Coup){
                "Charge Lourde ",
                "Une charge qui etourdit l'adversaire et inflige des degats moderes.",
                25, 15, 4
            };
            printf("DEBUG: Coup débloqué -> Coup Brise-Armure (Guerrier)\n");
        }
    }
    else if (joueur->classe == CLASSE_MAGE) {
        if (joueur->stats.niveau >= 1) {
            joueur->sortsDisponibles[0] = (Sort){
                "Boule de Feu",
                "Projette une boule de feu qui inflige des degats de brulure.",
                10, 0, 1
            };
            printf("DEBUG: Sort débloqué -> Boule de Feu (Mage)\n");
        }
        if (joueur->stats.niveau >= 2) {
            joueur->sortsDisponibles[1] = (Sort){
                "Lame Arcanique",
                "Frappe l'ennemi avec une lame de mana, une partie de sa défense est ignorée.",
                17, 8, 2
            };
            printf("DEBUG: Sort débloqué -> Lame Arcanique (Mage)\n");
        }
        if (joueur->stats.niveau >= 3) {
            joueur->sortsDisponibles[2] = (Sort){
                "Eclair",
                "Frappe l'ennemi avec une decharge electrique, peut etourdir.",
                30, 12, 3
            };
            printf("DEBUG: Sort débloqué -> Éclair (Mage)\n");
        }
        if (joueur->stats.niveau >= 4) {
            joueur->sortsDisponibles[3] = (Sort){
                "Tempete de Mana",
                "Cree une tempete magique qui inflige des degats sur 3 tours.",
                40, 20, 4
            };
            printf("DEBUG: Sort débloqué -> Tempête de Mana (Mage)\n");
        }
    }
}


bool executerSort(Joueur *joueur, Adversaire *adversaire, Sort *sort, bool *advParalyse, int *advEnflammeTours) {
    if (!joueur || !adversaire || !sort) return false;
    
    int bonusStats = joueur->stats.attaque / 5;
    int degatsReels;

    if (joueur->stats.niveau < sort->niveauDebloque) {
        printf("Sort %s non débloqué ! Requis : Niveau %d\n", sort->nom, sort->niveauDebloque);
        return false;
    }

    if (joueur->manaActuel < sort->coutMana) {
        printf("Pas assez de mana pour utiliser %s.\n", sort->nom);
        return false;
    }

    joueur->manaActuel -= sort->coutMana;
    printf("%s utilise %s !\n", joueur->nom, sort->nom);


    degatsReels = (sort->degats + bonusStats) - (adversaire->defense / 2);
    if (degatsReels < 0) degatsReels = 0;

    if (strcmp(sort->nom, "Lame Arcanique") == 0) {
        adversaire->pvActuels -= degatsReels;
        if (adversaire->pvActuels < 0) {
            adversaire->pvActuels = 0;
            adversaire->estVaincu = true;
        }

        *advParalyse = true;
        printf("%s est paralysé et subit %d dégâts !\n", adversaire->nom, degatsReels);
    }
    else if (strcmp(sort->nom, "Boule de Feu") == 0) {
        adversaire->pvActuels -= degatsReels;
        if (adversaire->pvActuels < 0) {
            adversaire->pvActuels = 0;
            adversaire->estVaincu = true;
        }

        printf("%s subit %d dégâts de feu !\n", adversaire->nom, degatsReels);
    }
    else if (strcmp(sort->nom, "Eclair") == 0) {
        adversaire->pvActuels -= degatsReels;
        if (adversaire->pvActuels < 0) {
            adversaire->pvActuels = 0;
            adversaire->estVaincu = true;
        }
        printf("%s subit %d dégâts électriques !\n", adversaire->nom, degatsReels);
        if (rand() % 100 < 20) {
            *advParalyse = true;
            printf("%s est paralysé !\n", adversaire->nom);
        }
    }
    else if (strcmp(sort->nom, "Tempete de Mana") == 0) {
        adversaire->pvActuels -= degatsReels / 3;
        *advEnflammeTours = 3;
        if (adversaire->pvActuels < 0) {
            adversaire->pvActuels = 0;
            adversaire->estVaincu = true;
        }

        printf("%s subira %d dégâts par tour pendant 3 tours !\n", adversaire->nom, degatsReels / 3);
    }

    return true;
}

bool executerCoup(Joueur *joueur, Adversaire *adversaire, Coup *coup, bool *advParalyse) {
    if (!joueur || !adversaire || !coup) return false;
    
    int bonusStats = joueur->stats.attaque / 5;
    int degatsReels;

    if (joueur->stats.niveau < coup->niveauDebloque) {
        printf("Coup %s non débloqué ! Requis : Niveau %d\n", coup->nom, coup->niveauDebloque);
        return false;
    }

    if (joueur->manaActuel < coup->coutEnergie) {
        printf("Pas assez d'énergie pour utiliser %s.\n", coup->nom);
        return false;
    }

    joueur->manaActuel -= coup->coutEnergie;
    printf("%s utilise %s !\n", joueur->nom, coup->nom);
    
    degatsReels = (coup->degats + bonusStats) - (adversaire->defense / 2);
    if (degatsReels < 0) degatsReels = 0;

    if (strcmp(coup->nom, "Coup Rapide") == 0) {
        adversaire->pvActuels -= degatsReels;
        if (adversaire->pvActuels < 0) {
            adversaire->pvActuels = 0;
            adversaire->estVaincu = true;
        }

        printf("%s subit %d dégâts rapides !\n", adversaire->nom, degatsReels);
    }
    else if (strcmp(coup->nom, "Coup Puissant") == 0) {
        adversaire->pvActuels -= degatsReels;
        if (adversaire->pvActuels < 0) {
            adversaire->pvActuels = 0;
            adversaire->estVaincu = true;
        }

        printf("%s subit %d dégâts massifs !\n", adversaire->nom, degatsReels);
    }
    else if (strcmp(coup->nom, "Coup Critique") == 0) {
        if (rand() % 100 < 50) {
            adversaire->pvActuels -= (degatsReels * 1.5);
            if (adversaire->pvActuels < 0) {
                adversaire->pvActuels = 0;
                adversaire->estVaincu = true;
            }
            printf("Coup critique ! %s subit %d dégâts !\n", adversaire->nom, degatsReels * 2);
        } else {
            adversaire->pvActuels -= degatsReels;
            printf("%s subit %d dégâts.\n", adversaire->nom, degatsReels);
        }
    }
    else if (strcmp(coup->nom, "Charge Lourde") == 0) {
        adversaire->pvActuels -= degatsReels;
        if (adversaire->pvActuels < 0) {
            adversaire->pvActuels = 0;
            adversaire->estVaincu = true;
        }
        printf("%s subit %d dégâts de charge !\n", adversaire->nom, degatsReels);
        if (rand() % 100 < 30) {
            *advParalyse = true;
            printf("%s est étourdi !\n", adversaire->nom);
        }
    }

    return true;
}

