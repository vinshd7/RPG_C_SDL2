#include "parametre.h"
#include "ui.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdbool.h>


void afficherInterfaceParametres(SDL_Renderer *renderer, Parametres *param) {
    if (!renderer || !param) return;
    
    SDL_Texture *bgTexture = IMG_LoadTexture(renderer, "assets/textures/menu_bg.png");
    if (!bgTexture) {
        fprintf(stderr, "Erreur lors du chargement du background : %s\n", IMG_GetError());
        return;
    }

    bool running = true;
    SDL_Event event;

    while (running) {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_RenderCopy(renderer, bgTexture, NULL, NULL);
        
        afficherDialogue(renderer, "Choisissez la difficulte :", 100, 100, 250, 45);
        afficherDialogue(renderer, "1. Facile", 100, 150, 250, 45);
        afficherDialogue(renderer, "2. Normal", 100, 200, 250, 45);
        afficherDialogue(renderer, "3. Difficile", 100, 250, 250, 45);
        afficherDialogue(renderer, "4. Valider et commencer", 100, 300, 250, 45);

        char message[256];
        const char *difficulte = "";
        switch (param->modeDifficulte) {
            case 0:
                difficulte = "Facile";
                break;
            case 1:
                difficulte = "Normal";
                break;
            case 2:
                difficulte = "Difficile";
                break;
            default:
                difficulte = "Non defini";
                break;
        }
        snprintf(message, sizeof(message), "Difficulte actuelle : %s", difficulte);
        afficherDialogue(renderer, message, 100, 350, 250, 45);

        SDL_RenderPresent(renderer);

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            } else if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_1: {
                        param->tauxSpawnEnnemi = 0.02f;
                        param->tauxSpawnObstacle = 0.03f;
                        param->modeDifficulte = 0;
                        break;
                    }
                    case SDLK_2: { 
                        param->tauxSpawnEnnemi = 0.02f;
                        param->tauxSpawnObstacle = 0.03f;
                        param->modeDifficulte = 1;
                        break;
                    }
                    case SDLK_3: {
                        param->tauxSpawnEnnemi = 0.02f;
                        param->tauxSpawnObstacle = 0.03f;
                        param->modeDifficulte = 2;
                        break;
                    }
                    case SDLK_4: {
                        running = false;
                        break;
                    }
                    default:
                        break;
                }
            }
        }
    }
    SDL_DestroyTexture(bgTexture);
}
