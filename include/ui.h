#ifndef UI_H
#define UI_H

#include "structure.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>


void afficherBarreDeVie(SDL_Renderer *renderer, const Joueur *j, int x, int y);

void afficherBarreVieMana(SDL_Renderer *renderer, const Joueur *j, int x, int y);

void uiAfficherMessage(SDL_Renderer *renderer, const char* message, int x, int y);

void afficherInterfaceCoffre(SDL_Renderer *renderer, Coffre *coffre);

void afficherInterfaceCombat(SDL_Renderer *renderer, Joueur *joueur, Adversaire *adversaire, Carte *carte, int combatX, int combatY, bool menuSort, bool menuPotion);

void afficherCombatPause(SDL_Renderer *renderer, Joueur *joueur, Adversaire *adversaire, Carte *carte, int combatX, int combatY);

void combatLogPush(const char *msg);

void combatLogClear(void);

SDL_Texture *chargerTexture(SDL_Renderer *renderer, const char *cheminFichier);

SDL_Texture *combinerTexture(SDL_Renderer *renderer, SDL_Texture *fond, SDL_Texture *objet);

void initTextures(SDL_Renderer *renderer);

void libererTextures();

void afficherDialogue(SDL_Renderer *renderer, const char *texte, int x, int y, int w, int h);


#endif // UI_H
