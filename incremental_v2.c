#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include "lineas.h"

void incremental_v2(long x0, long y0, long x1, long y1,
                    unsigned char *framebuffer, size_t lado,
                    void (*plot)(long, long, unsigned char *, size_t)) {

    long dx = x1 - x0;
    long dy = y1 - y0;

    long pasos = labs(dx);
    if (labs(dy) > pasos) {

        pasos = labs(dy);

    }

    if (pasos == 0) {

        plot(x0, y0, framebuffer, lado);
        return;

    }

    double paso_x = (double)dx / pasos;
    double paso_y = (double)dy / pasos;

    double x = x0;
    double y = y0;

    for (long i = 0; i <= pasos; i++) {

        long x_pixel = redondear_coordenada(x, x0, dx, i, pasos);
        long y_pixel = redondear_coordenada(y, y0, dy, i, pasos);
        plot(x_pixel, y_pixel, framebuffer, lado);

        x += paso_x;
        y += paso_y;

    }

}