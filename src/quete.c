#include "quete.h"
#include "ui.h"
#include "joueur.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <string.h>


void lancerQuete(Quete *q) {
    if (!q) return;
    q->etat = QUETE_EN_COURS;
    printf("Quête démarrée : %s\n", q->titre);
}

void terminerQuete(Joueur *j, Quete *q) {
    if (!j || !q || q->etat != QUETE_EN_COURS) return;

    q->etat = QUETE_TERMINEE;
    joueurGagneExperience(j, q->recompenseXP);
    printf("Quête terminée : %s\n", q->titre);
    printf("%s a gagné %d points d'expérience !\n", j->nom, q->recompenseXP);
}

void afficherQuete(SDL_Renderer *renderer, Quete *q) {
    if (!renderer || !q) return;

    char message[256];
    uiAfficherMessage(renderer, "Quete :", 555, 120);
    if (q->etat == QUETE_NON_DEMARREE) {
        snprintf(message, sizeof(message), "???");
    } else {
        snprintf(message, sizeof(message), "%s", q->titre);
    }
    uiAfficherMessage(renderer, message, 555, 150);

    if (q->etat == QUETE_NON_DEMARREE) {
        snprintf(message, sizeof(message), "Avancement : ???");
    } else {
        snprintf(message, sizeof(message), "Avancement : %d/%d", q->bossCount, q->bossTotal);
    }
    uiAfficherMessage(renderer, message, 555, 180);

    const char *etat = "";
    switch (q->etat) {
        case QUETE_NON_DEMARREE:
            etat = "Non demarree";
            break;
        case QUETE_EN_COURS:
            etat = "En cours";
            break;
        case QUETE_TERMINEE:
            etat = "Terminee";
            break;
    }
    snprintf(message, sizeof(message), "Etat : %s", etat);
    uiAfficherMessage(renderer, message, 555, 210);

    if (q->etat == QUETE_NON_DEMARREE) {
        snprintf(message, sizeof(message), "Recompense : ???");
    } else {
        snprintf(message, sizeof(message), "Recompense : %d XP", q->recompenseXP);
    }
    uiAfficherMessage(renderer, message, 555, 240);
}

void verifierQueteBoss(SDL_Renderer *renderer, Quete *q, Joueur *joueurActuel) {
    if (!q || q->etat != QUETE_EN_COURS) return;
    q->bossCount++;

    if (q->bossCount >= q->bossTotal) {
        terminerQuete(joueurActuel, q);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
        SDL_Rect bubbleRect = { 50, 350, 500, 200 };
        SDL_RenderFillRect(renderer, &bubbleRect);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &bubbleRect);

        uiAfficherMessage(renderer, "Tous les boss ont ete vaincus ! La quete est terminee", 50, 400);
        uiAfficherMessage(renderer, "Toutefois l'artefact doit etre remis a son createur...", 50, 430);
        nouvelleQuete(q);
    }
}

void nouvelleQuete(Quete *q){
    if (!q) return;
    strncpy(q->titre, "Trouver le createur", sizeof(q->titre) - 1);
    q->titre[sizeof(q->titre) - 1] = '\0';
    q->etat = QUETE_EN_COURS;
    q->bossCount = 0;
    q->bossTotal = 1;
    q->recompenseXP = 1000;
}
