#include "ui.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <string.h>
#include "textures.h"

#define COMBAT_LOG_LINES 4
static char combatLog[COMBAT_LOG_LINES][256];
static int combatLogCount = 0;

void combatLogClear(void) {
    combatLogCount = 0;
    for (int i = 0; i < COMBAT_LOG_LINES; i++) combatLog[i][0] = '\0';
}

void combatLogPush(const char *msg) {
    if (!msg) return;
    if (combatLogCount < COMBAT_LOG_LINES) {
        snprintf(combatLog[combatLogCount], sizeof(combatLog[0]), "%s", msg);
        combatLogCount++;
    } else {
        for (int i = 0; i < COMBAT_LOG_LINES - 1; i++) {
            snprintf(combatLog[i], sizeof(combatLog[0]), "%s", combatLog[i + 1]);
        }
        snprintf(combatLog[COMBAT_LOG_LINES - 1], sizeof(combatLog[0]), "%s", msg);
    }
}

void afficherBarreDeVie(SDL_Renderer *renderer, const Joueur *j, int x, int y) {
    if (!renderer || !j) return;

    int barWidth = 150;
    int barHeight = 15;

    float ratio = (float)j->pvActuels / (float)j->stats.pvMax;
    int filledWidth = (int)(ratio * barWidth);

    SDL_Color bgColor = {255, 0, 0, 255};
    SDL_Color fgColor = {0, 255, 0, 255};

    SDL_Rect bgRect = {x, y, barWidth, barHeight};
    SDL_SetRenderDrawColor(renderer, bgColor.r, bgColor.g, bgColor.b, bgColor.a);
    SDL_RenderFillRect(renderer, &bgRect);

    SDL_Rect fgRect = {x, y, filledWidth, barHeight};
    SDL_SetRenderDrawColor(renderer, fgColor.r, fgColor.g, fgColor.b, fgColor.a);
    SDL_RenderFillRect(renderer, &fgRect);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &bgRect);
}

void afficherBarreVieMana(SDL_Renderer *renderer, const Joueur *j, int x, int y) {
    if (!renderer || !j) return;

    afficherBarreDeVie(renderer, j, x, y);

    if (j->stats.manaMax > 0) {
        int barWidth = 150;
        int barHeight = 15;
        int manaY = y + barHeight + 10;

        float ratioMana = (float)j->manaActuel / (float)j->stats.manaMax;
        int filledManaWidth = (int)(ratioMana * barWidth);

        SDL_Color bgColor = {0, 0, 255, 255};
        SDL_Color fgColor = {0, 255, 255, 255};

        SDL_Rect bgRect = {x, manaY, barWidth, barHeight};
        SDL_SetRenderDrawColor(renderer, bgColor.r, bgColor.g, bgColor.b, bgColor.a);
        SDL_RenderFillRect(renderer, &bgRect);

        SDL_Rect fgRect = {x, manaY, filledManaWidth, barHeight};
        SDL_SetRenderDrawColor(renderer, fgColor.r, fgColor.g, fgColor.b, fgColor.a);
        SDL_RenderFillRect(renderer, &fgRect);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &bgRect);
    }
}

void uiAfficherMessage(SDL_Renderer *renderer, const char* message, int x, int y) {
    if (!renderer || !message) return;

    TTF_Font *font = TTF_OpenFont("assets/fonts/arial.ttf", 24);
    if (!font) {
        fprintf(stderr, "Erreur lors du chargement de la police : %s\n", TTF_GetError());
        return;
    }
    SDL_Color textColor = {255, 255, 255, 255};

    SDL_Surface *textSurface = TTF_RenderText_Solid(font, message, textColor);
    if (!textSurface) {
        fprintf(stderr, "Erreur lors de la creation de la surface de texte : %s\n", TTF_GetError());
        TTF_CloseFont(font);
        return;
    }

    SDL_Texture *textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    if (!textTexture) {
        fprintf(stderr, "Erreur lors de la creation de la texture de texte : %s\n", SDL_GetError());
        SDL_FreeSurface(textSurface);
        TTF_CloseFont(font);
        return;
    }

    int textWidth = textSurface->w;
    int textHeight = textSurface->h;

    SDL_Rect destRect = {x, y, textWidth, textHeight};

    SDL_RenderCopy(renderer, textTexture, NULL, &destRect);

    SDL_FreeSurface(textSurface);
    SDL_DestroyTexture(textTexture);
    TTF_CloseFont(font);
}

void afficherInterfaceCoffre(SDL_Renderer *renderer, Coffre *coffre) {
    if (!renderer || !coffre) return;

    int dialogueX = 100;
    int dialogueY = 400;
    int dialogueW = 600;
    int dialogueH = 190;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
    SDL_Rect bubbleRect = { dialogueX, dialogueY, dialogueW, dialogueH };
    SDL_RenderFillRect(renderer, &bubbleRect);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &bubbleRect);

    uiAfficherMessage(renderer, "Coffre Trouve !", dialogueX + 10, dialogueY + 10);

    char line1[256];
    snprintf(line1, sizeof(line1), "Contenu : %s", itemsDisponibles[coffre->loot.id].nom);
    uiAfficherMessage(renderer, line1, dialogueX + 10, dialogueY + 40);

    uiAfficherMessage(renderer, itemsDisponibles[coffre->loot.id].description, dialogueX + 10, dialogueY + 70);

    uiAfficherMessage(renderer, "Appuyez sur E pour recuperer l'objet", dialogueX + 10, dialogueY + 100);
    uiAfficherMessage(renderer, "Appuyez sur I pour quitter", dialogueX + 10, dialogueY + 130);

    SDL_RenderPresent(renderer);
}
void afficherCombatScene(SDL_Renderer *renderer, Joueur *joueur, Adversaire *adv) {
    if (!renderer || !joueur || !adv) return;

    SDL_Texture *textureSol = NULL;
    switch (adv->ile) {
        case 1:
            textureSol = textureTerre1;
            break;
        case 2:
            textureSol = textureTerre2;
            break;
        case 3:
            textureSol = textureTerre3;
            break;
        default:
            textureSol = textureTerre1;
            break;
    }

    SDL_Rect groundRect = { 0, 0, 480, 400 };
    SDL_RenderCopy(renderer, textureSol, NULL, &groundRect);
    
    SDL_Rect rectJoueur = { 20, 50, 150, 150 };
    SDL_Rect rectAdversaire = { 480 - 170, 50, 150, 150 };

    SDL_Texture *textureJoueurClasse = NULL;
    switch (joueur->classe) {
        case CLASSE_GUERRIER:
            textureJoueurClasse = textureGuerrier;
            break;
        case CLASSE_MAGE:
            textureJoueurClasse = textureMage;
            break;
        default:
            textureJoueurClasse = textureJoueur;
            break;
    }
    SDL_RenderCopy(renderer, textureJoueurClasse, NULL, &rectJoueur);

    SDL_Texture *textureAdv = obtenirTextureAdversaire(adv);
    if (textureAdv) {
        SDL_RenderCopy(renderer, textureAdv, NULL, &rectAdversaire);
    } else {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &rectAdversaire);
    }
}


static void afficherCarteZoomCombat(SDL_Renderer *renderer, const Carte *carte,
                                    int combatX, int combatY,
                                    int joueurX, int joueurY, Classe joueurClasse,
                                    Adversaire *adv,
                                    int tileSize, int viewportW, int viewportH) {
    if (!renderer || !carte) return;

    int centerX = (combatX + joueurX) / 2;
    int centerY = (combatY + joueurY) / 2;

    int vueLargeur = viewportW / tileSize + 4;
    int vueHauteur = viewportH / tileSize + 4;

    int startX = centerX - vueLargeur / 2;
    int startY = centerY - vueHauteur / 2;
    if (startX < 0) startX = 0;
    if (startY < 0) startY = 0;
    if (startX + vueLargeur > carte->largeur) startX = carte->largeur - vueLargeur;
    if (startY + vueHauteur > carte->hauteur) startY = carte->hauteur - vueHauteur;
    if (startX < 0) startX = 0;
    if (startY < 0) startY = 0;

    int offsetX = viewportW / 2 - (centerX - startX) * tileSize - tileSize / 2;
    int offsetY = viewportH / 2 - (centerY - startY) * tileSize - tileSize / 2;

    for (int y = startY; y < startY + vueHauteur && y < carte->hauteur; y++) {
        for (int x = startX; x < startX + vueLargeur && x < carte->largeur; x++) {
            int index = y * carte->largeur + x;
            SDL_Rect dest = { offsetX + (x - startX) * tileSize,
                              offsetY + (y - startY) * tileSize,
                              tileSize, tileSize };
            SDL_Texture *t = NULL;
            switch (carte->tiles[index]) {
                case TILE_OCEAN: t = textureEau; break;
                case TILE_LAVE: t = textureLave; break;
                case TILE_GLACE: t = textureGlace; break;
                case TILE_COFFRE:
                    if (carte->ile[index] == 1) t = textureCoffre1;
                    else if (carte->ile[index] == 2) t = textureCoffre2;
                    else if (carte->ile[index] == 3) t = textureCoffre3;
                    break;
                case TILE_PNJ:
                    t = (carte->ile[index] == 1) ? texturePNJ : texturePNJ2;
                    break;
                case TILE_OBSTACLE:
                    if (carte->ile[index] == 1) t = textureObstacle1;
                    else if (carte->ile[index] == 2) t = textureObstacle2;
                    else if (carte->ile[index] == 3) t = textureObstacle3;
                    break;
                case TILE_TERRE:
                    if (carte->ile[index] == 1) t = textureTerre1;
                    else if (carte->ile[index] == 2) t = textureTerre2;
                    else if (carte->ile[index] == 3) t = textureTerre3;
                    else t = textureBinaire;
                    break;
                case TILE_ENNEMI:
                    if (carte->ile[index] == 1) t = textureEnnemi1;
                    else if (carte->ile[index] == 2) t = textureEnnemi2;
                    else if (carte->ile[index] == 3) t = textureEnnemi3;
                    break;
                case TILE_BOSS:
                    if (carte->ile[index] == 1) t = textureBoss1;
                    else if (carte->ile[index] == 2) t = textureBoss2;
                    else if (carte->ile[index] == 3) t = textureBoss3;
                    break;
                default: t = textureTerre1; break;
            }
            if (t) SDL_RenderCopy(renderer, t, NULL, &dest);
        }
    }

    int popSize = (int)(tileSize * 1.5);
    int popOffset = (popSize - tileSize) / 2;

    SDL_Texture *texPlayer = NULL;
    switch (joueurClasse) {
        case CLASSE_GUERRIER: texPlayer = textureGuerrier; break;
        case CLASSE_MAGE:     texPlayer = textureMage; break;
        default:              texPlayer = textureJoueur; break;
    }
    if (texPlayer) {
        SDL_Rect rectJ = {
            offsetX + (joueurX - startX) * tileSize - popOffset,
            offsetY + (joueurY - startY) * tileSize - popOffset,
            popSize, popSize
        };
        SDL_RenderCopy(renderer, texPlayer, NULL, &rectJ);
    }

    SDL_Texture *texAdv = obtenirTextureAdversaire(adv);
    if (texAdv) {
        SDL_Rect rectA = {
            offsetX + (combatX - startX) * tileSize - popOffset,
            offsetY + (combatY - startY) * tileSize - popOffset,
            popSize, popSize
        };
        SDL_RenderCopy(renderer, texAdv, NULL, &rectA);
    }
}


static const int COMBAT_WIN_W = 800;
static const int COMBAT_WIN_H = 600;
static const int COMBAT_TOP_BAR = 100;
static const int COMBAT_BOTTOM_BAR = 180;
static const int COMBAT_MENU_WIDTH = 400;

static void dessinerCadreCombat(SDL_Renderer *renderer, Joueur *joueur, Adversaire *adversaire, Carte *carte, int combatX, int combatY) {
    int sceneY = COMBAT_TOP_BAR;
    int sceneHeight = COMBAT_WIN_H - COMBAT_TOP_BAR - COMBAT_BOTTOM_BAR;

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_Rect sceneViewport = { 0, sceneY, COMBAT_WIN_W, sceneHeight };
    SDL_RenderSetViewport(renderer, &sceneViewport);
    if (carte) {
        afficherCarteZoomCombat(renderer, carte, combatX, combatY,
                                joueur->posX, joueur->posY, joueur->classe,
                                adversaire, 140, COMBAT_WIN_W, sceneHeight);
    } else {
        afficherCombatScene(renderer, joueur, adversaire);
    }
    SDL_Rect fullViewport = { 0, 0, COMBAT_WIN_W, COMBAT_WIN_H };
    SDL_RenderSetViewport(renderer, &fullViewport);

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 235);
    SDL_Rect topBar = { 0, 0, COMBAT_WIN_W, COMBAT_TOP_BAR };
    SDL_RenderFillRect(renderer, &topBar);
    SDL_Rect bottomBar = { 0, COMBAT_WIN_H - COMBAT_BOTTOM_BAR, COMBAT_WIN_W, COMBAT_BOTTOM_BAR };
    SDL_RenderFillRect(renderer, &bottomBar);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);

    char m[256];
    snprintf(m, sizeof(m), "%s", joueur->nom);
    uiAfficherMessage(renderer, m, 20, 8);
    snprintf(m, sizeof(m), "PV: %d / %d", joueur->pvActuels, joueur->stats.pvMax);
    uiAfficherMessage(renderer, m, 20, 38);
    if (joueur->classe == CLASSE_MAGE) {
        snprintf(m, sizeof(m), "Mana: %d / %d", joueur->manaActuel, joueur->stats.manaMax);
    } else {
        snprintf(m, sizeof(m), "Energie: %d / %d", joueur->manaActuel, joueur->stats.manaMax);
    }
    uiAfficherMessage(renderer, m, 20, 65);

    int xRight = COMBAT_WIN_W - 260;
    snprintf(m, sizeof(m), "%s", adversaire->nom);
    uiAfficherMessage(renderer, m, xRight, 8);
    snprintf(m, sizeof(m), "PV: %d / %d", adversaire->pvActuels, adversaire->pvMax);
    uiAfficherMessage(renderer, m, xRight, 38);
    snprintf(m, sizeof(m), "Att: %d  Def: %d", adversaire->attaque, adversaire->defense);
    uiAfficherMessage(renderer, m, xRight, 65);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawLine(renderer, 0, COMBAT_TOP_BAR, COMBAT_WIN_W, COMBAT_TOP_BAR);
    SDL_RenderDrawLine(renderer, 0, COMBAT_WIN_H - COMBAT_BOTTOM_BAR, COMBAT_WIN_W, COMBAT_WIN_H - COMBAT_BOTTOM_BAR);
}

static void dessinerCombatLog(SDL_Renderer *renderer, int x, int y, int wrapWidth) {
    (void) wrapWidth;
    int lineSpacing = 28;
    for (int i = 0; i < combatLogCount; i++) {
        uiAfficherMessage(renderer, combatLog[i], x, y + i * lineSpacing);
    }
}

void afficherCombatPause(SDL_Renderer *renderer, Joueur *joueur, Adversaire *adversaire, Carte *carte, int combatX, int combatY) {
    if (!renderer || !joueur || !adversaire) return;
    dessinerCadreCombat(renderer, joueur, adversaire, carte, combatX, combatY);
    dessinerCombatLog(renderer, 30, COMBAT_WIN_H - COMBAT_BOTTOM_BAR + 20, COMBAT_WIN_W - 60);
    SDL_RenderPresent(renderer);
}

void afficherInterfaceCombat(SDL_Renderer *renderer, Joueur *joueur, Adversaire *adversaire, Carte *carte, int combatX, int combatY, bool menuSort, bool menuPotion) {
    if (!renderer || !joueur || !adversaire) return;

    dessinerCadreCombat(renderer, joueur, adversaire, carte, combatX, combatY);

    dessinerCombatLog(renderer, COMBAT_MENU_WIDTH + 20, COMBAT_WIN_H - COMBAT_BOTTOM_BAR + 20, COMBAT_WIN_W - COMBAT_MENU_WIDTH - 40);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawLine(renderer, COMBAT_MENU_WIDTH, COMBAT_WIN_H - COMBAT_BOTTOM_BAR, COMBAT_MENU_WIDTH, COMBAT_WIN_H);

    SDL_Rect viewportMenu = { 0, COMBAT_WIN_H - COMBAT_BOTTOM_BAR, COMBAT_MENU_WIDTH, COMBAT_BOTTOM_BAR };
    SDL_RenderSetViewport(renderer, &viewportMenu);
    {
        int menuY = 15;
        if (!menuSort && !menuPotion){
            
            if (joueur->classe == CLASSE_GUERRIER) {
                uiAfficherMessage(renderer, "1. Choisir un coup", 20, menuY);
            } else if (joueur->classe == CLASSE_MAGE) {
                uiAfficherMessage(renderer, "1. Choisir un sort", 20, menuY);
            }
            uiAfficherMessage(renderer, "2. Utiliser un objet", 20, menuY + 30);
            uiAfficherMessage(renderer, "3. Fuir", 20, menuY + 60);
        }

        int nv[]={1,2,3,4};
        int startY = menuY;
        int spacing = 30;
        if (menuSort) {
            if (joueur->classe == CLASSE_MAGE) {
                for (int i = 0; i < MAX_SORTS; i++) {
                    char msg[256];
                    if (joueur->stats.niveau >= nv[i]) {
                        snprintf(msg, sizeof(msg), "%d. %s (Cout: %d) : %s",
                                 i + 1,
                                 joueur->sortsDisponibles[i].nom,
                                 joueur->sortsDisponibles[i].coutMana,
                                 joueur->sortsDisponibles[i].description);
                    } else {
                        snprintf(msg, sizeof(msg), "%d. Debloquable au nv%d", i + 1, i+1);
                    }
                    uiAfficherMessage(renderer, msg, 20, startY + i * spacing);
                }
                char msg[256];
                snprintf(msg, sizeof(msg), "Echap  :  sortir du sous menu");
                uiAfficherMessage(renderer, msg, 20, startY + 5 * spacing - 10);
            } else if (joueur->classe == CLASSE_GUERRIER) {
                for (int i = 0; i < MAX_COUPS; i++) {
                    char msg[256];
                    if (joueur->stats.niveau >= nv[i]) {
                        snprintf(msg, sizeof(msg), "%d. %s (Cout: %d) : %s",
                                 i + 1,
                                 joueur->coupsDisponibles[i].nom,
                                 joueur->coupsDisponibles[i].coutEnergie,
                                 joueur->coupsDisponibles[i].description);
                    } else {
                        snprintf(msg, sizeof(msg), "%d. Debloquable au nv%d", i + 1, i+1);
                    }
                    uiAfficherMessage(renderer, msg, 20, startY + i * spacing);
                }
                char msg[256];
                snprintf(msg, sizeof(msg), "Echap  :  sortir du sous menu");
                uiAfficherMessage(renderer, msg, 20, startY + 5 * spacing - 10);
            }
        } else if (menuPotion) {
            int potionSoinCount = 0;
            int potionManaCount = 0;
            for (int i = 0; i < joueur->inventaire->nbItems; i++) {
                Item *item = &joueur->inventaire->items[i];
                if (item->type == ITEMTYPE_CONSOMMABLE) {
                    if (item->id == 6) {
                        potionSoinCount = item->nombre;
                    } else if (item->id == 7) {
                        potionManaCount = item->nombre;
                    }
                }
            }
            char msg[256];
            snprintf(msg, sizeof(msg), "1. Potion de Soin x%d", potionSoinCount);
            uiAfficherMessage(renderer, msg, 20, startY);
            snprintf(msg, sizeof(msg), "2. Potion de Mana x%d", potionManaCount);
            uiAfficherMessage(renderer, msg, 20, startY + 30);
            snprintf(msg, sizeof(msg), "Echap  :  sortir du sous menu");
            uiAfficherMessage(renderer, msg, 20, startY + 5 * spacing - 10);
        }

    }

    SDL_Rect fullViewport = { 0, 0, COMBAT_WIN_W, COMBAT_WIN_H };
    SDL_RenderSetViewport(renderer, &fullViewport);

    SDL_RenderPresent(renderer);
}


void afficherDialogue(SDL_Renderer *renderer, const char *texte, int x, int y, int w, int h) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
    SDL_Rect bubbleRect = { x, y, w, h };
    SDL_RenderFillRect(renderer, &bubbleRect);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &bubbleRect);

    uiAfficherMessage(renderer, texte, x + 10, y + 10);
}

