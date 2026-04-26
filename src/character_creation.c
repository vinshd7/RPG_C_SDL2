#include "character_creation.h"
#include "ui.h"
#include "sorts.h"
#include "classes.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

Joueur *creerPersonnage(SDL_Renderer *renderer) {
    Joueur *j = malloc(sizeof(Joueur));
    if (!j) {
        fprintf(stderr, "Erreur : Impossible d'allouer la mémoire pour le joueur.\n");
        return NULL;
    }
    
    SDL_Texture *bgTexture = IMG_LoadTexture(renderer, "assets/textures/menu_bg.png");
    if (!bgTexture) {
        fprintf(stderr, "Erreur lors du chargement du background : %s\n", IMG_GetError());
        return NULL;
    }
    strncpy(j->nom, "Default", sizeof(j->nom) - 1);
    j->nom[sizeof(j->nom) - 1] = '\0';
    j->classe = CLASSE_GUERRIER;
    j->stats = initPlayerStats(j->classe);
    j->pvActuels = j->stats.pvMax;
    j->manaActuel = j->stats.manaMax;
    j->experience = 0;

    j->inventaire = malloc(sizeof(Inventory));
    if (!j->inventaire) {
        fprintf(stderr, "Erreur : Impossible d'allouer l'inventaire pour le joueur.\n");
        free(j);
        return NULL;
    }
    j->inventaire->capacite = 20; // capacité max
    j->inventaire->items = calloc(j->inventaire->capacite, sizeof(Item));
    if (!j->inventaire->items) {
        fprintf(stderr, "Erreur : Impossible d'allouer les items de l'inventaire.\n");
        free(j->inventaire);
        free(j);
        return NULL;
    }
    j->inventaire->nbItems = 0;

    if (!renderer) {
        fprintf(stderr, "Erreur : Renderer non initialisé.\n");
        free(j->inventaire->items);
        free(j->inventaire);
        free(j);
        return NULL;
    }

    TTF_Font *font = TTF_OpenFont("assets/fonts/arial.ttf", 24);
    if (!font) {
        fprintf(stderr, "Erreur lors du chargement de la police : %s\n", TTF_GetError());
        free(j->inventaire->items);
        free(j->inventaire);
        free(j);
        return NULL;
    }
    
    char nom[50] = "";
    Classe classeChoisie = CLASSE_GUERRIER;
    bool nomSaisi = false;
    bool classeChoisieFlag = false;

    bool creationRunning = true;
    while (creationRunning) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                creationRunning = false;
            } else if (event.type == SDL_KEYDOWN) {
                if (!nomSaisi) {
                    if (event.key.keysym.sym == SDLK_RETURN && strlen(nom) > 0) {
                        nomSaisi = true;
                    } else if (event.key.keysym.sym == SDLK_BACKSPACE && strlen(nom) > 0) {
                        nom[strlen(nom) - 1] = '\0';
                    } else if (isalpha(event.key.keysym.sym) && strlen(nom) < sizeof(nom) - 1) {
                        char c = (char)tolower(event.key.keysym.sym);
                        nom[strlen(nom)] = c;
                        nom[strlen(nom) + 1] = '\0';
                    }
                } else if (!classeChoisieFlag) {
                    switch (event.key.keysym.sym) {
                        case SDLK_1:
                            classeChoisie = CLASSE_GUERRIER;
                            classeChoisieFlag = true;
                            creationRunning = false;
                            break;
                        case SDLK_2:
                            classeChoisie = CLASSE_MAGE;
                            classeChoisieFlag = true;
                            creationRunning = false;
                            break;
                        default:
                            break;
                    }
                }
            }
        }
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        SDL_RenderCopy(renderer, bgTexture, NULL, NULL);

        if (!nomSaisi) {
            afficherDialogue(renderer, "Entrez le nom de votre personnage (lettres uniquement):", 100, 100, 535, 45);
            afficherDialogue(renderer, nom, 100, 150, 200, 45);
        } else {
            afficherDialogue(renderer, "Choisissez une classe:", 100, 100, 230, 45);
            afficherDialogue(renderer, "1. Guerrier", 100, 150, 150, 45);
            afficherDialogue(renderer, "2. Mage", 100, 200, 150, 45);
        }
        SDL_RenderPresent(renderer);
    }
    TTF_CloseFont(font);
    SDL_DestroyTexture(bgTexture);

    strncpy(j->nom, nom, sizeof(j->nom) - 1);
    j->nom[sizeof(j->nom) - 1] = '\0';
    j->classe = classeChoisie;
    j->stats = initPlayerStats(j->classe);
    j->pvActuels = j->stats.pvMax;
    j->manaActuel = j->stats.manaMax;
    j->experience = 0;
    
    initSortsEtCoups(j);

    return j;
}
