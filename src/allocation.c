#include "allocation.h"
#include <stdlib.h>
#include <string.h>
#include "classes.h"

//=====================CARTE================================

Carte *allocCarte(int largeur, int hauteur) {
    Carte *c = (Carte *)malloc(sizeof(Carte));
    if (!c) return NULL;

    c->largeur = largeur;
    c->hauteur = hauteur;

    c->tiles = (TileType *)malloc(largeur * hauteur * sizeof(TileType));
    c->ile = (int *)malloc(largeur * hauteur * sizeof(int));
    c->vu = (int *)malloc(largeur * hauteur * sizeof(int));

    if (!c->tiles || !c->ile || !c->vu) {
        free(c->tiles);
        free(c->ile);
        free(c->vu);
        free(c);
        return NULL;
    }

    for (int i = 0; i < largeur * hauteur; i++) {
        c->tiles[i] = TILE_OCEAN;
        c->ile[i] = -1; // la tuile n'est pas rattaché a une ile
        c->vu[i] = 0;   // au debut tout les tuiles ne sont pas vu
    }

    return c;
}

void freeCarte(Carte *c) {
    if (!c) return;
    if (c->tiles) free(c->tiles);
    if (c->ile) free(c->ile);
    if (c->vu) free(c->vu);
    free(c);
}

//=====================INVENTAIRE================================

Inventory *allocInventaire(int capacite) {
    if (capacite <= 0) {
        fprintf(stderr, "Erreur : capacité invalide pour l'inventaire.\n");
        return NULL;
    }

    Inventory *inv = (Inventory *)malloc(sizeof(Inventory));
    if (!inv) {
        fprintf(stderr, "Erreur : échec d'allocation de mémoire pour l'inventaire.\n");
        return NULL;
    }

    inv->items = (Item *)malloc(capacite * sizeof(Item));
    if (!inv->items) {
        fprintf(stderr, "Erreur : échec d'allocation de mémoire pour les items de l'inventaire.\n");
        free(inv);
        return NULL;
    }

    inv->nbItems = 0;
    inv->capacite = capacite;
    fprintf(stderr, "Allocation de mémoire pour un inventaire avec une capacité de %d.\n", capacite);
    return inv;
}

void freeInventaire(Inventory *inv) {
    if (!inv) return;
    free(inv->items);
    free(inv);
}

//======================JOUEUR=======================

Joueur *allocJoueur(const char *nom, Classe classe) {
    Joueur *j = (Joueur *)malloc(sizeof(Joueur));
    if (!j) {
        fprintf(stderr, "Erreur : Allocation de mémoire pour le joueur échouée.\n");
        return NULL;
    }

    strncpy(j->nom, nom, sizeof(j->nom) - 1);
    j->nom[sizeof(j->nom) - 1] = '\0';


    j->classe = classe;
    j->stats = initPlayerStats(classe);
    j->pvActuels = j->stats.pvMax;
    j->manaActuel = j->stats.manaMax;
    j->experience = 0;
    j->boostAttaqueTours = 0;
    j->boostDefenseTours = 0;

    // en fct de la classe c'est soit les coups ou les sorts
    if (j->classe == CLASSE_GUERRIER) {
        for (int i = 0; i < MAX_COUPS; i++) {
            j->coupsDisponibles[i].nom[0] = '\0';
        }
        initSortsEtCoups(j);
    } else if (j->classe == CLASSE_MAGE) {
        for (int i = 0; i < MAX_SORTS; i++) {
            j->sortsDisponibles[i].nom[0] = '\0';
        }
        initSortsEtCoups(j);
    }

    j->inventaire = allocInventaire(20);
    if (!j->inventaire) {
        fprintf(stderr, "Erreur : Impossible d'allouer l'inventaire.\n");
        free(j);
        return NULL;
    }
    if (j->classe == CLASSE_MAGE) {
        for (int i = 0; i < MAX_SORTS; i++) {
            if (j->sortsDisponibles[i].nom[0] != '\0') {
                printf("Sort %d -> %s (Mana: %d)\n", i, j->sortsDisponibles[i].nom, j->sortsDisponibles[i].coutMana);
            }
        }
    } else if (j->classe == CLASSE_GUERRIER) {
        for (int i = 0; i < MAX_COUPS; i++) {
            if (j->coupsDisponibles[i].nom[0] != '\0') {
                printf("Coup %d -> %s (Énergie: %d)\n", i, j->coupsDisponibles[i].nom, j->coupsDisponibles[i].coutEnergie);
            }
        }
    }

    return j;
}

void freeJoueur(Joueur *j) {
    if (!j) return;
    printf("Libération du joueur : %s\n", j->nom);
    if (j->inventaire) {
        printf("Libération de l'inventaire.\n");
        freeInventaire(j->inventaire);
    }
    free(j);
}

//=====================ADVERSAIRE================================

Adversaire *allocAdversaire(const char *nom, int pvMax, int attaque, int defense, bool estBoss, int ileID) {
    Adversaire *adv = (Adversaire *)malloc(sizeof(Adversaire));
    if (!adv) return NULL;

    strncpy(adv->nom, nom, sizeof(adv->nom) - 1);
    adv->nom[sizeof(adv->nom) - 1] = '\0';
    adv->pvMax = pvMax;
    adv->pvActuels = pvMax;
    adv->attaque = attaque;
    adv->defense = defense;
    adv->estBoss = estBoss;
    adv->estVaincu = false;
    adv->ile = ileID;

    return adv;
}


void freeAdversaire(Adversaire *adv) {
    if (!adv) return;
    free(adv);
}

//=======================PNJ==========================

PNJ *allocPNJ(const char *nom, int x, int y, const char *dialogue) {
    PNJ *pnj = (PNJ *)malloc(sizeof(PNJ));
    if (!pnj) return NULL;

    strncpy(pnj->nom, nom, sizeof(pnj->nom) - 1);
    pnj->nom[sizeof(pnj->nom) - 1] = '\0';
    pnj->posX = x;
    pnj->posY = y;
    strncpy(pnj->dialogue, dialogue, sizeof(pnj->dialogue) - 1);
    pnj->dialogue[sizeof(pnj->dialogue) - 1] = '\0';

    return pnj;
}

void freePNJ(PNJ *pnj) {
    if (!pnj) return;
    free(pnj);
}

//===================QUETE========================

Quete *allocQuete(const char *titre, const char *description, int bossTotal, int recompenseXP) {
    Quete *q = (Quete *)malloc(sizeof(Quete));
    if (!q) return NULL;

    strncpy(q->titre, titre, sizeof(q->titre) - 1);
    q->titre[sizeof(q->titre) - 1] = '\0';
    strncpy(q->description, description, sizeof(q->description) - 1);
    q->description[sizeof(q->description) - 1] = '\0';
    q->bossCount = 0;
    q->bossTotal = bossTotal;
    q->etat = QUETE_NON_DEMARREE;
    q->recompenseXP = recompenseXP;

    return q;
}

void freeQuete(Quete *q) {
    if (!q) return;
    free(q);
}

//==================PARAMETRE============================

Parametres *allocParametres(float tauxSpawnEnnemi) {
    Parametres *p = (Parametres *)malloc(sizeof(Parametres));
    if (!p) return NULL;

    p->tauxSpawnEnnemi = tauxSpawnEnnemi;

    return p;
}

void freeParametres(Parametres *p) {
    if (!p) return;
    free(p);
}
