#ifndef TEXTURES_H
#define TEXTURES_H

#include "adversaire.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h>

extern SDL_Texture *textureEau;
extern SDL_Texture *textureGlace;
extern SDL_Texture *textureLave;

extern SDL_Texture *textureBinaire;

extern SDL_Texture *textureTerre1;
extern SDL_Texture *textureTerre2;
extern SDL_Texture *textureTerre3;

extern SDL_Texture *textureObstacle1;
extern SDL_Texture *textureObstacle2;
extern SDL_Texture *textureObstacle3;

extern SDL_Texture *textureCoffre1;
extern SDL_Texture *textureCoffre2;
extern SDL_Texture *textureCoffre3;

extern SDL_Texture *textureCoffreBase1;
extern SDL_Texture *textureCoffreBase2;
extern SDL_Texture *textureCoffreBase3;

extern SDL_Texture *texturePNJ;
extern SDL_Texture *texturePNJ2;

extern SDL_Texture *textureJoueur;
extern SDL_Texture *textureMage;
extern SDL_Texture *textureGuerrier;

extern SDL_Texture *textureEnnemiBase1;
extern SDL_Texture *textureEnnemiBase2;
extern SDL_Texture *textureEnnemiBase3;
extern SDL_Texture *textureBossBase1;
extern SDL_Texture *textureBossBase2;
extern SDL_Texture *textureBossBase3;

extern SDL_Texture *textureEnnemi1;
extern SDL_Texture *textureEnnemi2;
extern SDL_Texture *textureEnnemi3;
extern SDL_Texture *textureBoss1;
extern SDL_Texture *textureBoss2;
extern SDL_Texture *textureBoss3;

SDL_Texture *chargerTexture(SDL_Renderer *renderer, const char *cheminFichier);
SDL_Texture *combinerTexture(SDL_Renderer *renderer, SDL_Texture *fond, SDL_Texture *objet);
void initTextures(SDL_Renderer *renderer);
void libererTextures(void);
SDL_Texture *obtenirTextureAdversaire(const Adversaire *adv);

#endif
