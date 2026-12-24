CC = gcc
CFLAGS = -Wall -Wextra
SDL_CFLAGS = $(shell pkg-config --cflags sdl2)
SDL_LIBS = $(shell pkg-config --libs sdl2)

FUENTES = main.c fuerza_bruta.c incremental.c incremental_v2.c bresenham.c grafica.c

.PHONY: all clean

all: lineas

lineas: $(FUENTES) lineas.h
	$(CC) $(CFLAGS) $(SDL_CFLAGS) $(FUENTES) -o lineas $(SDL_LIBS) -lm

clean:
	rm -f lineas