#include "menu.h"
#include "ui.h"
#include "save.h"
#include "game.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>

extern Joueur *joueurActuel;
extern Carte *carte;
extern ListeCoffres listeCoffres;
extern Quete queteActuelle;

GameState afficherMenuPrincipal(SDL_Renderer *renderer) {
    if (!renderer) return STATE_EXIT;
    
    SDL_Texture *bgTexture = IMG_LoadTexture(renderer, "assets/textures/menu_bg.png");
    if (!bgTexture) {
        fprintf(stderr, "Erreur lors du chargement du background : %s\n", IMG_GetError());
        return STATE_EXIT;
    }

    TTF_Font *font = TTF_OpenFont("assets/fonts/arial.ttf", 24);
    if (!font) {
        fprintf(stderr, "Erreur lors du chargement de la police : %s\n", TTF_GetError());
        SDL_DestroyTexture(bgTexture);
        return STATE_EXIT;
    }

    const char *options[] = {"1. Nouvelle Partie", "2. Charger Partie", "3. Quitter"};
    int numOptions = sizeof(options) / sizeof(options[0]);

    int startY = 100;
    int optionSpacing = 50;

    bool menuRunning = true;
    GameState selectedState = STATE_EXIT;

    while (menuRunning) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                menuRunning = false;
                selectedState = STATE_EXIT;
            } else if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_1:
                        selectedState = STATE_PERSO;
                        menuRunning = false;
                        break;
                    case SDLK_2:
                        if (joueurActuel && carte) {
                            printf("Tentative de chargement des données du joueur et de la carte...\n");

                            if (chargerJoueur(joueurActuel)) {
                                printf("Données du joueur chargées avec succès.\n");
                            } else {
                                printf("Aucune sauvegarde de joueur trouvée, un nouveau personnage sera créé.\n");
                            }

                            if (chargerCarte(carte, &listeCoffres, &queteActuelle, joueurActuel)) {
                                printf("Carte, coffres et progression de la quête chargées avec succès.\n");
                            } else {
                                printf("Aucune sauvegarde de carte trouvée, une nouvelle carte sera générée.\n");
                            }
                            initItemsDisponibles(itemsDisponibles, joueurActuel->classe);
                            initSortsEtCoups(joueurActuel);

                            selectedState = STATE_GAME;
                            menuRunning = false;
                        }
                        break;

                    case SDLK_3:
                        selectedState = STATE_EXIT;
                        menuRunning = false;
                        break;
                    default:
                        break;
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        SDL_RenderCopy(renderer, bgTexture, NULL, NULL);

        for (int i = 0; i < numOptions; i++) {
            int y = startY + i * optionSpacing;
            afficherDialogue(renderer, options[i], 100, y, 170, 45);
        }
        SDL_RenderPresent(renderer);
    }
    TTF_CloseFont(font);
    SDL_DestroyTexture(bgTexture);

    return selectedState;
}

GameState afficherSousMenuNouvellePartie(SDL_Renderer *renderer) {
    if (!renderer) return STATE_EXIT;

    SDL_Texture *bgTexture = IMG_LoadTexture(renderer, "assets/textures/menu_bg.png");
    if (!bgTexture) {
        fprintf(stderr, "Erreur lors du chargement du background : %s\n", IMG_GetError());
        return STATE_EXIT;
    }
    
    TTF_Font *font = TTF_OpenFont("assets/fonts/arial.ttf", 24);
    if (!font) {
        fprintf(stderr, "Erreur lors du chargement de la police : %s\n", TTF_GetError());
        SDL_DestroyTexture(bgTexture);
        return STATE_EXIT;
    }

    const char *options[] = {"1. Creer son personnage", "2. Charger un personnage existant"};
    int numOptions = sizeof(options) / sizeof(options[0]);

    int startY = 100;
    int optionSpacing = 50;

    bool sousMenuRunning = true;
    GameState selectedState = STATE_EXIT;

    while (sousMenuRunning) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                sousMenuRunning = false;
                selectedState = STATE_EXIT;
            } else if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_1:
                        selectedState = STATE_CHARACTER_CREATION;
                        sousMenuRunning = false;
                        break;
                    case SDLK_2:

                        if (joueurActuel) {
                            if (chargerJoueur(joueurActuel)) {
                                printf("Personnage chargé avec succès.\n");
                                initItemsDisponibles(itemsDisponibles, joueurActuel->classe);
                                initSortsEtCoups(joueurActuel);
                                selectedState = STATE_DIFFICULTY_SELECTION;
                            } else {
                                printf("Erreur lors du chargement du personnage.\n");
                                selectedState = STATE_MENU;
                            }
                            sousMenuRunning = false;
                        } else {
                            printf("Erreur : Joueur non initialisé.\n");
                        }
                        break;
                    default:
                        break;
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        SDL_RenderCopy(renderer, bgTexture, NULL, NULL);

        for (int i = 0; i < numOptions; i++) {
            int y = startY + i * optionSpacing;
            afficherDialogue(renderer, options[i], 100, y, 340, 45);
        }

        SDL_RenderPresent(renderer);
    }

    TTF_CloseFont(font);
    SDL_DestroyTexture(bgTexture);

    return selectedState;
}



