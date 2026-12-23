#include <SDL2/SDL.h>
#include <stdio.h>
#include "lineas.h"

static SDL_Window *ventana;
static SDL_Surface *superficie;
static int cerrar;
static Uint32 color_actual;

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
    SDL_Delay(15);
}

int mostrar_grafica(const struct Linea *tabla, long lineas, int lado) {
    cerrar = 0;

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

    for (long i = 0; i < lineas && !cerrar; i++) {
        fuerza_bruta(tabla[i].x0, tabla[i].y0,
                     tabla[i].x1, tabla[i].y1,
                     NULL, (size_t)lado, plot_grafico);
    }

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
        SDL_SetWindowTitle(ventana, "Incremental");
        color_actual = SDL_MapRGB(superficie->format, 255, 0, 0);

        for (long i = 0; i < lineas && !cerrar; i++) {
            incremental(tabla[i].x0, tabla[i].y0,
                        tabla[i].x1, tabla[i].y1,
                        NULL, (size_t)lado, plot_grafico);
        }
    }

        if (!cerrar) {
        SDL_SetWindowTitle(ventana, "Incremental - Espacio para continuar");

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

        for (long i = 0; i < lineas && !cerrar; i++) {

            incremental_v2(tabla[i].x0, tabla[i].y0,
                           tabla[i].x1, tabla[i].y1,
                           NULL, (size_t)lado, plot_grafico);

        }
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

        printf("Dibujando Bresenham\n");

        color_actual = SDL_MapRGB(superficie->format, 0, 128, 255);

        for (long i = 0; i < lineas && !cerrar; i++) {

            bresenham(tabla[i].x0, tabla[i].y0,
                      tabla[i].x1, tabla[i].y1,
                      NULL, (size_t)lado, plot_grafico);

        }
        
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