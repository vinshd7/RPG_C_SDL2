#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "save.h"
#include "joueur.h"
#include "classes.h"
#include "carte.h"
#include "inventory.h"
#include "quete.h"
#include "generation.h"
#include <unistd.h>
#include <errno.h>
#ifdef _WIN32
#define _CRT_SECURE_NO_WARNINGS
#include <sys/types.h>
#include <sys/stat.h>
#include <io.h>
#include <direct.h>
#define MKDIR(path, mode) _mkdir(path)
#else
#include <sys/stat.h>
#define MKDIR(path, mode) mkdir(path, mode)
#endif

Item *trouverItem(Inventory *inventaire, const char *nom)
{
    for (int i = 0; i < inventaire->nbItems; i++)
    {
        if (strcmp(inventaire->items[i].nom, nom) == 0)
        {
            return &inventaire->items[i];
        }
    }
    return NULL;
}

void addItemFromLoad(Joueur *joueur, int id, const char *nom, const char *description, int type, int valeur, int quantity)
{

    if (type == ITEMTYPE_CONSOMMABLE)
    {
        for (int i = 0; i < joueur->inventaire->nbItems; i++)
        {
            Item *it = &joueur->inventaire->items[i];
            if (strcmp(it->nom, nom) == 0 && (int)it->type == type && it->valeur == valeur)
            {
                it->nombre += quantity;
                return;
            }
        }
    }

    if (joueur->inventaire->nbItems < MAX_ITEMS)
    {
        Item *item = &joueur->inventaire->items[joueur->inventaire->nbItems++];
        strcpy(item->nom, nom);
        strcpy(item->description, description);
        item->type = type;
        item->valeur = valeur;
        item->nombre = quantity;
        item->id = id;
    }
    else
    {
        printf("Inventaire plein, impossible d'ajouter %s\n", nom);
    }
}

Item *getItemFromClassById(Classe classe, int itemId)
{
    static Item localItems[12];
    initItemsDisponibles(localItems, classe);

    for (int i = 0; i < 12; i++)
    {
        if (localItems[i].id == itemId)
        {
            return &localItems[i];
        }
    }
    return NULL;
}

void addItemFromLoadById(Joueur *joueur, int itemId, int quantity)
{
    if (!joueur)
        return;

    Item *refItem = getItemFromClassById(joueur->classe, itemId);
    if (!refItem)
    {
        printf("ID d'item inconnu: %d\n", itemId);
        return;
    }
    addItemFromLoad(joueur, refItem->id, refItem->nom, refItem->description, refItem->type, refItem->valeur, quantity);
}

bool sauvegarderJoueur(Joueur *joueur)
{
    if (!joueur)
        return false;

    const char *home = getenv("HOME");
    if (!home)
    {
        fprintf(stderr, "Impossible de récupérer la variable d'environnement HOME.\n");
        return false;
    }

    char mainDir[1024];
    snprintf(mainDir, sizeof(mainDir), "%s/.RPGC", home);

    struct stat st;
    if (stat(mainDir, &st) == -1)
    {
        if (MKDIR(mainDir, 0700) == -1)
        {
            perror("Erreur création du dossier '.RPGC'");
            return false;
        }
    }

    char saveDir[1024];
    snprintf(saveDir, sizeof(saveDir), "%s/.RPGC/save", home);

    if (stat(saveDir, &st) == -1)
    {
        if (MKDIR(saveDir, 0700) == -1)
        {
            perror("Erreur création du dossier 'save'");
            return false;
        }
    }

    char filePath[1064];
    snprintf(filePath, sizeof(filePath), "%s/joueur.txt", saveDir);

    FILE *f = fopen(filePath, "w");
    if (!f)
    {
        perror("Erreur lors de l'ouverture de joueur.txt");
        return false;
    }

    fprintf(f, "Nom: %s\n", joueur->nom);
    fprintf(f, "Classe: %d\n", joueur->classe);
    fprintf(f, "Niveau: %d\n", joueur->stats.niveau);
    fprintf(f, "Exp: %d\n", joueur->experience);
    fprintf(f, "PV: %d/%d\n", joueur->pvActuels, joueur->stats.pvMax);
    fprintf(f, "Mana: %d/%d\n", joueur->manaActuel, joueur->stats.manaMax);
    fprintf(f, "Attaque: %d\n", joueur->stats.attaque);
    fprintf(f, "Defense: %d\n", joueur->stats.defense);

    fprintf(f, "Equipement: %s,%s,%s\n",
            joueur->equippedSword ? joueur->equippedSword->nom : "Aucun",
            joueur->equippedArmor ? joueur->equippedArmor->nom : "Aucun",
            joueur->equippedBoots ? joueur->equippedBoots->nom : "Aucun");

    fprintf(f, "Inventaire:\n");
    for (int i = 0; i < joueur->inventaire->nbItems; i++)
    {
        fprintf(f, "%d,%d\n",
                joueur->inventaire->items[i].id,
                joueur->inventaire->items[i].nombre);
    }

    if (fclose(f) != 0)
    {
        perror("Erreur lors de la fermeture de 'joueur.txt'");
        return false;
    }
    else
    {
        printf("Fichier 'joueur.txt' fermé correctement.\n");
    }

    printf("Sauvegarde du joueur effectuée avec succès.\n");
    return true;
}

bool chargerJoueur(Joueur *joueur)
{
    if (!joueur)
    {
        fprintf(stderr, "Erreur: pointeur joueur invalide.\n");
        return false;
    }

    const char *home = getenv("HOME");
    if (!home)
    {
        fprintf(stderr, "Impossible de récupérer la variable d'environnement HOME.\n");
        return false;
    }

    char filePath[1024];
    snprintf(filePath, sizeof(filePath), "%s/.RPGC/save/joueur.txt", home);

    FILE *f = fopen(filePath, "r");
    if (!f)
    {
        perror("Erreur ouverture fichier joueur.txt");
        return false;
    }

    fscanf(f, "Nom: %s\n", joueur->nom);
    fscanf(f, "Classe: %d\n", (int *)&joueur->classe);
    fscanf(f, "Niveau: %d\n", &joueur->stats.niveau);
    fscanf(f, "Exp: %d\n", &joueur->experience);
    fscanf(f, "PV: %d/%d\n", &joueur->pvActuels, &joueur->stats.pvMax);
    fscanf(f, "Mana: %d/%d\n", &joueur->manaActuel, &joueur->stats.manaMax);
    fscanf(f, "Attaque: %d\n", &joueur->stats.attaque);
    fscanf(f, "Defense: %d\n", &joueur->stats.defense);

    char swordBuffer[50], armorBuffer[50], bootsBuffer[50];
    fscanf(f, "Equipement: %[^,],%[^,],%[^\n]\n",
           swordBuffer, armorBuffer, bootsBuffer);

    joueur->inventaire->nbItems = 0;

    char label[50];
    if (fscanf(f, "%s\n", label) == 1 && strcmp(label, "Inventaire:") == 0)
    {

        int itemId, itemQty;
        while (fscanf(f, "%d,%d\n", &itemId, &itemQty) == 2)
        {
            addItemFromLoadById(joueur, itemId, itemQty);
        }
    }

    if (strcmp(swordBuffer, "Aucun") != 0)
    {
        joueur->equippedSword = trouverItem(joueur->inventaire, swordBuffer);
    }
    else
    {
        joueur->equippedSword = NULL;
    }

    if (strcmp(armorBuffer, "Aucun") != 0)
    {
        joueur->equippedArmor = trouverItem(joueur->inventaire, armorBuffer);
    }
    else
    {
        joueur->equippedArmor = NULL;
    }

    if (strcmp(bootsBuffer, "Aucun") != 0)
    {
        joueur->equippedBoots = trouverItem(joueur->inventaire, bootsBuffer);
    }
    else
    {
        joueur->equippedBoots = NULL;
    }

    fclose(f);

    printf("Chargement du joueur effectué (stats, inventaire, équipement).\n");
    return true;
}

bool sauvegarderCarte(Carte *carte, ListeCoffres *coffres, Quete *quete, Joueur *joueur)
{
    if (!carte || !coffres || !quete)
    {
        fprintf(stderr, "Paramètre invalide dans sauvegarderCarte.\n");
        return false;
    }


    const char *home = getenv("HOME");
    if (!home)
    {
        fprintf(stderr, "Impossible de récupérer la variable d'environnement HOME.\n");
        return false;
    }

    char mainDir[1024];
    snprintf(mainDir, sizeof(mainDir), "%s/.RPGC", home);

    struct stat st;
    if (stat(mainDir, &st) == -1)
    {
        if (MKDIR(mainDir, 0700) == -1)
        {
            perror("Erreur création du dossier '.RPGC'");
            return false;
        }
    }

    char saveDir[1024];
    snprintf(saveDir, sizeof(saveDir), "%s/.RPGC/save", home);

    if (stat(saveDir, &st) == -1)
    {
        if (MKDIR(saveDir, 0700) == -1)
        {
            perror("Erreur création du dossier 'save'");
            return false;
        }
    }
    char filePath[1064];
    snprintf(filePath, sizeof(filePath), "%s/carte.txt", saveDir);

    FILE *f = fopen(filePath, "w");
    if (!f)
    {
        perror("Erreur ouverture fichier carte.txt");
        return false;
    }

    fprintf(f, "CarteTiles:\n");
    for (int y = 0; y < carte->hauteur; y++)
    {
        for (int x = 0; x < carte->largeur; x++)
        {
            fprintf(f, "%d ", carte->tiles[y * carte->largeur + x]);
        }
        fprintf(f, "\n");
    }

    fprintf(f, "CarteIle:\n");
    for (int y = 0; y < carte->hauteur; y++)
    {
        for (int x = 0; x < carte->largeur; x++)
        {
            fprintf(f, "%d ", carte->ile[y * carte->largeur + x]);
        }
        fprintf(f, "\n");
    }

    fprintf(f, "CarteVu:\n");
    for (int y = 0; y < carte->hauteur; y++)
    {
        for (int x = 0; x < carte->largeur; x++)
        {
            fprintf(f, "%d ", carte->vu[y * carte->largeur + x]);
        }
        fprintf(f, "\n");
    }

    fprintf(f, "Quete:\n");
    fprintf(f, "%s\n", quete->titre);
    fprintf(f, "%d/%d\n", quete->bossCount, quete->bossTotal);
    fprintf(f, "%d\n", quete->etat);

    fprintf(f, "Coffres:\n");
    Coffre *coffre = coffres->premier;
    while (coffre)
    {

        fprintf(f, "%d,%d,%d\n",
                coffre->x,
                coffre->y,
                coffre->loot.id);

        coffre = coffre->suivant;
    }
    fprintf(f, "PositionJoueur:\n");
    fprintf(f, "%d %d\n", joueur->posX, joueur->posY);

    fclose(f);
    printf("Sauvegarde de la carte effectuée dans '%s'.\n", filePath);
    return true;
}

bool chargerCarte(Carte *carte, ListeCoffres *coffres, Quete *quete, Joueur *joueur)
{
    if (!carte || !coffres || !quete)
        return false;

    const char *home = getenv("HOME");
    if (!home)
    {
        fprintf(stderr, "Impossible de récupérer la variable d'environnement HOME.\n");
        return false;
    }

    char filePath[1024];
    snprintf(filePath, sizeof(filePath), "%s/.RPGC/save/carte.txt", home);

    FILE *f = fopen(filePath, "r");
    if (!f)
    {
        perror("Erreur ouverture fichier carte.txt");
        return false;
    }

    char buffer[256];

    fgets(buffer, sizeof(buffer), f);
    for (int y = 0; y < carte->hauteur; y++)
    {
        for (int x = 0; x < carte->largeur; x++)
        {
            int temp;
            fscanf(f, "%d", &temp);
            carte->tiles[y * carte->largeur + x] = (TileType)temp;
        }
        fgets(buffer, sizeof(buffer), f);
        
    }

    fgets(buffer, sizeof(buffer), f);
    for (int y = 0; y < carte->hauteur; y++)
    {
        for (int x = 0; x < carte->largeur; x++)
        {
            fscanf(f, "%d", &carte->ile[y * carte->largeur + x]);
        }
        fgets(buffer, sizeof(buffer), f);
    }

    fgets(buffer, sizeof(buffer), f); 
    for (int y = 0; y < carte->hauteur; y++)
    {
        for (int x = 0; x < carte->largeur; x++)
        {
            fscanf(f, "%d", &carte->vu[y * carte->largeur + x]);
        }
        fgets(buffer, sizeof(buffer), f);
    }

    fgets(buffer, sizeof(buffer), f);
    fgets(quete->titre, sizeof(quete->titre), f);
    size_t len = strlen(quete->titre);
    if (len > 0 && quete->titre[len - 1] == '\n')
    {
        quete->titre[len - 1] = '\0';
    }
    fscanf(f, "%d/%d\n", &quete->bossCount, &quete->bossTotal);

    // État de la quête
    int etatInt;
    fscanf(f, "%d\n", &etatInt);
    quete->etat = (EtatQuete)etatInt;

    fgets(buffer, sizeof(buffer), f);

    int cx, cy, itemID;
    while (fscanf(f, "%d,%d,%d\n", &cx, &cy, &itemID) == 3)
    {
        ajouterCoffre(coffres, cx, cy, itemID, joueur->classe);
    }

    fgets(buffer, sizeof(buffer), f);

    int px, py;
    fscanf(f, "%d %d\n", &px, &py);
    joueur->posX = px;
    joueur->posY = py;

    fclose(f);
    printf("hargement de la carte, de la quête et des coffres effectué.\n");
    return true;
}
