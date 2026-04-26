#ifndef STRUCTURE_H
#define STRUCTURE_H

#define MAP_WIDTH  100
#define MAP_HEIGHT 100
#define MAX_SORTS 4
#define MAX_COUPS 4
#define NB_ITEMS_DISPONIBLES 12

#include <stdbool.h>

typedef enum {
    ITEMTYPE_CONSOMMABLE,
    ITEMTYPE_EQUIPEMENT
} ItemType;

typedef enum {
    CLASSE_GUERRIER,
    CLASSE_MAGE,
    CLASSE_VOLEUR
} Classe;

typedef struct {
    const char* className;
    int attaque;
    int defense;
    int pvMax;
    int manaMax;
    int niveau;
    int specialEffect;
    int specialClass;
} PlayerStats;

typedef struct {
    char nom[30];
    char description[100];
    int degats;
    int coutMana;
    int niveauDebloque;
} Sort;

typedef struct {
    char nom[50];
    char description[100];
    int degats;
    int coutEnergie;
    int niveauDebloque;
} Coup;

typedef struct {
    int id;
    char nom[50];
    char description[100];
    ItemType type;
    int valeur;
    int nombre;
} Item;

extern Item itemsDisponibles[NB_ITEMS_DISPONIBLES];

typedef struct {
    Item *items;
    int capacite;
    int nbItems;
} Inventory;

typedef struct {
    char nom[50];
    Classe classe;
    PlayerStats stats;
    int posX;
    int posY;
    int pvActuels;
    int manaActuel;
    int experience;
    int boostAttaqueTours;
    int boostDefenseTours;
    bool specialGuerrier;
    bool specialMage;
    Item *equippedSword;
    Item *equippedArmor;
    Item *equippedBoots;
    Sort sortsDisponibles[MAX_SORTS];
    Coup coupsDisponibles[MAX_COUPS];
    Inventory *inventaire;
} Joueur;

typedef struct {
    char nom[50];
    int pvMax;
    int pvActuels;
    int attaque;
    int defense;
    bool estVaincu;
    bool estBoss;
    int ile;
    bool specialActif;
} Adversaire;

typedef unsigned char TileType;

enum {
    TILE_OCEAN   = 0x01,
    TILE_TERRE   = 0x02,
    TILE_GLACE   = 0x04,
    TILE_ENNEMI  = 0x08,
    TILE_BOSS    = 0x10,
    TILE_COFFRE  = 0x20,
    TILE_PNJ     = 0x40,
    TILE_LAVE    = 0x50,
    TILE_OBSTACLE = 0x60,
    TILE_JOUEUR  = 0x80
};

typedef struct {
    TileType *tiles;
    int largeur;
    int hauteur;
    int *ile;
    int *vu;
} Carte;

typedef struct {
    float tauxSpawnEnnemi;
    float tauxSpawnObstacle;
    int modeDifficulte;
} Parametres;

typedef enum {
    QUETE_NON_DEMARREE,
    QUETE_EN_COURS,
    QUETE_TERMINEE
} EtatQuete;

typedef struct {
    char titre[100];
    char description[256];
    int bossCount;
    int bossTotal;
    EtatQuete etat;
    int recompenseXP;
} Quete;

typedef struct Coffre {
    int x;
    int y;
    Item loot;
    struct Coffre *suivant;
} Coffre;

typedef struct {
    Coffre *premier;
} ListeCoffres;

#endif
