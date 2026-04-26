#include "textures.h"
#include "adversaire.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

SDL_Texture *textureEau = NULL;
SDL_Texture *textureGlace = NULL;
SDL_Texture *textureLave = NULL;

SDL_Texture *textureBinaire = NULL;

SDL_Texture *textureTerre1 = NULL;
SDL_Texture *textureTerre2 = NULL;
SDL_Texture *textureTerre3 = NULL;

SDL_Texture *textureObstacle1 = NULL;
SDL_Texture *textureObstacle2 = NULL;
SDL_Texture *textureObstacle3 = NULL;

SDL_Texture *texturePNJ = NULL;
SDL_Texture *texturePNJ2 = NULL;

SDL_Texture *textureCoffreBase1 = NULL;
SDL_Texture *textureCoffreBase2 = NULL;
SDL_Texture *textureCoffreBase3 = NULL;

SDL_Texture *textureCoffre1 = NULL;
SDL_Texture *textureCoffre2 = NULL;
SDL_Texture *textureCoffre3 = NULL;

SDL_Texture *textureJoueur = NULL;
SDL_Texture *textureMage = NULL;
SDL_Texture *textureGuerrier = NULL;

SDL_Texture *textureEnnemiBase1 = NULL;
SDL_Texture *textureEnnemiBase2 = NULL;
SDL_Texture *textureEnnemiBase3 = NULL;

SDL_Texture *textureBossBase1 = NULL;
SDL_Texture *textureBossBase2 = NULL;
SDL_Texture *textureBossBase3 = NULL;

SDL_Texture *textureEnnemi1 = NULL;
SDL_Texture *textureEnnemi2 = NULL;
SDL_Texture *textureEnnemi3 = NULL;

SDL_Texture *textureBoss1 = NULL;
SDL_Texture *textureBoss2 = NULL;
SDL_Texture *textureBoss3 = NULL;

SDL_Texture *chargerTexture(SDL_Renderer *renderer, const char *cheminFichier) {
    SDL_Texture *texture = NULL;
    SDL_Surface *surface = IMG_Load(cheminFichier);
    
    if (!surface) {
        printf("Erreur chargement image %s : %s\n", cheminFichier, IMG_GetError());
        return NULL;
    }

    texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    if (!texture) {
        printf("Erreur création texture : %s\n", SDL_GetError());
    }

    return texture;
}

void initTextures(SDL_Renderer *renderer) {
    // DECORS
    textureEau = chargerTexture(renderer, "assets/textures/decors/eau.png");
    textureGlace = chargerTexture(renderer, "assets/textures/decors/glace.png");
    textureLave = chargerTexture(renderer, "assets/textures/decors/lave.png");

    textureTerre1 = IMG_LoadTexture(renderer, "assets/textures/decors/terre.png");
    textureTerre2 = IMG_LoadTexture(renderer, "assets/textures/decors/sable.png");
    textureTerre3 = IMG_LoadTexture(renderer, "assets/textures/decors/dark.png");

    SDL_Texture *textureObstacleBase1 = chargerTexture(renderer, "assets/textures/decors/pierre.png");
    SDL_Texture *textureObstacleBase2 = chargerTexture(renderer, "assets/textures/decors/cactus.png");
    SDL_Texture *textureObstacleBase3 = chargerTexture(renderer, "assets/textures/decors/arbre.png");

    SDL_Texture *textureCoffreBase1 = chargerTexture(renderer, "assets/textures/decors/coffre.png");
    SDL_Texture *textureCoffreBase2 = chargerTexture(renderer, "assets/textures/decors/coffre.png");
    SDL_Texture *textureCoffreBase3 = chargerTexture(renderer, "assets/textures/decors/coffre.png");
    
    textureBinaire = IMG_LoadTexture(renderer, "assets/textures/decors/binaire.png");

    // PERSO
    textureEnnemiBase1 = chargerTexture(renderer, "assets/textures/persos/sbire1.png");
    textureEnnemiBase2 = chargerTexture(renderer, "assets/textures/persos/sbire2.png");
    textureEnnemiBase3 = chargerTexture(renderer, "assets/textures/persos/sbire3.png");

    textureBossBase1 = chargerTexture(renderer, "assets/textures/persos/boss1.png");
    textureBossBase2 = chargerTexture(renderer, "assets/textures/persos/boss2.png");
    textureBossBase3 = chargerTexture(renderer, "assets/textures/persos/boss3.png");

    SDL_Texture *texturePNJBase = chargerTexture(renderer, "assets/textures/persos/pnj.png");
    SDL_Texture *texturePNJBase2 = chargerTexture(renderer, "assets/textures/persos/trancho.png");
    
    textureJoueur = chargerTexture(renderer, "assets/textures/persos/joueur.png");
    textureMage = chargerTexture(renderer, "assets/textures/persos/mage.png");
    textureGuerrier = chargerTexture(renderer, "assets/textures/persos/guerrier.png");

    // ITEMS Fusion et combinaison
    textureEnnemi1 = combinerTexture(renderer, textureTerre1, textureEnnemiBase1);
    textureEnnemi2 = combinerTexture(renderer, textureTerre2, textureEnnemiBase2);
    textureEnnemi3 = combinerTexture(renderer, textureTerre3, textureEnnemiBase3);

    textureBoss1 = combinerTexture(renderer, textureTerre1, textureBossBase1);
    textureBoss2 = combinerTexture(renderer, textureTerre2, textureBossBase2);
    textureBoss3 = combinerTexture(renderer, textureTerre3, textureBossBase3);

    textureObstacle1 = combinerTexture(renderer, textureTerre1, textureObstacleBase1);
    textureObstacle2 = combinerTexture(renderer, textureTerre2, textureObstacleBase2);
    textureObstacle3 = combinerTexture(renderer, textureTerre3, textureObstacleBase3);
    
    textureCoffre1 = combinerTexture(renderer, textureTerre1, textureCoffreBase1);
    textureCoffre2 = combinerTexture(renderer, textureTerre2, textureCoffreBase2);
    textureCoffre3 = combinerTexture(renderer, textureTerre3, textureCoffreBase3);

    texturePNJ = combinerTexture(renderer, textureTerre1, texturePNJBase);
    texturePNJ2 = combinerTexture(renderer, textureBinaire, texturePNJBase2);


    printf("Textures chargées avec succès !\n");
}

SDL_Texture *combinerTexture(SDL_Renderer *renderer, SDL_Texture *fond, SDL_Texture *objet) {
    if (!fond || !objet) return NULL;

    int largeur, hauteur;
    SDL_QueryTexture(fond, NULL, NULL, &largeur, &hauteur);

    SDL_Texture *textureCombi = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, largeur, hauteur);
    if (!textureCombi) {
        printf("Erreur création texture combinée : %s\n", SDL_GetError());
        return NULL;
    }

    SDL_SetRenderTarget(renderer, textureCombi);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);

    SDL_RenderCopy(renderer, fond, NULL, NULL);

    SDL_RenderCopy(renderer, objet, NULL, NULL);

    SDL_SetRenderTarget(renderer, NULL);

    return textureCombi;
}

void libererTextures() {
    SDL_DestroyTexture(textureEau);
    SDL_DestroyTexture(textureGlace);
    SDL_DestroyTexture(textureLave);
    
    SDL_DestroyTexture(textureBinaire);
    
    SDL_DestroyTexture(textureTerre1);
    SDL_DestroyTexture(textureTerre2);
    SDL_DestroyTexture(textureTerre3);
    
    SDL_DestroyTexture(textureObstacle1);
    SDL_DestroyTexture(textureObstacle2);
    SDL_DestroyTexture(textureObstacle3);
    
    SDL_DestroyTexture(textureEnnemi1);
    SDL_DestroyTexture(textureEnnemi2);
    SDL_DestroyTexture(textureEnnemi3);
    
    SDL_DestroyTexture(textureEnnemiBase1);
    SDL_DestroyTexture(textureEnnemiBase2);
    SDL_DestroyTexture(textureEnnemiBase3);
    
    SDL_DestroyTexture(textureBoss1);
    SDL_DestroyTexture(textureBoss2);
    SDL_DestroyTexture(textureBoss3);
    
    SDL_DestroyTexture(textureBossBase1);
    SDL_DestroyTexture(textureBossBase2);
    SDL_DestroyTexture(textureBossBase3);
    
    SDL_DestroyTexture(textureCoffreBase1);
    SDL_DestroyTexture(textureCoffreBase2);
    SDL_DestroyTexture(textureCoffreBase3);
    
    SDL_DestroyTexture(textureCoffre1);
    SDL_DestroyTexture(textureCoffre2);
    SDL_DestroyTexture(textureCoffre3);
    
    SDL_DestroyTexture(texturePNJ);
    SDL_DestroyTexture(texturePNJ2);
    SDL_DestroyTexture(textureJoueur);
    SDL_DestroyTexture(textureMage);
    SDL_DestroyTexture(textureGuerrier);
}

SDL_Texture *obtenirTextureAdversaire(const Adversaire *adv) {
    SDL_Texture *texture = NULL;
    switch (adv->ile) {
        case 1:
            texture = adv->estBoss ? textureBossBase1 : textureEnnemiBase1;
            break;
        case 2:
            texture = adv->estBoss ? textureBossBase2 : textureEnnemiBase2;
            break;
        case 3:
            texture = adv->estBoss ? textureBossBase3 : textureEnnemiBase3;
            break;
        default:
            texture = textureEnnemiBase1;
            break;
    }
    return texture;
}
