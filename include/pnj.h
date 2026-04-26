#ifndef PNJ_H
#define PNJ_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>


typedef struct {
    char nom[50];
    int posX;
    int posY;
    char dialogue[256]; 
} PNJ;


#endif
