#include "game.h"
#include "allocation.h" // Inclure le fichier d'allocation
#include "menu.h"
#include "character_creation.h"
#include "ui.h"
#include "combat.h"
#include "carte.h"
#include "save.h"
#include "pnj.h"
#include "inventory.h"
#include "generation.h"
#include "joueur.h"
#include "sorts.h"
#include "textures.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdbool.h>

Joueur *joueurActuel = NULL;
Coffre *coffreActuel = NULL;
ListeCoffres listeCoffres = {NULL};
Carte *carte = NULL;
Inventory *inventaire = NULL;
Quete queteActuelle = {
    .titre = "Tuer les 3 boss",
    .description = "Vaincre les 3 boss des iles pour sauver le monde.",
    .bossCount = 0,
    .bossTotal = 3,
    .etat = QUETE_NON_DEMARREE,
    .recompenseXP = 500};
bool partieEnCours = false;
Parametres parametres;
Item lootActuel;
Adversaire adv;
Item itemsDisponibles[NB_ITEMS_DISPONIBLES];

void transformerTerrain(Carte *carte, int centreX, int centreY)
{
    if (!carte)
        return;

    if (centreX >= 0 && centreX < carte->largeur && centreY >= 0 && centreY < carte->hauteur)
    {
        TileType *tuile = &carte->tiles[centreY * carte->largeur + centreX];

        if (*tuile == TILE_OCEAN)
        {
            *tuile = TILE_GLACE;
        }
    }
}

void deplacerJoueur(Joueur *joueur, Carte *carte, int deltaX, int deltaY)
{
    if (!joueur || !carte)
        return;

    int newX = joueur->posX + deltaX;
    int newY = joueur->posY + deltaY;

    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT)
    {
        TileType tileType = carte->tiles[newY * carte->largeur + newX];

        if (tileType == TILE_TERRE || tileType == TILE_GLACE)
        {
            joueur->posX = newX;
            joueur->posY = newY;
        }
        else if (tileType == TILE_OCEAN && joueur->stats.specialEffect == 1)
        {
            transformerTerrain(carte, newX, newY);
            joueur->posX = newX;
            joueur->posY = newY;
        }
        else if (tileType == TILE_LAVE && joueur->stats.specialEffect == 2)
        {
            joueur->posX = newX;
            joueur->posY = newY;
        }
    }
}

void runGameLoop(SDL_Renderer *renderer)
{
    if (!renderer)
        return;

    GameState currentState = STATE_MENU;
    bool running = true;

    carte = allocCarte(MAP_WIDTH, MAP_HEIGHT);
    joueurActuel = allocJoueur("Hero", CLASSE_GUERRIER);

    carte = allocCarte(MAP_WIDTH, MAP_HEIGHT);
    if (!carte)
    {
        fprintf(stderr, "Erreur : Impossible d'allouer la carte.\n");
        return;
    }
    else
        printf("Carte : ok");

    printf("DEBUG: joueurActuel = %p, joueurActuel->inventaire = %p\n",
           (void *)joueurActuel,
           (void *)joueurActuel->inventaire);

    Adversaire *adversaireActuel = NULL;

    int directions[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

    parametres.modeDifficulte = 1;

    int adversaireX = -1;
    int adversaireY = -1;
    int newX, newY;
    int pnjX, pnjY;

    while (running)
    {
        if (currentState != STATE_INVENTAIRE)
        {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
        }

        if (joueurActuel && !joueurActuel->inventaire)
        {
            fprintf(stderr, "ERREUR : L'inventaire du joueur est NULL !\n");
        }

        switch (currentState)
        {
        case STATE_MENU:
        {

            currentState = afficherMenuPrincipal(renderer);

            if (currentState == STATE_NEW_GAME)
            {
                printf("Passage à la creation du personnage...\n");
                currentState = STATE_CHARACTER_CREATION;
            }
            break;
        }

//==================================creation du perso===================================
        case STATE_PERSO:
        {
            currentState = afficherSousMenuNouvellePartie(renderer);
            break;
        }

        case STATE_CHARACTER_CREATION:
        {
            joueurActuel = creerPersonnage(renderer);
            initItemsDisponibles(itemsDisponibles, joueurActuel->classe);

            if (joueurActuel)
            {
                printf("Personnage cree : %s (Classe : %d)\n", joueurActuel->nom, joueurActuel->classe);
                joueurActuel->equippedSword = NULL;
                joueurActuel->equippedArmor = NULL;
                joueurActuel->equippedBoots = NULL;

                currentState = STATE_DIFFICULTY_SELECTION;             }
            else
            {
                printf("Erreur : Impossible de creer le personnage. Retour au menu principal.\n");
                currentState = STATE_MENU;
            }
            break;
        }

        case STATE_DIFFICULTY_SELECTION:
        {
            afficherInterfaceParametres(renderer, &parametres);
            
            initCarte(carte, &parametres, joueurActuel, &pnjX, &pnjY);

            currentState = STATE_GAME;
            break;
        }

//=====================jeu=====================================
        case STATE_GAME:
        {
            SDL_Event event;
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_QUIT)
                {
                    running = false;
                }
                else if (event.type == SDL_KEYDOWN)
                {
                    switch (event.key.keysym.sym)
                    {
                    case SDLK_UP:
                        deplacerJoueur(joueurActuel, carte, 0, -1);
                        break;
                    case SDLK_DOWN:
                        deplacerJoueur(joueurActuel, carte, 0, 1);
                        break;
                    case SDLK_LEFT:
                        deplacerJoueur(joueurActuel, carte, -1, 0);
                        break;
                    case SDLK_RIGHT:
                        deplacerJoueur(joueurActuel, carte, 1, 0);
                        break;
                    case SDLK_e:
                        for (int i = 0; i < 4; i++)
                        {
                            newX = joueurActuel->posX + directions[i][0];
                            newY = joueurActuel->posY + directions[i][1];

                            if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT)
                            {
                                TileType tileType = carte->tiles[newY * carte->largeur + newX];

                                if (tileType == TILE_ENNEMI || tileType == TILE_BOSS)
                                {
                                    adversaireX = newX;
                                    adversaireY = newY;

                                    int ileID = carte->ile[newY * carte->largeur + newX];

                                    bool isBoss = (tileType == TILE_BOSS);

                                    adversaireActuel = allocAdversaire("Ennemi", 50, 10, 5, isBoss, ileID);
                                    if (!adversaireActuel)
                                    {
                                        fprintf(stderr, "Erreur : Impossible d'allouer l'adversaire.\n");
                                        return;
                                    }

                                    personnaliserAdversaire(adversaireActuel, ileID, parametres.modeDifficulte);

                                    currentState = STATE_COMBAT;
                                    break;
                                }

                                if (tileType == TILE_PNJ)
                                {
                                    currentState = STATE_PNJ;
                                    break;
                                }
                                if (tileType == TILE_COFFRE)
                                {
                                    currentState = STATE_COFFRE;
                                    break;
                                }
                            }
                        }
                        break;

                    case SDLK_c:
                        currentState = STATE_CARTE;
                        break;

                    case SDLK_p:
                        currentState = STATE_PAUSE;
                        break;

                    case SDLK_i:
                        currentState = STATE_INVENTAIRE;
                        break;
                    }
                }
            }

            afficherCarte(renderer, carte, joueurActuel->posX, joueurActuel->posY, joueurActuel->classe);

            afficherMinimap(renderer, (Carte *)carte, joueurActuel->posX, joueurActuel->posY, false);

            afficherBarreVieMana(renderer, joueurActuel, 10, 170);

            bool interactionPossible = false;
            for (int i = 0; i < 4; i++)
            {
                newX = joueurActuel->posX + directions[i][0];
                newY = joueurActuel->posY + directions[i][1];
                if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT)
                {
                    TileType tileType = carte->tiles[newY * carte->largeur + newX];
                    if (tileType == TILE_ENNEMI || tileType == TILE_BOSS ||
                        tileType == TILE_PNJ || tileType == TILE_COFFRE)
                    {
                        interactionPossible = true;
                        break;
                    }
                }
            }

            if (interactionPossible)
            {
                afficherDialogue(renderer, "  E", 740, 10, 50, 50);
            }

            SDL_RenderPresent(renderer);

            SDL_Delay(16);
            break;
        }

//=====================COMBAT===============================
        case STATE_COMBAT:
        {
            char message[256];
            snprintf(message, sizeof(message), "Le combat commence ! %s (PV=%d) VS %s (PV=%d)",
                     joueurActuel->nom, joueurActuel->pvActuels,
                     adversaireActuel->nom, adversaireActuel->pvActuels);
            uiAfficherMessage(renderer, message, 100, 150);
            SDL_RenderPresent(renderer);
            SDL_Delay(500);

            int niveauPreCombat = joueurActuel->stats.niveau;

            sauvegarderJoueur(joueurActuel);
            sauvegarderCarte(carte, &listeCoffres, &queteActuelle, joueurActuel);
            
            bool combatResult = lancerCombat(joueurActuel, adversaireActuel, carte, adversaireX, adversaireY, renderer);

            if (combatResult)
            {
                if (adversaireEstVaincu(adversaireActuel))
                {
                    supprimerAdversaireSurTuile(joueurActuel, renderer, carte, adversaireX, adversaireY, adversaireActuel, &listeCoffres);
                    sauvegarderJoueur(joueurActuel);
                    sauvegarderCarte(carte, &listeCoffres, &queteActuelle, joueurActuel);
                }
                currentState = STATE_GAME;
            }
            else
            {
                if (joueurActuel->pvActuels <= 0)
                    currentState = STATE_MORT;
                else
                    currentState = STATE_GAME;
            }
            if (joueurActuel->stats.niveau > niveauPreCombat)
            {

                afficherCarte(renderer, carte, joueurActuel->posX, joueurActuel->posY, joueurActuel->classe);
                afficherMinimap(renderer, carte, joueurActuel->posX, joueurActuel->posY, false);
                afficherBarreVieMana(renderer, joueurActuel, 10, 170);
                afficherDialogue(renderer, "Felicitations, vous passez au niveau superieur !", 100, 450, 600, 100);
                SDL_RenderPresent(renderer);
                SDL_Event event;
                bool dialogueActive = true;
                while (dialogueActive)
                {
                    while (SDL_PollEvent(&event))
                    {
                        if (event.type == SDL_QUIT)
                        {
                            running = false;
                            dialogueActive = false;
                        }
                        else if (event.type == SDL_KEYDOWN)
                        {
                            if (event.key.keysym.sym == SDLK_e)
                            {
                                dialogueActive = false;
                            }
                        }
                    }
                    SDL_Delay(16);
                }
            }
            if (adversaireActuel)
            {
                freeAdversaire(adversaireActuel);
                adversaireActuel = NULL;
            }
            break;
        }

//===================LOOT====================================
        case STATE_COFFRE:
        {
            Coffre *coffreActuel = trouverCoffre(&listeCoffres, newX, newY);
            if (!coffreActuel)
            {
                printf("Erreur : Aucun coffre trouvé à (%d, %d)\n", newX, newY);
                currentState = STATE_GAME;
                break;
            }

            afficherCarte(renderer, carte, joueurActuel->posX, joueurActuel->posY, joueurActuel->classe);
            afficherMinimap(renderer, (Carte *)carte, joueurActuel->posX, joueurActuel->posY, false);
            afficherBarreVieMana(renderer, joueurActuel, 10, 170);

            afficherInterfaceCoffre(renderer, coffreActuel);

            bool coffreOuvert = false;
            SDL_Event event;
            while (!coffreOuvert && SDL_WaitEvent(&event))
            {
                if (event.type == SDL_QUIT)
                {
                    running = false;
                    break;
                }
                else if (event.type == SDL_KEYDOWN)
                {
                    switch (event.key.keysym.sym)
                    {
                    case SDLK_e:
                    {
                        interagirAvecCoffre(&listeCoffres, joueurActuel, carte, newX, newY);
                        coffreOuvert = true;
                        currentState = STATE_GAME;
                        break;
                    }
                    case SDLK_i:
                    {
                        coffreOuvert = true;
                        currentState = STATE_GAME;
                        break;
                    }
                    default:
                        break;
                    }
                }
            }
            break;
        }

//============================pause=============================
        case STATE_PAUSE:
        {

            afficherCarte(renderer, carte, joueurActuel->posX, joueurActuel->posY, joueurActuel->classe);
            afficherMinimap(renderer, (Carte *)carte, joueurActuel->posX, joueurActuel->posY, false);
            afficherBarreVieMana(renderer, joueurActuel, 10, 170);

            afficherDialogue(renderer, "Pause - Appuyez sur :", 180, 10, 300, 135);
            uiAfficherMessage(renderer, "1. Reprendre", 195, 50);
            uiAfficherMessage(renderer, "2. Sauvegarder", 195, 80);
            uiAfficherMessage(renderer, "3. Quitter", 195, 110);

            SDL_RenderPresent(renderer);

            bool inPause = true;
            while (inPause)
            {
                SDL_Event event;
                while (SDL_PollEvent(&event))
                {
                    if (event.type == SDL_KEYDOWN)
                    {
                        switch (event.key.keysym.sym)
                        {
                        case SDLK_1:
                        {
                            currentState = STATE_GAME;
                            inPause = false;
                            break;
                        }
                        case SDLK_2:
                        {
                            if (sauvegarderJoueur(joueurActuel))
                            {
                                printf("Sauvegarde du joueur réussie.\n");
                            }
                            else
                            {
                                printf("Erreur lors de la sauvegarde du joueur.\n");
                            }

                            if (sauvegarderCarte(carte, &listeCoffres, &queteActuelle, joueurActuel))
                            {
                                printf("Sauvegarde de la carte réussie.\n");
                            }
                            else
                            {
                                printf("Erreur lors de la sauvegarde de la carte.\n");
                            }

                            inPause = true;
                            break;
                        }

                        case SDLK_3:
                        {
                            running = false;
                            inPause = false;
                            break;
                        }
                        default:
                            break;
                        }
                    }
                }
            }
            break;
        }

//========================Inventaire====================================
        case STATE_INVENTAIRE:
        {
            SDL_Texture *backgroundTexture = SDL_CreateTexture(
                renderer,
                SDL_PIXELFORMAT_RGBA8888,
                SDL_TEXTUREACCESS_TARGET,
                800,
                600);
            if (!backgroundTexture)
            {
                fprintf(stderr, "Erreur lors de la création de la texture de fond : %s\n", SDL_GetError());
                currentState = STATE_GAME;
                break;
            }
            SDL_Texture *oldTarget = SDL_GetRenderTarget(renderer);
            SDL_SetRenderTarget(renderer, backgroundTexture);
            afficherCarte(renderer, carte, joueurActuel->posX, joueurActuel->posY, joueurActuel->classe);
            SDL_SetRenderTarget(renderer, oldTarget);
            bool inInventory = afficherInventaireEtStats(renderer, joueurActuel, backgroundTexture);
            SDL_DestroyTexture(backgroundTexture);
            backgroundTexture = NULL;
            if (!inInventory)
            {
                printf("Retour à l'état STATE_GAME.\n");
                currentState = STATE_GAME;
            }
            break;
        }
//============================pnj===============================
        case STATE_PNJ:
        {

            int ileJoueur = carte->ile[joueurActuel->posY * carte->largeur + joueurActuel->posX];

            if (ileJoueur == 1)
            {
                afficherCarte(renderer, carte, joueurActuel->posX, joueurActuel->posY, joueurActuel->classe);
                afficherMinimap(renderer, (Carte *)carte, joueurActuel->posX, joueurActuel->posY, false);
                afficherBarreVieMana(renderer, joueurActuel, 10, 170); // Position (10, 10)
                afficherDialogue(renderer, "Delivre ce monde des 3 boss.", 100, 450, 600, 100);
                lancerQuete(&queteActuelle);
                SDL_RenderPresent(renderer);
                
                SDL_Event event;
                bool dialogueActive = true;
                while (dialogueActive)
                {
                    while (SDL_PollEvent(&event))
                    {
                        if (event.type == SDL_QUIT)
                        {
                            running = false;
                            dialogueActive = false;
                        }
                        else if (event.type == SDL_KEYDOWN)
                        {
                            if (event.key.keysym.sym == SDLK_e)
                            {
                                dialogueActive = false;
                            }
                        }
                    }
                    SDL_Delay(16);
                }

                afficherDialogue(renderer, "C'est dangereux d'y aller seul, prends ca avec toi.", 100, 450, 600, 100);

                bool isBoss = false;
                int ileID = 1;

                int index = pnjY * carte->largeur + pnjX;
                carte->tiles[index] = TILE_COFFRE;
                genererCoffre(joueurActuel, &listeCoffres, pnjX, pnjY, isBoss, ileID, true);

                SDL_RenderPresent(renderer);

                dialogueActive = true;
                while (dialogueActive)
                {
                    while (SDL_PollEvent(&event))
                    {
                        if (event.type == SDL_QUIT)
                        {
                            running = false;
                            dialogueActive = false;
                        }
                        else if (event.type == SDL_KEYDOWN)
                        {
                            if (event.key.keysym.sym == SDLK_e)
                            {
                                dialogueActive = false;
                                currentState = STATE_GAME;
                            }
                        }
                    }
                    SDL_Delay(16);
                }
                break;
            }
            else
            {
                afficherCarte(renderer, carte, joueurActuel->posX, joueurActuel->posY, joueurActuel->classe);
                afficherMinimap(renderer, carte, joueurActuel->posX, joueurActuel->posY, false);
                afficherBarreVieMana(renderer, joueurActuel, 10, 170);

                Item *itemRecherche = trouverItem(joueurActuel->inventaire, "Bible");

                if (itemRecherche != NULL)
                {
                    afficherDialogue(renderer, "Bravo, tu as reussi a recuperer mon livre !", 100, 450, 600, 100);
                    uiAfficherMessage(renderer, "Grace a lui je vais pouvoir mettre fin a ta partie", 110, 490);
                    uiAfficherMessage(renderer, "et te recompenser d'un 17/20 pour tout ce travail ;)", 110, 520);
                    queteActuelle.bossCount++;
                    terminerQuete(joueurActuel, &queteActuelle);
                }
                else
                {
                    afficherDialogue(renderer, "Comment oses tu venir ici sans mon livre !", 100, 450, 600, 100);
                    uiAfficherMessage(renderer, "Tu ne me laisses donc pas le choix je vais devoir provoquer", 110, 490);
                    uiAfficherMessage(renderer, "une Segmentation Fault !", 110, 520);
                    sauvegarderJoueur(joueurActuel);
                    sauvegarderCarte(carte, &listeCoffres, &queteActuelle, joueurActuel);
                }

                SDL_RenderPresent(renderer);

                SDL_Event event;
                bool dialogueActive = true;
                while (dialogueActive)
                {
                    while (SDL_PollEvent(&event))
                    {
                        if (event.type == SDL_QUIT)
                        {
                            running = false;
                            dialogueActive = false;
                        }
                        else if (event.type == SDL_KEYDOWN)
                        {
                            if (event.key.keysym.sym == SDLK_e)
                            {
                                dialogueActive = false;
                                currentState = STATE_GAME;
                            }
                        }
                    }
                    SDL_Delay(16);
                }
                if (itemRecherche != NULL)
                {
                    afficherDialogue(renderer, "Felicitation ! Ta quete est terminee.", 100, 450, 600, 100);
                    uiAfficherMessage(renderer, "Merci d'avoir joue. Fin de la partie.", 110, 490);
                    SDL_RenderPresent(renderer);
                    SDL_Delay(3000);
                    currentState = STATE_MENU;
                }
                else
                {
                    afficherDialogue(renderer, "Aller TRANSLATION !!!!!!!!!", 100, 450, 600, 100);
                    SDL_RenderPresent(renderer);
                    SDL_Delay(1000);
                    int *p = NULL;
                    *p = 42;
                }
                break;
            }
        }

//=============================CARTE===========================
        case STATE_CARTE:
        {
            SDL_Texture *backgroundTexture = SDL_CreateTexture(
                renderer,
                SDL_PIXELFORMAT_RGBA8888,
                SDL_TEXTUREACCESS_TARGET,
                800,
                600);
            if (!backgroundTexture)
            {
                fprintf(stderr, "Erreur lors de la création de la texture de fond pour la carte : %s\n", SDL_GetError());
                currentState = STATE_GAME;
                break;
            }
            SDL_Texture *oldTarget = SDL_GetRenderTarget(renderer);

            SDL_SetRenderTarget(renderer, backgroundTexture);

            afficherCarte(renderer, carte, joueurActuel->posX, joueurActuel->posY, joueurActuel->classe);

            SDL_SetRenderTarget(renderer, oldTarget);

            SDL_RenderCopy(renderer, backgroundTexture, NULL, NULL);

            afficherMinimap(renderer, carte, joueurActuel->posX, joueurActuel->posY, true);
            afficherQuete(renderer, &queteActuelle);

            SDL_Event event;
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_QUIT)
                {
                    running = false;
                }
                else if (event.type == SDL_KEYDOWN)
                {
                    if (event.key.keysym.sym == SDLK_c)
                    {
                        currentState = STATE_GAME;
                    }
                }
            }

            SDL_RenderPresent(renderer);

            SDL_DestroyTexture(backgroundTexture);
            backgroundTexture = NULL;

            break;
        }

        case STATE_MORT:
        {

            SDL_Texture *bgTexture = IMG_LoadTexture(renderer, "assets/textures/game_over.png");
            if (!bgTexture)
            {
                fprintf(stderr, "Erreur lors du chargement du background (STATE_MORT) : %s\n", IMG_GetError());
            }
            else
            {
                SDL_RenderCopy(renderer, bgTexture, NULL, NULL);
            }
            char message[256];
            snprintf(message, sizeof(message), "1. Retour a la derniere sauvegarde");
            uiAfficherMessage(renderer, message, 250, 200);
            snprintf(message, sizeof(message), "2. Retour au menu");
            uiAfficherMessage(renderer, message, 300, 230);
            SDL_RenderPresent(renderer);
            SDL_Event event;
            SDL_WaitEvent(&event);
            if (event.type == SDL_KEYDOWN)
            {
                switch (event.key.keysym.sym)
                {
                case SDLK_1:
                {

                    chargerJoueur(joueurActuel);
                    chargerCarte(carte, &listeCoffres, &queteActuelle, joueurActuel);
                    initItemsDisponibles(itemsDisponibles, joueurActuel->classe);
                    initSortsEtCoups(joueurActuel);

                    currentState = STATE_GAME;
                    break;
                }
                case SDLK_2:
                {

                    currentState = STATE_MENU;
                    break;
                }
                default:
                {
                    currentState = STATE_MENU;
                    break;
                }
                }
            }
            if (bgTexture)
            {
                SDL_DestroyTexture(bgTexture);
                bgTexture = NULL;
            }
            break;
        }

        case STATE_EXIT:
        {
            running = false;
            break;
        }

        default:
        {
            running = false;
            break;
        }
        }
    }

    if (joueurActuel)
        freeJoueur(joueurActuel);
    if (carte)
        freeCarte(carte);
}


void cleanupGame(void)
{
    TTF_Quit();
    SDL_Quit();
    printf("Jeu nettoye et ressources liberees.\n");
}
