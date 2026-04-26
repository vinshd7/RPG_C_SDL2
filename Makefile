# Le nom de l'exe
EXEC = game

# Compilateur et options
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude

# Detection des libs SDL2 via pkg-config (macOS Apple Silicon, Intel, Linux).
# Fallback sur le prefixe Homebrew puis sur les chemins systeme par defaut.
SDL_PKGS = sdl2 SDL2_image SDL2_ttf

ifeq ($(OS), Windows_NT)
	# MinGW : SDL2 fournit ses headers dans <SDL2/...> et lie via -lSDL2main
	SDL_CFLAGS =
	SDL_LIBS = -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf
else
	SDL_CFLAGS := $(shell pkg-config --cflags $(SDL_PKGS) 2>/dev/null)
	SDL_LIBS := $(shell pkg-config --libs $(SDL_PKGS) 2>/dev/null)

	ifeq ($(strip $(SDL_LIBS)),)
		BREW_PREFIX := $(shell brew --prefix 2>/dev/null)
		ifneq ($(BREW_PREFIX),)
			SDL_CFLAGS = -I$(BREW_PREFIX)/include
			SDL_LIBS = -L$(BREW_PREFIX)/lib -lSDL2 -lSDL2_image -lSDL2_ttf
		else
			SDL_LIBS = -lSDL2 -lSDL2_image -lSDL2_ttf
		endif
	endif
endif

CFLAGS  += $(SDL_CFLAGS)
LDFLAGS = $(SDL_LIBS) -lm

# Les repertoires
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj

# Fichiers sources et objets
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)/*.o $(EXEC)

re: clean all

.PHONY: all clean re
