#include <SDL2/SDL.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdlib.h>
#include "game.h"
#include "ui.h"


bool initGame() {
    // Initialiser SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Erreur lors de l'initialisation de SDL : %s\n", SDL_GetError());
        return false;
    }

    if (TTF_Init() < 0) {
        fprintf(stderr, "Erreur lors de l'initialisation de SDL_ttf : %s\n", TTF_GetError());
        SDL_Quit();
        return false;
    }

    return true;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    if (!initGame()) {
        fprintf(stderr, "Erreur lors de l'initialisation du jeu.\n");
        return EXIT_FAILURE;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Mon Jeu",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800,
        600,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        fprintf(stderr, "Erreur lors de la création de la fenêtre SDL : %s\n", SDL_GetError());
        cleanupGame();
        return EXIT_FAILURE;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        fprintf(stderr, "Erreur lors de la création du renderer SDL : %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        cleanupGame();
        return EXIT_FAILURE;
    }
    initTextures(renderer);
    
    runGameLoop(renderer);

    libererTextures();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    cleanupGame();

    return EXIT_SUCCESS;
}
