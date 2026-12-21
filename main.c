#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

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

    return 0;
}