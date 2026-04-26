#include "joueur.h"
#include "structure.h"
#include "textures.h"
#include "carte.h"
#include "ui.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int determineIsland(int x, int y, int center1X, int center1Y, int center2X, int center2Y, int center3X, int center3Y) {
    float dist1 = (x - center1X) * (x -center1X) + (y- center1Y) * (y - center1Y);
    float dist2 =(x - center2X) * (x - center2X) + (y - center2Y) * (y - center2Y);
    float dist3 = (x -center3X) * (x - center3X) + (y - center3Y) * (y -center3Y);

    if (dist1< dist2 && dist1 < dist3) return 1;
    if (dist2 < dist1 && dist2< dist3) return 2;
    return 3;
}

static void paintIsland(Carte *c, int centerX, int centerY, int rayon) {
    if (!c) return;
    // a partir des coordonnes du centre et du rayon on remplis le cercle de terre pour créer une ile
    for (int dy= -rayon; dy <=rayon; dy++) {
        for (int dx = -rayon; dx <= rayon; dx++) {
            int x = centerX + dx;
            int y = centerY+ dy;

           
            if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT)
                continue;

            float dist = dx*dx + dy*dy; // distance au carré
            float limite = rayon*rayon;

            // on ajoute a ca un peu d'aleatoire pour obtenir un cercle iregulier => ile plus "naturelle"
            int randomDelta= rand() % (rayon + 1) - (rayon / 2);
            
            if (dist < (limite + randomDelta)) {
                c->tiles[y * c->largeur +x] = TILE_TERRE;
            }
        }
    }
}

void ajouterRiviereLave(Carte *c, int centreX, int centreY, int rayon) {
    for (int y = -rayon - 2; y <= rayon + 2; y++) {
        for (int x = -rayon - 2; x <= rayon + 2; x++) {
            int posX = centreX + x;
            int posY = centreY + y;

            if (posX < 0 || posX >= MAP_WIDTH || posY < 0 || posY >= MAP_HEIGHT)
                continue;

            int distanceCarree = x * x + y * y;
            int variation = (rand() % 5) - 2;  // grace a de l'aleatoire la riviere fait aussi plus "naturelle"

            if (distanceCarree >= (rayon * rayon + variation) &&
                distanceCarree <= ((rayon + 3) * (rayon + 3) + variation)) {
                if (c->tiles[posY * c->largeur + posX] == TILE_TERRE) {
                    c->tiles[posY * c->largeur + posX] = TILE_LAVE;
                }
            }
        }
    }
}

void initCarte(Carte *c, const Parametres *param, Joueur *joueur, int *pnjX, int *pnjY) {
    if (!c || !param || !joueur) return;

    // 1) on crée une carte avec juste de l'eau pour l'intant
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            int index = y * c->largeur + x;
            c->tiles[index] = TILE_OCEAN;
            c->vu[index] = 0;
            c->ile[index] = -1;
        }
    }

    srand((unsigned int)time(NULL));

    // 2) generation des 3 iles
    paintIsland(c, 20, 30, 19);
    paintIsland(c, 75, 25, 22);
    paintIsland(c, 50, 70, 24);

    // 3) ajt de la riviere sur l'ile 3
    ajouterRiviereLave(c, 50, 70, 8);

    // 4) on place les ennemis et les obstacle selon leur taux de spawn
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            int index = y * c->largeur + x;
            if (c->tiles[index] == TILE_TERRE) {
                float chanceObstacle = (float)rand() / RAND_MAX;
                if (chanceObstacle < param->tauxSpawnObstacle) {
                    c->tiles[index] = TILE_OBSTACLE;
                } else {
                    float chanceEnnemi = (float)rand() / RAND_MAX;
                    if (chanceEnnemi < param->tauxSpawnEnnemi) {
                        c->tiles[index] = TILE_ENNEMI;
                    }
                }
            }
        }
    }

    // 5) ajt des boss
    c->tiles[30 * c->largeur + 20] = TILE_BOSS;
    c->tiles[25 * c->largeur + 80] = TILE_BOSS;
    c->tiles[70 * c->largeur + 50] = TILE_BOSS;

    // 6) placement du joueur
    for (int y = 20; y <= 40; y++) {
        for (int x = 10; x <= 30; x++) {
            int index = y * c->largeur + x;
            if (c->tiles[index] == TILE_TERRE) {
                joueur->posX = x;
                joueur->posY = y;
                printf("✅ Joueur spawn à (%d, %d)\n", joueur->posX, joueur->posY);
                break;
            }
        }
        if (joueur->posX && joueur->posY) break;
    }

    // 7) on place le pnj a proximité du joueur
    bool pnjPlace = false;
    for (int y = joueur->posY - 3; y <= joueur->posY + 3 && !pnjPlace; y++) {
        for (int x = joueur->posX - 3; x <= joueur->posX + 3 && !pnjPlace; x++) {
            int index = y * c->largeur + x;
            if (c->tiles[index] == TILE_TERRE && !(x == joueur->posX && y == joueur->posY)) {
                if (pnjX && pnjY) {
                    *pnjX = x;
                    *pnjY = y;
                }
                c->tiles[index] = TILE_PNJ;
                c->ile[index] = determineIsland(x, y, 20, 30, 80, 25, 50, 70);
                printf("PNJ placé à (%d, %d) sur île %d\n", *pnjX, *pnjY, c->ile[index]);
                pnjPlace = true;
            }
        }
    }

    // 8) pour chaque tuile de terrain on lui assigne son ile
    printf("début assignation des îles...\n");
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            int index = y * c->largeur + x;
            if (c->tiles[index] != TILE_OCEAN && c->tiles[index] != TILE_LAVE) {
                c->ile[index] = determineIsland(x, y, 20, 30, 80, 25, 50, 70);
            }
        }
    }
    paintIsland(c, 6, 94, 5);
    c->tiles[94 * c->largeur + 6] = TILE_PNJ;
    printf("Fin de l'initialisation de la carte.\n");
}

void afficherMinimap(SDL_Renderer *renderer, Carte *carte, int joueurX, int joueurY, bool fullMap) {
    if (!renderer || !carte) return;

    int tileSize;
    int startX, startY;
    int viewWidth, viewHeight;
    int posX, posY;

    if (fullMap) {
        startX = 0;
        startY = 0;
        viewWidth = carte->largeur;
        viewHeight = carte->hauteur;
        tileSize = 5;
        posX = 45;
        posY = 50;
        

        SDL_Rect menucarte = {30, 30, 740, 540};
        
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
        SDL_RenderFillRect(renderer, &menucarte);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &menucarte);
        
        SDL_Rect carte = {44, 49, 502, 502};
        
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
        SDL_RenderFillRect(renderer, &carte);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &carte);

    } else {
        
        SDL_Rect menucarte = {9, 9, 152, 152};
        
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
        SDL_RenderFillRect(renderer, &menucarte);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &menucarte);
        const int vueMinimap = 30;
        tileSize = 5;
        posX = 10;
        posY = 10;
        
        startX = joueurX - vueMinimap / 2;
        startY = joueurY - vueMinimap / 2;
        if (startX < 0) startX = 0;
        if (startY < 0) startY = 0;
        if (startX + vueMinimap > carte->largeur)
            startX = carte->largeur - vueMinimap;
        if (startY + vueMinimap > carte->hauteur)
            startY = carte->hauteur - vueMinimap;
        viewWidth = vueMinimap;
        viewHeight = vueMinimap;
    }

    for (int y = 0; y < viewHeight; y++) {
        for (int x = 0; x < viewWidth; x++) {
            int mapX = startX + x;
            int mapY = startY + y;
            if (mapX >= carte->largeur || mapY >= carte->hauteur)
                continue;
            
            int index = mapY * carte->largeur + mapX;

            SDL_Rect rect = {
                posX + x * tileSize,
                posY + y * tileSize,
                tileSize,
                tileSize
            };
            
            if (!fullMap) {
                carte->vu[index] = 1;
            }

            if (carte->vu[index] == 0) {
                if (fullMap)
                    SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
                else
                    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            } else {
                switch (carte->tiles[index]) {
                    case TILE_OCEAN:
                        SDL_SetRenderDrawColor(renderer, 0, 150, 255, 255);
                        break;
                    case TILE_TERRE:
                        if (carte->ile[index] == 1)
                            SDL_SetRenderDrawColor(renderer, 0, 180, 0, 255);
                        else if (carte->ile[index] == 2)
                            SDL_SetRenderDrawColor(renderer, 180, 180, 0, 255);
                        else
                            SDL_SetRenderDrawColor(renderer, 180, 0, 180, 255);
                        break;
                    case TILE_LAVE:
                        SDL_SetRenderDrawColor(renderer, 255, 100, 0, 255);
                        break;
                    case TILE_OBSTACLE:
                        SDL_SetRenderDrawColor(renderer, 90, 50, 20, 255);
                        break;
                    case TILE_ENNEMI:
                        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                        break;
                    case TILE_BOSS:
                        SDL_SetRenderDrawColor(renderer, 128, 0, 0, 255);
                        break;
                    case TILE_COFFRE:
                        SDL_SetRenderDrawColor(renderer, 255, 215, 0, 255);
                        break;
                    case TILE_PNJ:
                        SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
                        break;
                    default:
                        SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
                        break;
                }
            }

            SDL_RenderFillRect(renderer, &rect);
        }
    }
    int joueurScreenX = posX + (joueurX - startX) * tileSize;
    int joueurScreenY = posY + (joueurY - startY) * tileSize;
    SDL_Rect joueurRect = { joueurScreenX, joueurScreenY, tileSize, tileSize };
    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
    SDL_RenderFillRect(renderer, &joueurRect);
}


void afficherCarte(SDL_Renderer *renderer, const Carte *carte, int joueurX, int joueurY, Classe joueurClasse) {
    if (!renderer || !carte) return;

    const int tileSize = 73;
    int vueLargeur = 11, vueHauteur = 9;

    int startX = joueurX - vueLargeur / 2;
    int startY = joueurY - vueHauteur / 2;
    
    if (startX < 0) startX = 0;
    if (startY < 0) startY = 0;
    if (startX + vueLargeur > MAP_WIDTH) startX = MAP_WIDTH - vueLargeur;
    if (startY + vueHauteur > MAP_HEIGHT) startY = MAP_HEIGHT - vueHauteur;

    for (int y = startY; y < startY + vueHauteur; y++) {
        for (int x = startX; x < startX + vueLargeur; x++) {
            SDL_Rect destRect = {(x - startX) * tileSize, (y - startY) * tileSize, tileSize, tileSize};
            SDL_Texture *texture = NULL;
            
            int index = y * carte->largeur + x;
            
            switch (carte->tiles[index]) {
                case TILE_OCEAN: texture = textureEau; break;
                case TILE_LAVE: texture = textureLave; break;
                case TILE_GLACE: texture = textureGlace; break;
                case TILE_COFFRE:
                    if (carte->ile[index] == 1) texture = textureCoffre1;
                    else if (carte->ile[index] == 2) texture = textureCoffre2;
                    else if (carte->ile[index] == 3) texture = textureCoffre3;
                    break;
                case TILE_PNJ:
                    if (carte->ile[index] == 1) texture = texturePNJ;
                    else texture = texturePNJ2;
                    break;
                case TILE_OBSTACLE:
                    if (carte->ile[index] == 1) texture = textureObstacle1;
                    else if (carte->ile[index] == 2) texture = textureObstacle2;
                    else if (carte->ile[index] == 3) texture = textureObstacle3;
                    break;
                case TILE_TERRE:
                    if (carte->ile[index] == 1) texture = textureTerre1;
                    else if (carte->ile[index] == 2) texture = textureTerre2;
                    else if (carte->ile[index] == 3) texture = textureTerre3;
                    else texture = textureBinaire;
                    break;
                case TILE_ENNEMI:
                    if (carte->ile[index] == 1) texture = textureEnnemi1;
                    else if (carte->ile[index] == 2) texture = textureEnnemi2;
                    else if (carte->ile[index] == 3) texture = textureEnnemi3;
                    break;
                case TILE_BOSS:
                    if (carte->ile[index] == 1) texture = textureBoss1;
                    else if (carte->ile[index] == 2) texture = textureBoss2;
                    else if (carte->ile[index] == 3) texture = textureBoss3;
                    break;
                default: texture = textureTerre1; break;
            }

            if (texture) {
                SDL_RenderCopy(renderer, texture, NULL, &destRect);
            }
        }
    }
    SDL_Rect joueurRect = {(joueurX - startX) * tileSize, (joueurY - startY) * tileSize, tileSize, tileSize};
    
    SDL_Texture *textureJoueurClasse = NULL;
    switch (joueurClasse) {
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
    SDL_RenderCopy(renderer, textureJoueurClasse, NULL, &joueurRect);
}

