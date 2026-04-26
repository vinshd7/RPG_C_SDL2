# RPG en C - Jeu de Rôle Terminal (SDL2)

[![C](https://img.shields.io/badge/C-17-blue.svg)](https://en.cppreference.com/w/c/)
[![SDL2](https://img.shields.io/badge/SDL2-2.0-green.svg)](https://www.libsdl.org/)
[![ESGI](https://img.shields.io/badge/ESGI-C%20avanc%C3%A9-orange.svg)](https://www.esgi.fr/)

## Contexte

Projet réalisé dans le cadre du cours **"C Avancé"** à l'ESGI.
RPG est un jeu de rôle 2D complet en C pur, utilisant **SDL2** pour le rendu graphique, 
avec un système de combat au tour par tour, des quêtes, des objets et un monde 
à explorer sur une grille hexagonale.

## Objectif Principal

Développer un prototype de jeu de rôle orienté terminal/SDL2 démontrant la maîtrise
du **langage C** et des concepts de programmation avancés :
- Gestion de mémoire manuelle avec allocation dynamique
- Programmation objet en C (structures avec pointeurs de fonction)
- Systèmes de jeu complexes (combats, inventaire, quêtes)
- Rendu graphique 2D avec SDL2

## Architecture du Projet

```
RPGC/
├── main.c                          # Point d'entrée principal
├── Makefile                        # Compilation & Build system
├── src/                            # Fichiers sources principaux (.c)
│    ├── game.c                      Moteur de jeu principal
│    ├── menu.c                       Menu UI/UX du jeu
│    ├── character_creation.c         Création de personnage (classes, Stats)
│    ├── combat.c                     Système de combat au tour par tour
│    ├── carte.c                      Génération & Rendu de la carte
│    ├── jeu.c                        Logique du joueur & Entité principale
│    ├── pnj.c                        Personnages non-joueurs (PNJs)
│    ├── sorts.c                      Système de sorts magiques
│    ├── inventory.c                  Inventaire & Objets consommables
│    ├── quete.c                      System de quêtes & Objectifs
│    ├── save.c                       Sauvegarde/Chargement de la partie
│    ├── generateur.c                   Génération procédurale (map, donjons)
│    ├── ui.c                         Interface utilisateur SDL2
│    ├── allocation.c                 Fonctions d'allocation/mémory management
│    ├── textures.c                    Gestion des assets graphiques  
│    ├── parametre.c                   Paramètres & Configuration globale
│     └── classes.c                    Définition des classes de personnages
├── include/                         En-têtes publics (.h)
│    ├── structure.h                   Structures principales du jeu
│    ├── adversaire.h                  Déclarations PNJs et bosses
│    ├── allocation.h                  Prototypes d'allocation mémoire
│    ├── carte.h                      Gestion de la grille hexagonale
│     ├── combat.h                     System de combat au tour par tour
│     ├── inventory.h                  Structure inventaires & items 
│     ├── jeu.h                        Logique joueur et entités
│     ├── pnj.h                        PNJs, boss et dialogue
│     ├── sorts.h                      Définitions des sorts magiques
│     ├── save.h                       Gestion du système de sauvegarde
│     ├── generateur.h                 Procédural level design
│     ├── ui.h                         Interface SDL2 & Rendu  
│     └── ...                          Autres en-tètes internes
├── src/                            Bibliothèque de fichiers sources (.o)
├── assets/                        Assets graphiques & Audio du jeu
│    ├── fonts/                      
│     │    └── arial.ttf             Police personnalisée (TrueType)
│     └── textures/                  Sprites et décors  
│           ├── decors/              Tuiles de décor hexagonales 
│           │     ├── arbre.png, cactus.png...   
│           │     ├── eau.png, glace.jpg, lave.png, pierre.png...
│           └── persos/            Personnages sprites (PNG)
│                  ├── boss1.png, boss2.png, boss3.png
│                  ├── guerrier.png, mage.png, pnj.png, sbire*.png   
├── README.md                      Documentation de ce projet
└── Makefile                       Build system pour compilation C
```

## Fonctionnalités du Jeu

### Système de Combat  
- **Combats au tour par tour** : Attaques physiques et sorts magiques  
- **2 classes de personnage** : Guerrier et Mage
- **Système de mana et HP** : Gestion des points de vie et mana  
- **Ennemis variés** : Monstres classiques (sbières) + 3 Boss finaux  

### Monde & Exploration 
- **Grille orthogonale** à tuiles colorées
- **Mini-map intégrée** affichant la position du joueur et les zones explorées
- **Carte complète en grand format** consultable pendant l’exploration
- **Brouillard de guerre** masquant les zones de la carte qui n’ont pas encore été découvertes
- **Objets collectables** : Coffres, items d'inventaire et consommables  
- **Quêtes objectives** : Objectif principal "Tue [Nom du Boss]"  
- Sauvegarde/Rechargement de partie (save/load system) 

### Interfaces
- Menu Principal interactif (Nouvelle Partie / Charger la partie)
- Interface Combat SDL2 (HP bars, choix d'actions et messages texte)  
- Système d'inventaire et d'objets consommables  

## Stack Technique

| Composant | Technologie | 
|-----------|-------------|
| Langage | **C17** (Standard ANSI C avec extensions modernes) |
| Graphismes | **SDL2** (rendu 2D, Sprites + Fonts) |
| Audio/Musique | SDL2_mixer (préparé pour sons et musiques) |
| Compilation | GCC via Makefile |
| Système de sauvegarde | Fichiers binaires .dat ou .sav |

## Installation & Compilation

### macOS
```bash
# Installer SDL2 via Homebrew
brew install sdl2 sdl2_image sdl2_ttf

# Compiler et lancer le jeu
make
./game
```

### Windows (MinGW/MSYS2)
```bash
# Installer SDL2 via MSYS2 (MinGW 64-bit)
pacman -S mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_image mingw-w64-x86_64-SDL2_ttf

# Compiler et lancer le jeu
make
./game.exe
```

### Linux
```bash
# Installer SDL2 via apt
sudo apt install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev

# Compiler et lancer le jeu
make
./game
```

### Commandes Makefile Disponibles
| Commande | Description |
|----------|-------------|
| `make` | Compile tous les fichiers `.c` en executable `game` |
| `make clean` | Supprime les objets compilés (obj/*.o + game) |
| `make re` | Nettoyage puis recompilation complète |

## Structure du Code
Ce projet suit une architecture modulaire propre :
1. **Moteur principal** (`main.c`, `game.c`) → Gestion de la boucle événementielle SDL2 
2. **Systèmes de jeu** (`combat.c`, `save.c`, `inventaire.c`, ...) 
3. **Graphismes & Interface** (`ui.c`, `textures.c`)
4. **Contenu du jeu** (`carte.c`, `generation.c`, `sorts.c`, `pnj.c`)

## Screenshots

| Menu | Dialogue intro |
|------|----------------|
| ![Menu](screenshots/menu.png) | ![Dialogue intro](screenshots/Dialogue_intro.png) |

| Scène de combat | Scène de combat (vue 2) | Dernière île (vue 2) |
|-----------------|-------------|-------------|
| ![Combat](screenshots/Scene_combat.png) | ![Île](screenshots/Ile_2.png) | ![Île](screenshots/ile_3.png) |
