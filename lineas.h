#ifndef LINEAS_H
#define LINEAS_H

#include <stddef.h>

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

int mostrar_grafica(const struct Linea *tabla, long lineas, int lado);

#endif