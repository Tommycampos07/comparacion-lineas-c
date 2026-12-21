#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdint.h>

struct Linea {

    long x0;

    long y0;

    long x1;

    long y1;

};

void fuerza_bruta(long x0, long y0, long x1, long y1);

int main(int argc, char *argv[]) {

    //printf("Cantidad = %d\n", argc);
    //printf("Programa = %s\n", argv[0]);

    if (argc != 4) {

        printf("Uso: ./lineas <resolucion> <lineas> <veces>\n");

        return 1;

    }

    char *fin;

    errno = 0;

    long resolucion = strtol(argv[1], &fin, 10);

    if (errno == ERANGE) {

        printf("Resolucion fuera de rango\n");

        return 1;

    }

    if (*fin != '\0') {

        printf("Resolucion invalida\n");

        return 1;

    }

    if (resolucion <= 0) {

        printf("La resolucion tiene que ser mayor a 0\n");

        return 1;

    }

    printf("Resolucion = %ld\n", resolucion);

    errno = 0;

    long lineas = strtol(argv[2], &fin, 10);

    if (errno == ERANGE) {

        printf("Cantidad de lineas fuera de rango\n");

        return 1;

    }

    if (*fin != '\0') {

        printf("Cantidad de lineas invalida\n");

        return 1;

    }

    if (lineas <= 0) {

        printf("La cantidad de lineas tiene que ser mayor a 0\n");

        return 1;

    }

    printf("Lineas = %ld\n", lineas);

    errno = 0;

    long veces = strtol(argv[3], &fin, 10);

    if (errno == ERANGE) {

        printf("Cantidad de repeticiones fuera de rango\n");

        return 1;

    }

    if (*fin != '\0') {

        printf("Cantidad de repeticiones invalida\n");

        return 1;

    }

    if (veces <= 0) {

        printf("La cantidad de repeticiones tiene que ser mayor a 0\n");

        return 1;

    }

    printf("Veces = %ld\n", veces);

    if ((uintmax_t)lineas > SIZE_MAX / sizeof(struct Linea)) {

        printf("La cantidad de lineas es demasiado grande\n");

        return 1;

    }

    struct Linea *tabla = malloc((size_t)lineas * sizeof(struct Linea));

    if (tabla == NULL) {

        printf("No se pudo reservar memoria para las lineas\n");

        return 1;

    }

    for (long i = 0; i < lineas; i++) {

        tabla[i].x0 = rand() % resolucion;

        tabla[i].y0 = rand() % resolucion;

        tabla[i].x1 = rand() % resolucion;

        tabla[i].y1 = rand() % resolucion;

    }

        for (long i = 0; i < lineas; i++) {

        printf("(%ld, %ld) -> (%ld, %ld)\n",

               tabla[i].x0, tabla[i].y0, tabla[i].x1, tabla[i].y1);

        fuerza_bruta(tabla[i].x0, tabla[i].y0, tabla[i].x1, tabla[i].y1);

    }

    // Varias pruebas de distintas lineas


    //fuerza_bruta(0, 1, 3, 2);
    //fuerza_bruta(2, 0, 2, 4);
    //fuerza_bruta(2, 4, 2, 0);
    //fuerza_bruta(3, 2, 0, 1);
    //fuerza_bruta(0, 0, 1, 3);
    //fuerza_bruta(1, 3, 0, 0);
    //fuerza_bruta(0, 3, 1, 0);

    free(tabla);

    return 0;
}




//    struct Linea tabla[2];
//
//    tabla[0].x0 = 0;
//    tabla[0].y0 = 1;
//
//    tabla[0].x1 = 4;
//    tabla[0].y1 = 3;
//
//    tabla[1].x0 = 2;
//    tabla[1].y0 = 0;
//    tabla[1].x1 = 2;
//    tabla[1].y1 = 4;
//
//    for (int i = 0; i < 2; i++) {
//
//        printf("(%ld, %ld) -> (%ld, %ld)\n",
//                tabla[i].x0, tabla[i].y0, tabla[i].x1, tabla[i].y1);
//
//    };
//
//    return 0;
//}