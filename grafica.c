#include <SDL2/SDL.h>
#include <stdio.h>
#include "lineas.h"

static SDL_Window *ventana;
static SDL_Surface *superficie;
static int cerrar;
static Uint32 color_actual;
static int animar;
static double tiempo_pausas;

static void plot_grafico(long x, long y,
                         unsigned char *framebuffer, size_t lado) {
    (void)framebuffer;

    SDL_Event evento;

    while (SDL_PollEvent(&evento)) {

        if (evento.type == SDL_QUIT) {

            cerrar = 1;

        }
    }

    if (cerrar || x < 0 || y < 0 || (size_t)x >= lado || (size_t)y >= lado) {

        return;

    }

    SDL_Rect pixel = {(int)x, (int)y, 1, 1};

    SDL_FillRect(superficie, &pixel, color_actual);
    SDL_UpdateWindowSurfaceRects(ventana, &pixel, 1);

    if (animar) {

        double inicio_pausa = tiempo_ms();
        SDL_Delay(15);
        tiempo_pausas += tiempo_ms() - inicio_pausa;

    }

}

static double medir_dibujo(
    const struct Linea *tabla, long lineas, size_t lado, long veces,
    void (*algoritmo)(long, long, long, long, unsigned char *, size_t,
                      void (*)(long, long, unsigned char *, size_t))) {

        tiempo_pausas = 0.0;
    double inicio = tiempo_ms();

    for (long rep = 0; rep < veces && !cerrar; rep++) {

        animar = (rep == 0);

        for (long i = 0; i < lineas && !cerrar; i++) {

            algoritmo(tabla[i].x0, tabla[i].y0,
                      tabla[i].x1, tabla[i].y1,
                      NULL, lado, plot_grafico);

        }

    }

    animar = 0;

    if (cerrar) {
        
        return -1.0;
    }

    return tiempo_ms() - inicio - tiempo_pausas;

}

int mostrar_grafica(const struct Linea *tabla, long lineas, int lado,
                    long veces, double tiempos_sdl[4]) {
    cerrar = 0;

    for (int i = 0; i < 4; i++) {

        tiempos_sdl[i] = -1.0;

    }

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {

        fprintf(stderr, "Error al iniciar SDL: %s\n", SDL_GetError());
        return 1;

    }

    ventana = SDL_CreateWindow("Fuerza bruta",
                               SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               lado, lado, 0);

    if (ventana == NULL) {

        fprintf(stderr, "Error al abrir la ventana: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;

    }

    superficie = SDL_GetWindowSurface(ventana);

    if (superficie == NULL) {

        fprintf(stderr, "Error al obtener la superficie: %s\n", SDL_GetError());
        SDL_DestroyWindow(ventana);
        SDL_Quit();
        return 1;

    }

    Uint32 negro = SDL_MapRGB(superficie->format, 0, 0, 0);
    SDL_FillRect(superficie, NULL, negro);
    SDL_UpdateWindowSurface(ventana);

    color_actual = SDL_MapRGB(superficie->format, 255, 255, 255);

    printf("Dibujando Fuerza bruta\n");
    fflush(stdout);

    tiempos_sdl[0] = medir_dibujo(tabla, lineas, (size_t)lado, veces,
                                 fuerza_bruta);

    SDL_Event evento;

    if (!cerrar) {

        SDL_SetWindowTitle(ventana, "Fuerza bruta - Espacio para continuar");

        while (!cerrar) {

            if (SDL_WaitEvent(&evento) == 0 || evento.type == SDL_QUIT) {

                cerrar = 1;

            } else if (evento.type == SDL_KEYDOWN &&
                       evento.key.keysym.sym == SDLK_SPACE) {

                break;

            }
        }
    }

    if (!cerrar) {

        SDL_SetWindowTitle(ventana, "Incremental V1");
        color_actual = SDL_MapRGB(superficie->format, 255, 0, 0);

        printf("Dibujando Incremental V1\n");
        fflush(stdout);

        tiempos_sdl[1] = medir_dibujo(tabla, lineas, (size_t)lado, veces,
                                     incremental);

    }

    if (!cerrar) {

        SDL_SetWindowTitle(ventana, "Incremental V1 - Espacio para continuar");

        while (!cerrar) {

            if (SDL_WaitEvent(&evento) == 0 || evento.type == SDL_QUIT) {

                cerrar = 1;

            } else if (evento.type == SDL_KEYDOWN &&
                       evento.key.keysym.sym == SDLK_SPACE) {

                break;

            }
        }
    }

    if (!cerrar) {

        SDL_SetWindowTitle(ventana, "Incremental V2");
        color_actual = SDL_MapRGB(superficie->format, 0, 255, 0);

        printf("Dibujando Incremental V2\n");
        fflush(stdout);

        tiempos_sdl[2] = medir_dibujo(tabla, lineas, (size_t)lado, veces,
                                     incremental_v2);

    }

    if (!cerrar) {

        SDL_SetWindowTitle(ventana, "Incremental V2 - Espacio para continuar");

        while (!cerrar) {

            if (SDL_WaitEvent(&evento) == 0 || evento.type == SDL_QUIT) {

                cerrar = 1;

            } else if (evento.type == SDL_KEYDOWN &&
                       evento.key.keysym.sym == SDLK_SPACE) {

                break;

            }
        }
    }

    if (!cerrar) {

        SDL_SetWindowTitle(ventana, "Bresenham");
        color_actual = SDL_MapRGB(superficie->format, 0, 128, 255);

        printf("Dibujando Bresenham\n");
        fflush(stdout);

        tiempos_sdl[3] = medir_dibujo(tabla, lineas, (size_t)lado, veces,
                                     bresenham);

    }

    while (!cerrar && SDL_WaitEvent(&evento)) {

        if (evento.type == SDL_QUIT) {

            cerrar = 1;

        }
    }

    SDL_DestroyWindow(ventana);
    SDL_Quit();

    return 0;

}