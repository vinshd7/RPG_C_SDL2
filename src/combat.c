#include "combat.h"
#include "structure.h"
#include "ui.h"
#include "sorts.h"
#include "quete.h"
#include "generation.h"
#include "textures.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdbool.h>

static ActionCombat choisirActionCombat(SDL_Renderer *renderer, Joueur *joueur, Adversaire *adversaire, Carte *carte, int combatX, int combatY);

static bool executerActionJoueur(Joueur *j, Adversaire *adv, Inventory *inv, ActionCombat action, SDL_Renderer *renderer, Carte *carte, int combatX, int combatY, bool *advParalyse, int *advEnflammeTours);

static void adversaireAttaqueJoueur(Joueur *j, Adversaire *adv, SDL_Renderer *renderer, Carte *carte, int combatX, int combatY);

static Sort *sortChoisi = NULL;
static Coup *coupChoisi = NULL;
static Item *objetChoisi = NULL;

#define COMBAT_LOG_DELAY_MS 900

static void logCombat(SDL_Renderer *r, Joueur *j, Adversaire *adv, Carte *c, int x, int y, const char *msg) {
    combatLogPush(msg);
    afficherCombatPause(r, j, adv, c, x, y);
    SDL_Delay(COMBAT_LOG_DELAY_MS);
}


bool lancerCombat(Joueur *j, Adversaire *adv, Carte *carte, int x, int y, SDL_Renderer *renderer) {
    if (!j || !adv || !carte || !renderer) return false;

    adv->ile = carte->ile[y * carte->largeur + x];

    combatLogClear();

    if (carte->tiles[y * carte->largeur + x] == TILE_BOSS) {
        adv->estBoss = true;
        logCombat(renderer, j, adv, carte, x, y, "Vous affrontez un Boss !");
    } else {
        adv->estBoss = false;
        logCombat(renderer, j, adv, carte, x, y, "Vous affrontez un sbire.");
    }

    char message[256];
    snprintf(message, sizeof(message), "Le combat commence ! %s VS %s", j->nom, adv->nom);
    logCombat(renderer, j, adv, carte, x, y, message);

    bool advParalyse = false;
    int advEnflammeTours = 0;

    while (true) {
        if (adversaireEstVaincu(adv)) {
            snprintf(message, sizeof(message), "%s a ete vaincu !", adv->nom);
            logCombat(renderer, j, adv, carte, x, y, message);

            int expGagnee = adv->pvMax * (adv->estBoss ? 2 : 1);
            joueurGagneExperience(j, expGagnee);
            snprintf(message, sizeof(message), "%s gagne %d points d'experience !", j->nom, expGagnee);
            logCombat(renderer, j, adv, carte, x, y, message);

            return true;
        }

        ActionCombat action = choisirActionCombat(renderer, j, adv, carte, x, y);

        if (action == ACTION_MENU) {
            continue;
        }

        if (!executerActionJoueur(j, adv, j->inventaire, action, renderer, carte, x, y, &advParalyse, &advEnflammeTours)) {
            return false;
        }

        if (advParalyse) {
            logCombat(renderer, j, adv, carte, x, y, "L'adversaire est paralyse, il ne peut pas attaquer.");
            advParalyse = false;
        } else {
            if (adversaireEstVaincu(adv)) {
                snprintf(message, sizeof(message), "%s a ete vaincu !", adv->nom);
                logCombat(renderer, j, adv, carte, x, y, message);

                int expGagnee = adv->pvMax * (adv->estBoss ? 2 : 1);
                joueurGagneExperience(j, expGagnee);
                snprintf(message, sizeof(message), "%s gagne %d points d'experience !", j->nom, expGagnee);
                logCombat(renderer, j, adv, carte, x, y, message);

                return true;
            }
            appliquerCapaciteSpeciale(adv, j);
            adversaireAttaqueJoueur(j, adv, renderer, carte, x, y);
        }

        if (advEnflammeTours > 0) {
            int degats = 5;
            adv->pvActuels -= degats;
            snprintf(message, sizeof(message), "%s subit %d degats des flammes (PV: %d)",
                     adv->nom, degats, adv->pvActuels);
            logCombat(renderer, j, adv, carte, x, y, message);
            advEnflammeTours--;

            if (adversaireEstVaincu(adv)) {
                snprintf(message, sizeof(message), "%s a ete vaincu !", adv->nom);
                logCombat(renderer, j, adv, carte, x, y, message);
                return true;
            }
        }
        if (j->boostAttaqueTours > 0 && --j->boostAttaqueTours == 0) {
            j->stats.attaque -= 5;
            logCombat(renderer, j, adv, carte, x, y, "Le boost d'attaque prend fin.");
        }
        if (j->boostDefenseTours > 0 && --j->boostDefenseTours == 0) {
            j->stats.defense -= 5;
            logCombat(renderer, j, adv, carte, x, y, "Le boost de defense prend fin.");
        }
        if (j->pvActuels <= 0) {
            logCombat(renderer, j, adv, carte, x, y, "Vous avez ete vaincu... Game Over.");
            return false;
        }
    }

    return false;
}



static ActionCombat choisirActionCombat(SDL_Renderer *renderer, Joueur *joueur, Adversaire *adversaire, Carte *carte, int combatX, int combatY) {
    if (!renderer || !joueur || !adversaire) return ACTION_MENU;


    afficherInterfaceCombat(renderer, joueur, adversaire, carte, combatX, combatY, false, false);

    SDL_Event event;
    while (SDL_WaitEvent(&event)) {
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
                case SDLK_1: {
                    if (joueur->classe == CLASSE_MAGE) {
                        afficherInterfaceCombat(renderer, joueur, adversaire, carte, combatX, combatY, true, false);
                    } else if (joueur->classe == CLASSE_GUERRIER) {
                        afficherInterfaceCombat(renderer, joueur, adversaire, carte, combatX, combatY, true, false);
                    }
                    while (SDL_WaitEvent(&event)) {
                        if (event.type == SDL_KEYDOWN) {
                            if (event.key.keysym.sym == SDLK_ESCAPE) {
                                return ACTION_MENU;
                            }

                            int choixAttaque = -1;
                            switch (event.key.keysym.sym) {
                                case SDLK_1: choixAttaque = 0; break;
                                case SDLK_2: choixAttaque = 1; break;
                                case SDLK_3: choixAttaque = 2; break;
                                case SDLK_4: choixAttaque = 3; break;
                                default: break;
                            }

                            if (choixAttaque >= 0) {
                                if (joueur->classe == CLASSE_MAGE) {
                                    if (joueur->stats.niveau >= joueur->sortsDisponibles[choixAttaque].niveauDebloque) {
                                        sortChoisi = &joueur->sortsDisponibles[choixAttaque];
                                        return ACTION_SORT;
                                    }
                                } else if (joueur->classe == CLASSE_GUERRIER) {
                                    if (joueur->stats.niveau >= joueur->coupsDisponibles[choixAttaque].niveauDebloque) {
                                        coupChoisi = &joueur->coupsDisponibles[choixAttaque];
                                        return ACTION_COUP;
                                    }
                                }
                                SDL_RenderPresent(renderer);
                                SDL_Delay(1000);
                                afficherInterfaceCombat(renderer, joueur, adversaire, carte, combatX, combatY, joueur->classe == CLASSE_MAGE, false);
                            }
                        }
                    }
                    break;
                }

                case SDLK_2: {
                    afficherInterfaceCombat(renderer, joueur, adversaire, carte, combatX, combatY, false, true);

                    while (SDL_WaitEvent(&event)) {
                        if (event.type == SDL_KEYDOWN) {
                            if (event.key.keysym.sym == SDLK_ESCAPE) {
                                return ACTION_MENU;
                            }

                            int choixObjet = -1;
                            switch (event.key.keysym.sym) {
                                case SDLK_1: choixObjet = 6; break;
                                case SDLK_2: choixObjet = 7; break;
                                default: break;
                            }

                            if (choixObjet >= 0) {
                                for (int i = 0; i < joueur->inventaire->nbItems; i++) {
                                    if (joueur->inventaire->items[i].id == choixObjet) {
                                        objetChoisi = &joueur->inventaire->items[i];
                                        return ACTION_OBJET;
                                    }
                                }
                                logCombat(renderer, joueur, adversaire, carte, combatX, combatY,
                                          "Aucun objet de ce type dans l'inventaire.");
                                afficherInterfaceCombat(renderer, joueur, adversaire, carte, combatX, combatY, false, true);
                            }
                        }
                    }
                    break;
                }

                case SDLK_3:
                    return ACTION_FUIR;

                default:
                    break;
            }
        }
    }

    return ACTION_MENU;
}


static bool executerActionJoueur(Joueur *j, Adversaire *adv, Inventory *inv, ActionCombat action, SDL_Renderer *renderer, Carte *carte, int combatX, int combatY, bool *advParalyse, int *advEnflammeTours) {
    if (!j || !adv || !inv || !renderer) return false;

    char message[256];

    switch (action) {
        case ACTION_SORT: {
            if (!sortChoisi) return true;

            bool sortReussi = executerSort(j, adv, sortChoisi, advParalyse, advEnflammeTours);
            if (sortReussi) {
                snprintf(message, sizeof(message), "%s utilise %s !", j->nom, sortChoisi->nom);
            } else {
                snprintf(message, sizeof(message), "Echec de %s ou mana insuffisante.", sortChoisi->nom);
            }
            logCombat(renderer, j, adv, carte, combatX, combatY, message);
            return true;
        }

        case ACTION_COUP: {
            if (!coupChoisi) return true;

            bool coupReussi = executerCoup(j, adv, coupChoisi, advParalyse);
            if (coupReussi) {
                snprintf(message, sizeof(message), "%s execute %s !", j->nom, coupChoisi->nom);
            } else {
                snprintf(message, sizeof(message), "Echec de %s ou energie insuffisante.", coupChoisi->nom);
            }
            logCombat(renderer, j, adv, carte, combatX, combatY, message);
            return true;
        }

        case ACTION_OBJET: {
            if (!objetChoisi || objetChoisi->type != ITEMTYPE_CONSOMMABLE)
                return true;

            int indexObjet = (int)(objetChoisi - j->inventaire->items);

            if (objetChoisi->id == 6) {
                joueurSeSoigne(j, objetChoisi->valeur);
                snprintf(message, sizeof(message), "%s utilise une Potion de Soin (+%d PV)", j->nom, objetChoisi->valeur);
            } else if (objetChoisi->id == 7) {
                j->manaActuel += objetChoisi->valeur;
                if (j->manaActuel > j->stats.manaMax)
                    j->manaActuel = j->stats.manaMax;
                snprintf(message, sizeof(message), "%s utilise une Potion de Mana (+%d)", j->nom, objetChoisi->valeur);
            }
            removeItem(j, indexObjet);
            logCombat(renderer, j, adv, carte, combatX, combatY, message);
            return true;
        }

        case ACTION_FUIR:
            logCombat(renderer, j, adv, carte, combatX, combatY, "Vous prenez la fuite !");
            return false;

        case ACTION_MENU:
            return true;

        default:
            logCombat(renderer, j, adv, carte, combatX, combatY, "Action inconnue, tour perdu !");
            return true;
    }
}

static void adversaireAttaqueJoueur(Joueur *j, Adversaire *adv, SDL_Renderer *renderer, Carte *carte, int combatX, int combatY) {
    if (!j || !adv || !renderer)
        return;

    bool coupCritique = false;
    if (adv->ile == 3) {
        int chanceCritique = (adv->pvActuels < adv->pvMax / 2) ? 50 : 20;
        if (rand() % 100 < chanceCritique) {
            coupCritique = true;
        }
    }
    int degats = adv->attaque - j->stats.defense / 2;
    if (degats < 0)
        degats = 0;

    if (coupCritique) {
        degats *= 2;
    }

    char message[256];
    if (coupCritique) {
        snprintf(message, sizeof(message), "Coup critique ! %s inflige %d degats !", adv->nom, degats);
    } else {
        snprintf(message, sizeof(message), "%s inflige %d degats a %s.", adv->nom, degats, j->nom);
    }
    logCombat(renderer, j, adv, carte, combatX, combatY, message);

    j->pvActuels -= degats;

    if (j->pvActuels <= 0) {
        if (j->stats.specialClass != 0) {
            if (j->classe == CLASSE_GUERRIER) {
                if (j->equippedArmor) {
                    strcpy(j->equippedArmor->nom, "Bouclier brise");
                    j->equippedArmor->valeur = 0;
                    j->pvActuels = 1;
                    j->stats.specialClass = 0;
                    logCombat(renderer, j, adv, carte, combatX, combatY, "Baroud d'honneur active !");
                } else {
                    logCombat(renderer, j, adv, carte, combatX, combatY, "Vous avez ete vaincu !");
                    return;
                }
            } else if (j->classe == CLASSE_MAGE) {
                int degatsExcedent = degats - (j->pvActuels - 1);
                if (j->manaActuel >= degatsExcedent) {
                    j->manaActuel -= degatsExcedent;
                    j->pvActuels = 1;
                    j->stats.specialClass = 0;
                    logCombat(renderer, j, adv, carte, combatX, combatY, "Miracle de mana active !");
                } else {
                    logCombat(renderer, j, adv, carte, combatX, combatY, "Vous avez ete vaincu !");
                    return;
                }
            }
        } else {
            logCombat(renderer, j, adv, carte, combatX, combatY, "Vous avez ete vaincu !");
            return;
        }
    }
}


void supprimerAdversaireSurTuile(Joueur *joueur, SDL_Renderer *renderer, Carte *carte, int x, int y, Adversaire *adversaire, ListeCoffres *listeCoffres) {
    if (!carte || !adversaire || !listeCoffres) return;
    (void) joueur;

    carte->tiles[y * carte->largeur + x] = TILE_COFFRE;

    printf("%d, %d", adversaire->estBoss, adversaire->ile);
    genererCoffre(joueurActuel, listeCoffres, x, y, adversaire->estBoss, adversaire->ile, false);
    
     if (adversaire->estBoss) {
         if (queteActuelle.etat == QUETE_NON_DEMARREE) {
             queteActuelle.etat = QUETE_EN_COURS;
         }
         verifierQueteBoss(renderer, &queteActuelle, joueurActuel);
     }
    
    printf("DEBUG: Coffre généré à (%d, %d) avec un loot.\n", x, y);
}

void appliquerCapaciteSpeciale(Adversaire *adv, Joueur *j) {
    if (!adv || !j || !adv->estBoss) return;

    if (adv->ile == 1 && adv->pvActuels < adv->pvMax / 2 && !adv->specialActif) {
        printf("Le boss de l'ile 1 entre en rage ! Il inflige 30%% de degats supplementaires.\n");
        adv->attaque = (int)(adv->attaque * 1.3);
        adv->specialActif = true;
    } else if (adv->ile == 2 && adv->pvActuels > 0) {
        int soins = adv->attaque / 4;
        adv->pvActuels += soins;
        if (adv->pvActuels > adv->pvMax) adv->pvActuels = adv->pvMax;
        printf("Le boss de l'ile 2 se soigne de %d points !\n", soins);
    } else if (adv->ile == 3 && adv->pvActuels < adv->pvMax / 2 && !adv->specialActif) {
        printf("Le boss de l'ile 3 entre en furie ! Ses coups critiques sont plus frequents !\n");
        adv->specialActif = true;
    }
}
