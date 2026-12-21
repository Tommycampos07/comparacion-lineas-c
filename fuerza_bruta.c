#include <math.h>
#include <stdlib.h>

static void plot(long x, long y, unsigned char *framebuffer, size_t lado) {

    if (x < 0 || y < 0 || (size_t)x >= lado || (size_t)y >= lado) {

        return;

    }

    size_t posicion = (size_t)y * lado + (size_t)x;

    framebuffer[posicion] = 255;

}

void fuerza_bruta(long x0, long y0, long x1, long y1,
                  unsigned char *framebuffer, size_t lado) {

    if (x0 == x1) {

        if (y0 > y1) {

            long temporal = y0;

            y0 = y1;
            y1 = temporal;

        }

        for (long y = y0; y <= y1; y++) {

            plot(x0, y, framebuffer, lado);

        }

        return;
    }

    if (labs(y1 - y0) > labs(x1 - x0)) {

        if (y0 > y1) {

            long temporal = y0;

            y0 = y1;
            y1 = temporal;

            temporal = x0;

            x0 = x1;
            x1 = temporal;

        }

        double cambio_x_por_y = (double)(x1 - x0) / (y1 - y0);

        for (long y = y0; y <= y1; y++) {

            double x = x0 + cambio_x_por_y * (y - y0);

            long x_pixel = lround(x);

            plot(x_pixel, y, framebuffer, lado);

        }

        return;
    }

    if (x0 > x1) {

        long temporal = x0;

        x0 = x1;
        x1 = temporal;

        temporal = y0;

        y0 = y1;
        y1 = temporal;

    }

    double m = (double)(y1 - y0) / (x1 - x0);

    for (long x = x0; x <= x1; x++) {

        double y = y0 + m * (x - x0);

        long y_pixel = lround(y);

        plot(x, y_pixel, framebuffer, lado);

    }

}