#include <stdint.h>
#include <stdlib.h>
#include "lineas.h"

static void intercambiar(long *a, long *b) {

    long temporal = *a;
    *a = *b;
    *b = temporal;
}

void bresenham(long x0, long y0, long x1, long y1,
               unsigned char *framebuffer, size_t lado,
               void (*plot)(long, long, unsigned char *, size_t)) {

    int ejes_intercambiados = labs(y1 - y0) > labs(x1 - x0);

    if (ejes_intercambiados) {

        intercambiar(&x0, &y0);
        intercambiar(&x1, &y1);

    }

    if (x0 > x1) {

        intercambiar(&x0, &x1);
        intercambiar(&y0, &y1);

    }

    int64_t dx = (int64_t)x1 - x0;
    int64_t dy = labs(y1 - y0);
    long paso_y = y1 >= y0 ? 1 : -1;
    int64_t d = 2 * dy - dx;

    long x = x0;
    long y = y0;

    for (;;) {

        if (ejes_intercambiados) {

            plot(y, x, framebuffer, lado);

        } else {

            plot(x, y, framebuffer, lado);

        }

        if (x == x1) {

            break;

        }

        x++;

        if (d > 0 || (d == 0 && paso_y > 0)) {

            y += paso_y;
            d += 2 * (dy - dx);

        } else {

            d += 2 * dy;
            
        }
    }
}