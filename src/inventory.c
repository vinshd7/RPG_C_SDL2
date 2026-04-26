#include "inventory.h"
#include "ui.h"
#include "joueur.h"
#include "structure.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <string.h>


bool addItem(Joueur *joueur, Item item) {
    if (!joueur || !joueur->inventaire)
        return false;
    
    if (item.type == ITEMTYPE_CONSOMMABLE) {
        for (int i = 0; i < joueur->inventaire->nbItems; i++) {
            if (joueur->inventaire->items[i].id == item.id) {
                joueur->inventaire->items[i].nombre += item.nombre;
                return true;
            }
        }
    }

    if (joueur->inventaire->nbItems >= joueur->inventaire->capacite) {
        printf("L'inventaire est plein!\n");
        return false;
    }

    joueur->inventaire->items[joueur->inventaire->nbItems] = item;
    joueur->inventaire->nbItems++;
    return true;
}

bool removeItem(Joueur *joueur, int index) {
    if (!joueur || !joueur->inventaire)
        return false;
    if (index < 0 || index >= joueur->inventaire->nbItems) {
        printf("Index invalide dans l'inventaire.\n");
        return false;
    }

    if (joueur->equippedSword == &joueur->inventaire->items[index] ||
        joueur->equippedArmor == &joueur->inventaire->items[index] ||
        joueur->equippedBoots == &joueur->inventaire->items[index]) {
        printf("Impossible de retirer %s : il est actuellement équipé.\n",
               joueur->inventaire->items[index].nom);
        return false;
    }

    int itemID = joueur->inventaire->items[index].id;
    if (itemID == 8 || itemID == 9 || itemID == 10) {
        printf("Impossible de retirer %s : cet objet est indispensable.\n",
               joueur->inventaire->items[index].nom);
        return false;
    }
    
    if (joueur->inventaire->items[index].type == ITEMTYPE_CONSOMMABLE &&
        joueur->inventaire->items[index].nombre > 1) {
        joueur->inventaire->items[index].nombre--;
        return true;
    }

    if (joueur->equippedSword) {
        int idx = joueur->equippedSword - joueur->inventaire->items;
        if (idx > index) {
            joueur->equippedSword = &joueur->inventaire->items[idx - 1];
        }
    }
    if (joueur->equippedArmor) {
        int idx = joueur->equippedArmor - joueur->inventaire->items;
        if (idx > index) {
            joueur->equippedArmor = &joueur->inventaire->items[idx - 1];
        }
    }
    if (joueur->equippedBoots) {
        int idx = joueur->equippedBoots - joueur->inventaire->items;
        if (idx > index) {
            joueur->equippedBoots = &joueur->inventaire->items[idx - 1];
        }
    }

    for (int j = index; j < joueur->inventaire->nbItems - 1; j++) {
        joueur->inventaire->items[j] = joueur->inventaire->items[j + 1];
    }
    joueur->inventaire->nbItems--;
    return true;
}

bool equiperItem(Joueur *j, Item *item) {
    if (!j || !item) {
        printf("ERREUR: Joueur ou item NULL dans equiperItem()\n");
        return false;
    }

    if (strlen(item->nom) == 0) {
        printf("ERREUR: L'item ID=%d a un nom vide !\n", item->id);
        return false;
    }

    if (item->type != ITEMTYPE_EQUIPEMENT) {
        printf("ERREUR: %s n'est pas un équipement !\n", item->nom);
        return false;
    }

    if (j->equippedSword == item || j->equippedArmor == item || j->equippedBoots == item) {
        printf("INFO: %s est déjà équipé, on le déséquipe.\n", item->nom);
        desequiperItem(j, item);
        return true;
    }

    switch (item->id) {
        case 0: case 1: case 2: case 11:
            if (j->equippedSword) {
                printf("INFO: Déséquipement de l'ancienne épée %s.\n", j->equippedSword->nom);
                desequiperItem(j, j->equippedSword);
            }
            j->equippedSword = item;
            j->stats.attaque += item->valeur;
            printf("%s équipe %s (ID: %d), Attaque +%d (Nouvelle Attaque = %d).\n",
                   j->nom, item->nom, item->id, item->valeur, j->stats.attaque);
            return true;

        case 3: case 4: case 5:
            if (j->equippedArmor) {
                printf("INFO: Déséquipement de l'ancien bouclier %s.\n", j->equippedArmor->nom);
                desequiperItem(j, j->equippedArmor);
            }
            j->equippedArmor = item;
            j->stats.defense += item->valeur;
            printf("%s équipe %s (ID: %d), Défense +%d (Nouvelle Défense = %d).\n",
                   j->nom, item->nom, item->id, item->valeur, j->stats.defense);
            return true;

        case 8: case 9:
            if (j->equippedBoots) {
                printf("INFO: Déséquipement des anciennes bottes %s.\n", j->equippedBoots->nom);
                desequiperItem(j, j->equippedBoots);
            }
            j->equippedBoots = item;
            j->stats.specialEffect = (item->id == 8) ? 1 : 2;
            printf("%s équipe %s (ID: %d) : Effet spécial activé (%d)!\n",
                   j->nom, item->nom, item->id, j->stats.specialEffect);
            return true;

        default:
            printf("ERREUR: %s ne peut pas être équipé !\n", item->nom);
            return false;
    }
}

void desequiperItem(Joueur *j, Item *item) {
    if (!j || !item) {
        printf("ERREUR: Joueur ou item NULL dans desequiperItem()\n");
        return;
    }

    if (strlen(item->nom) == 0) {
        printf("ERREUR: L'item ID=%d n'a pas de nom valide !\n", item->id);
        return;
    }

    switch (item->id) {
        case 0: case 1: case 2: case 11:
            if (j->equippedSword == item) {
                j->stats.attaque -= item->valeur;
                j->equippedSword = NULL;
                printf("%s a déséquipé son épée.\n", j->nom);
            } else {
                printf("ERREUR: L'item à déséquiper ne correspond pas à l'équipement actuel !\n");
            }
            break;
        case 3: case 4: case 5:
            if (j->equippedArmor == item) {
                j->stats.defense -= item->valeur;
                j->equippedArmor = NULL;
                printf("%s a déséquipé son bouclier.\n", j->nom);
            } else {
                printf("ERREUR: L'item à déséquiper ne correspond pas à l'équipement actuel !\n");
            }
            break;
        case 8: case 9:
            if (j->equippedBoots == item) {
                j->stats.specialEffect = 0;
                j->equippedBoots = NULL;
                printf("%s a déséquipé ses bottes.\n", j->nom);
            } else {
                printf("ERREUR: L'item à déséquiper ne correspond pas à l'équipement actuel !\n");
            }
            break;
        default:
            printf("ERREUR: L'item ID %d ne peut pas être déséquipé.\n", item->id);
            break;
    }
}


void initItemsDisponibles(Item items[], Classe classe) {
    strcpy(items[7].nom, "Potion de Soin");
    strcpy(items[7].description, "Restaure une partie de votre sante.");
    items[7].type = ITEMTYPE_CONSOMMABLE;
    items[7].valeur = 15;
    items[7].id = 7;
    items[7].nombre = 1;

    strcpy(items[8].nom, "Bottes de Glace");
    strcpy(items[8].description, "Change l'eau sous vos pieds en glace.");
    items[8].type = ITEMTYPE_EQUIPEMENT;
    items[8].valeur = 0;
    items[8].id = 8;
    items[8].nombre = 1;

    strcpy(items[9].nom, "Bottes de Feu");
    strcpy(items[9].description, "Vous permet de marcher sur la lave.");
    items[9].type = ITEMTYPE_EQUIPEMENT;
    items[9].valeur = 0;
    items[9].id = 9;
    items[9].nombre = 1;

    strcpy(items[10].nom, "Bible");
    strcpy(items[10].description, "Livre magique de 1166 pages sur un etrange langage");
    items[10].type = ITEMTYPE_EQUIPEMENT;
    items[10].valeur = 0;
    items[10].id = 10;
    items[10].nombre = 1;

    if (classe == CLASSE_GUERRIER) {
        strcpy(items[0].nom, "Epee nv1");
        strcpy(items[0].description, "Augmente votre attaque de 5 pts.");
        items[0].type = ITEMTYPE_EQUIPEMENT;
        items[0].valeur = 5;
        items[0].id = 0;
        items[0].nombre = 1;

        strcpy(items[1].nom, "Epee nv2");
        strcpy(items[1].description, "Augmente votre attaque de 10 pts.");
        items[1].type = ITEMTYPE_EQUIPEMENT;
        items[1].valeur = 10;
        items[1].id = 1;
        items[1].nombre = 1;

        strcpy(items[2].nom, "Epee nv3");
        strcpy(items[2].description, "Augmente votre attaque de 15 pts.");
        items[2].type = ITEMTYPE_EQUIPEMENT;
        items[2].valeur = 15;
        items[2].id = 2;
        items[2].nombre = 1;

        strcpy(items[3].nom, "Bouclier nv1");
        strcpy(items[3].description, "Augmente votre defense de 5 pts.");
        items[3].type = ITEMTYPE_EQUIPEMENT;
        items[3].valeur = 5;
        items[3].id = 3;
        items[3].nombre = 1;

        strcpy(items[4].nom, "Bouclier nv2");
        strcpy(items[4].description, "Augmente votre defense de 10 pts.");
        items[4].type = ITEMTYPE_EQUIPEMENT;
        items[4].valeur = 10;
        items[4].id = 4;
        items[4].nombre = 1;

        strcpy(items[5].nom, "Bouclier nv3");
        strcpy(items[5].description, "Augmente votre defense de 15 pts.");
        items[5].type = ITEMTYPE_EQUIPEMENT;
        items[5].valeur = 15;
        items[5].id = 5;
        items[5].nombre = 1;

        strcpy(items[6].nom, "Potion d'Energie");
        strcpy(items[6].description, "Restaure une partie de votre energie.");
        items[6].type = ITEMTYPE_CONSOMMABLE;
        items[6].valeur = 15;
        items[6].id = 6;
        items[6].nombre = 1;
        
        strcpy(items[11].nom, "Epee rouillee");
        strcpy(items[11].description, "C'est mieux que rien");
        items[11].type = ITEMTYPE_EQUIPEMENT;
        items[11].valeur = 2;
        items[11].id = 11;
        items[11].nombre = 1;
        
    } else if (classe == CLASSE_MAGE) {
        strcpy(items[0].nom, "Baguette nv1");
        strcpy(items[0].description, "Augmente votre attaque de 5 degats.");
        items[0].type = ITEMTYPE_EQUIPEMENT;
        items[0].valeur = 5;
        items[0].id = 0;
        items[0].nombre = 1;

        strcpy(items[1].nom, "Baguette nv2");
        strcpy(items[1].description, "Augmente votre attaque de 10 degats.");
        items[1].type = ITEMTYPE_EQUIPEMENT;
        items[1].valeur = 10;
        items[1].id = 1;
        items[1].nombre = 1;

        strcpy(items[2].nom, "Baguette nv3");
        strcpy(items[2].description, "Augmente votre attaque de 15 degats.");
        items[2].type = ITEMTYPE_EQUIPEMENT;
        items[2].valeur = 15;
        items[2].id = 2;
        items[2].nombre = 1;

        strcpy(items[3].nom, "Champ de Force nv1");
        strcpy(items[3].description, "Augmente votre defense de 5 pts.");
        items[3].type = ITEMTYPE_EQUIPEMENT;
        items[3].valeur = 5;
        items[3].id = 3;
        items[3].nombre = 1;

        strcpy(items[4].nom, "Champ de Force nv2");
        strcpy(items[4].description, "Augmente votre defense de 10 pts.");
        items[4].type = ITEMTYPE_EQUIPEMENT;
        items[4].valeur = 10;
        items[4].id = 4;
        items[4].nombre = 1;

        strcpy(items[5].nom, "Champ de Force nv3");
        strcpy(items[5].description, "Augmente votre defense de 15 pts.");
        items[5].type = ITEMTYPE_EQUIPEMENT;
        items[5].valeur = 15;
        items[5].id = 5;
        items[5].nombre = 1;

        strcpy(items[6].nom, "Potion de Mana");
        strcpy(items[6].description, "Restaure une partie de votre mana.");
        items[6].type = ITEMTYPE_CONSOMMABLE;
        items[6].valeur = 20;
        items[6].id = 6;
        items[6].nombre = 1;
        
        strcpy(items[11].nom, "Baguette abimee");
        strcpy(items[11].description, "C'est mieux que rien");
        items[11].type = ITEMTYPE_EQUIPEMENT;
        items[11].valeur = 2;
        items[11].id = 11;
        items[11].nombre = 1;
    }
}

bool afficherInventaireEtStats(SDL_Renderer *renderer, Joueur *joueur, SDL_Texture *backgroundTexture) {
    if (!renderer || !joueur || !joueur->inventaire)
        return false;

    int selectedIndex = 0;
    bool inInventory = true;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // Zones d'affichage
    SDL_Rect inventoryBubble = {30, 30, 740, 540};
    SDL_Rect infoBubble= {50, 450, 700, 50};

    while (inInventory) {
        if (backgroundTexture) {
            SDL_RenderCopy(renderer, backgroundTexture, NULL, NULL);
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
        SDL_RenderFillRect(renderer, &inventoryBubble);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &inventoryBubble);

        int totalItems = 0;
        for (int i = 0; i < joueur->inventaire->nbItems; i++) {
            totalItems += joueur->inventaire->items[i].nombre;
        }
        int startX = 50, startY = 50, spacing = 30;
        for (int i = 0; i < joueur->inventaire->nbItems; i++) {
            char message[256];
            if (joueur->inventaire->items[i].type == ITEMTYPE_CONSOMMABLE) {
                snprintf(message, sizeof(message), "%d. %s x%d",
                         i + 1,
                         joueur->inventaire->items[i].nom,
                         joueur->inventaire->items[i].nombre);
            } else {
                snprintf(message, sizeof(message), "%d. %s",
                         i + 1,
                         joueur->inventaire->items[i].nom);
            }

            if (joueur->equippedSword == &joueur->inventaire->items[i] ||
                joueur->equippedArmor == &joueur->inventaire->items[i] ||
                joueur->equippedBoots == &joueur->inventaire->items[i]) {
                strncat(message, " <equipe>", sizeof(message) - strlen(message) - 1);
            }

            if (i == selectedIndex) {
                SDL_SetRenderDrawColor(renderer, 204, 204, 0, 255);
                SDL_Rect highlightRect = { startX - 10, startY + i * spacing - 5, 400, 25 };
                SDL_RenderFillRect(renderer, &highlightRect);
            }
            uiAfficherMessage(renderer, message, startX, startY + i * spacing);
        }

        char capaciteMessage[256];
        snprintf(capaciteMessage, sizeof(capaciteMessage), "Capacite : %d / %d", totalItems, joueur->inventaire->capacite);
        uiAfficherMessage(renderer, capaciteMessage, startX, startY + (joueur->inventaire->nbItems + 1) * spacing);

        int statsX = 600, statsY = 50;
        char statsMessage[256];
        snprintf(statsMessage, sizeof(statsMessage), "Statistiques :");
        uiAfficherMessage(renderer, statsMessage, statsX, statsY);
        snprintf(statsMessage, sizeof(statsMessage), "  Niveau : %d", joueur->stats.niveau);
        uiAfficherMessage(renderer, statsMessage, statsX, statsY + 30);
        snprintf(statsMessage, sizeof(statsMessage), "  PV : %d/%d", joueur->pvActuels, joueur->stats.pvMax);
        uiAfficherMessage(renderer, statsMessage, statsX, statsY + 60);
        snprintf(statsMessage, sizeof(statsMessage), "  Exp : %d/%d", joueur->experience, 100 + (joueur->stats.niveau - 1) * 50);
        uiAfficherMessage(renderer, statsMessage, statsX, statsY + 90);
        if (joueur->classe == CLASSE_MAGE) {
            snprintf(statsMessage, sizeof(statsMessage), "  Mana : %d/%d", joueur->manaActuel, joueur->stats.manaMax);
        } else {
            snprintf(statsMessage, sizeof(statsMessage), "  Energie : %d/%d", joueur->manaActuel, joueur->stats.manaMax);
        }
        uiAfficherMessage(renderer, statsMessage, statsX, statsY + 120);
        snprintf(statsMessage, sizeof(statsMessage), "  Attaque : %d", joueur->stats.attaque);
        uiAfficherMessage(renderer, statsMessage, statsX, statsY + 150);
        snprintf(statsMessage, sizeof(statsMessage), "  Defense : %d", joueur->stats.defense);
        uiAfficherMessage(renderer, statsMessage, statsX, statsY + 180);
        
        if(joueur->stats.specialClass == 1){
            snprintf(statsMessage, sizeof(statsMessage), "  Special : Actif");
        } else {
            snprintf(statsMessage, sizeof(statsMessage), "  Special : Inactif");
        }
        uiAfficherMessage(renderer, statsMessage, statsX, statsY + 210);
        
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
        SDL_RenderFillRect(renderer, &infoBubble);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &infoBubble);
        
        if (joueur->inventaire->nbItems > 0) {
            Item *selectedItem = &joueur->inventaire->items[selectedIndex];
            char infoMessage[256];
            
            snprintf(infoMessage, sizeof(infoMessage), "%s : %s", selectedItem->nom, selectedItem->description);
            uiAfficherMessage(renderer, infoMessage, infoBubble.x + 10, infoBubble.y + 10);
        } else {
            uiAfficherMessage(renderer, "Inventaire vide.", infoBubble.x + 10, infoBubble.y + 10);
        }
        uiAfficherMessage(renderer, "E pour utiliser/equiper         |         R pour retirer         |         I pour quitter", 55, 500);

        SDL_RenderPresent(renderer);

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                return false;
            else if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_UP:
                        if (joueur->inventaire->nbItems > 0 && selectedIndex > 0)
                            selectedIndex--;
                        break;
                    case SDLK_DOWN:
                        if (joueur->inventaire->nbItems > 0 && selectedIndex < joueur->inventaire->nbItems - 1)
                            selectedIndex++;
                        break;
                    case SDLK_e: {
                        if (joueur->inventaire->nbItems > 0) {
                            Item *selectedItem = &joueur->inventaire->items[selectedIndex];
                            if (selectedItem->type == ITEMTYPE_CONSOMMABLE) {
                                if (selectedItem->id == 7)
                                    joueurSeSoigne(joueur, selectedItem->valeur);
                                else if (selectedItem->id == 6) {
                                    joueur->manaActuel += selectedItem->valeur;
                                    if (joueur->manaActuel > joueur->stats.manaMax)
                                        joueur->manaActuel = joueur->stats.manaMax;
                                }
                                removeItem(joueur, selectedIndex);
                                if (joueur->inventaire->nbItems == 0)
                                    selectedIndex = 0;
                                else if (selectedIndex >= joueur->inventaire->nbItems)
                                    selectedIndex = joueur->inventaire->nbItems - 1;
                            } else if (selectedItem->type == ITEMTYPE_EQUIPEMENT)
                                equiperItem(joueur, selectedItem);
                        }
                        break;
                    }
                    case SDLK_r:
                        if (joueur->inventaire->nbItems > 0) {
                            removeItem(joueur, selectedIndex);
                            if (joueur->inventaire->nbItems == 0)
                                selectedIndex = 0;
                            else if (selectedIndex >= joueur->inventaire->nbItems)
                                selectedIndex = joueur->inventaire->nbItems - 1;
                        }
                        break;
                    case SDLK_i:
                        inInventory = false;
                        break;
                    default:
                        break;
                }
            }
        }
        SDL_Delay(16);
    }
    return false;
}
