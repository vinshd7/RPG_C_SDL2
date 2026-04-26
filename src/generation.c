#include "generation.h"
#include "carte.h"
#include "adversaire.h"
#include "inventory.h"
#include "parametre.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void ajouterCoffre(ListeCoffres *liste, int x, int y, int itemID, Classe classe) {
    printf("DEBUG: Adresse de listeCoffres AVANT ajout: %p\n", (void *)liste);

    if (itemID < 0 || itemID >= NB_ITEMS_DISPONIBLES) {
        fprintf(stderr, "Erreur: ID d'item invalide (%d)\n", itemID);
        return;
    }
    
    initItemsDisponibles(itemsDisponibles, classe);

    Coffre *nouveauCoffre = (Coffre *)malloc(sizeof(Coffre));
    if (!nouveauCoffre) {
        fprintf(stderr, "Erreur d'allocation mémoire pour le coffre.\n");
        return;
    }

    nouveauCoffre->x = x;
    nouveauCoffre->y = y;
    nouveauCoffre->loot = itemsDisponibles[itemID];
    nouveauCoffre->suivant = liste->premier;
    liste->premier = nouveauCoffre;

    printf("DEBUG: Coffre ajouté en (%d, %d) avec loot [%s] (ID: %d)\n",
           x, y, itemsDisponibles[itemID].nom, itemID);
}

void supprimerCoffre(ListeCoffres *liste, int x, int y) {
    Coffre *courant = liste->premier;
    Coffre *precedent = NULL;

    while (courant != NULL) {
        if (courant->x == x && courant->y == y) {
            if (precedent == NULL) {
                liste->premier = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }
            free(courant);
            return;
        }
        precedent = courant;
        courant = courant->suivant;
    }
}

Coffre *trouverCoffre(ListeCoffres *liste, int x, int y) {
    Coffre *courant = liste->premier;

    while (courant != NULL) {
        if (courant->x == x && courant->y == y) {
            printf("DEBUG: Coffre trouvé en (%d, %d) contenant [%s] (ID: %d)\n",
                   x, y, courant->loot.nom, courant->loot.id);
            return courant;
        }
        courant = courant->suivant;
    }

    printf("Erreur : Aucun coffre trouvé à (%d, %d)\n", x, y);
    return NULL;
}

void genererCoffre(Joueur *joueur, ListeCoffres *liste, int x, int y, bool isBoss, int ileID, bool pnj) {
    int itemID;
    
    if (pnj) {
        itemID = 11;
    } else {
        if (isBoss) {
            
            switch (ileID) {
                case 1: itemID = 8; break;
                case 2: itemID = 9; break;
                case 3: itemID = 10; break;
                default: itemID = 8; break;
            }
        } else {
 
            float chance = (float)rand() / RAND_MAX;
            if (chance < 0.33) {
                itemID = 7;
            } else if (chance < 0.66) {
                itemID = 6;
            } else {
                
                if (ileID == 1) {
                    itemID = (rand() % 2 == 0) ? 0 : 3;
                } else if (ileID == 2) {
                    itemID = (rand() % 2 == 0) ? 1 : 4;
                } else if (ileID == 3) {
                    itemID = (rand() % 2 == 0) ? 2 : 5;
                } else {
                    itemID = 7;
                }
            }
        }
    }

    ajouterCoffre(liste, x, y, itemID, joueur->classe);
}

void interagirAvecCoffre(ListeCoffres *liste, Joueur *joueur, Carte *carte, int x, int y) {
    Coffre *coffre = trouverCoffre(liste, x, y);
    if (coffre) {
        
        int totalItems = 0;
        for (int i = 0; i < joueur->inventaire->nbItems; i++) {
            totalItems += joueur->inventaire->items[i].nombre;
        }
        if (totalItems >= joueur->inventaire->capacite){
            printf("L'inventaire est plein, impossible de récupérer l'objet.\n");
            return;
        } else {
            if (addItem(joueur, coffre->loot)) {
                printf("Objet récupéré : [%s] (ID: %d)\n", coffre->loot.nom, coffre->loot.id);
  
                supprimerCoffre(liste, x, y);
                carte->tiles[y * carte->largeur + x] = TILE_TERRE;
                printf("DEBUG: Tuile en (%d, %d) est maintenant TILE_TERRE.\n", x, y);
            }
            else {
                printf("Aucun coffre trouvé à cette position.\n");
            }
        }
    }
}
