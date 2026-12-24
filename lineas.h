#ifndef LINEAS_H
#define LINEAS_H

#include <stddef.h>
#include <math.h>
#include <stdint.h>

struct Linea {

    long x0;
    long y0;
    long x1;
    long y1;

};

void fuerza_bruta(long x0, long y0, long x1, long y1,
                  unsigned char *framebuffer, size_t lado,
                  void (*plot)(long, long, unsigned char *, size_t));

void incremental(long x0, long y0, long x1, long y1,
                 unsigned char *framebuffer, size_t lado,
                 void (*plot)(long, long, unsigned char *, size_t));

void incremental_v2(long x0, long y0, long x1, long y1,
                    unsigned char *framebuffer, size_t lado,
                    void (*plot)(long, long, unsigned char *, size_t));

void bresenham(long x0, long y0, long x1, long y1,
               unsigned char *framebuffer, size_t lado,
               void (*plot)(long, long, unsigned char *, size_t));

double tiempo_ms(void);

int mostrar_grafica(const struct Linea *tabla, long lineas, int lado,
                    long veces, double tiempos_sdl[4]);

static inline long redondear_coordenada(double valor, long inicio, long delta,
                                 long i, long pasos) {
    if (pasos % 2 == 0) {

        int64_t numerador = (int64_t)inicio * pasos + (int64_t)i * delta;

        if (numerador % pasos == pasos / 2) {

            return (long)(numerador / pasos + 1);

        }

    }

    return lround(valor);
}

#endif