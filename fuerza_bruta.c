#include <stdio.h>
#include <math.h>
#include <stdlib.h>

void fuerza_bruta(long x0, long y0, long x1, long y1) {

    if (x0 == x1) {

        if (y0 > y1) {
            
            long temporal = y0;

            y0 = y1;

            y1 = temporal;

        }
    
        for (long y = y0; y <= y1; y++) {

            printf("(%ld, %ld)\n", x0, y);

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

            printf("(%ld, %ld)\n", x_pixel, y);
            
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

    double m = (double)(y1-y0)/(x1-x0);

    for (long x = x0; x <= x1; x++) {

        double y = y0 + m*(x - x0);

        long y_pixel = lround(y);

        printf("(%ld, %ld)\n", x, y_pixel);

    }

}