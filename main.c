#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdint.h>
#include <limits.h>
#include <string.h>
#include "lineas.h"

static void plot_framebuffer(long x, long y,
                  unsigned char *framebuffer, size_t lado) {

    if (x < 0 || y < 0 || (size_t)x >= lado || (size_t)y >= lado) {

        return;
    }    

    size_t posicion = (size_t)y * lado + (size_t)x;

    framebuffer[posicion] = 255;

}

static void plot_vacio(long x, long y,
                       unsigned char *framebuffer, size_t lado) {

    (void)x;
    (void)y;
    (void)framebuffer;
    (void)lado;

}

static int guardar_ppm(const char *nombre,
                       unsigned char *framebuffer, size_t lado) {

    FILE *imagen = fopen(nombre, "w");

    if (imagen == NULL) {

        perror("No se pudo abrir la imagen");

        return 1;

    }

    fprintf(imagen, "P3\n%zu %zu\n255\n", lado, lado);

    for (size_t y = 0; y < lado; y++) {

        for (size_t x = 0; x < lado; x++) {

            size_t posicion = y * lado + x;
            unsigned valor = framebuffer[posicion];

            fprintf(imagen, "%u %u %u ", valor, valor, valor);

        }

        fprintf(imagen, "\n");

    }

    int error = ferror(imagen);

    if (fclose(imagen) == EOF || error) {

        printf("No se pudo guardar %s\n", nombre);

        return 1;

    }

    printf("Imagen guardada en %s\n", nombre);

    return 0;

}

int main(int argc, char *argv[]) {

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

    if (resolucion > INT_MAX) {

        printf("La resolucion es demasiado grande para la ventana\n");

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

    if ((uintmax_t)resolucion > SIZE_MAX / (uintmax_t)resolucion) {

        printf("La resolucion es demasiado grande para el framebuffer\n");

        free(tabla);

        return 1;

    }

    size_t lado = (size_t)resolucion;

    unsigned char *framebuffer = calloc(lado * lado, sizeof *framebuffer);

    if (framebuffer == NULL) {

        printf("No se pudo reservar el framebuffer\n");

        free(tabla);

        return 1;

    }

     // Fuerza bruta con plot vacio

    for (long i = 0; i < lineas; i++) {

        fuerza_bruta(tabla[i].x0, tabla[i].y0,
                     tabla[i].x1, tabla[i].y1,
                     NULL, lado, plot_vacio);

    }

    printf("Fuerza bruta con plot vacio completada\n");

    // Incremental con plot vacio

    for (long i = 0; i < lineas; i++) {

        incremental(tabla[i].x0, tabla[i].y0,
                    tabla[i].x1, tabla[i].y1,
                    NULL, lado, plot_vacio);

    }

    printf("Incremental con plot vacio completado\n");

    for (long i = 0; i < lineas; i++) {

        incremental_v2(tabla[i].x0, tabla[i].y0,
                       tabla[i].x1, tabla[i].y1,
                       NULL, lado, plot_vacio);

    }

    printf("Incremental V2 con plot vacio completado\n");

    for (long i = 0; i < lineas; i++) {

        bresenham(tabla[i].x0, tabla[i].y0,
                  tabla[i].x1, tabla[i].y1,
                  NULL, lado, plot_vacio);
                  
    }

    printf("Bresenham con plot vacio completado\n");

    // Fuerza bruta en framebuffer

    for (long i = 0; i < lineas; i++) {

        printf("(%ld, %ld) -> (%ld, %ld)\n",
               tabla[i].x0, tabla[i].y0,
               tabla[i].x1, tabla[i].y1);

        fuerza_bruta(tabla[i].x0, tabla[i].y0,
                     tabla[i].x1, tabla[i].y1,
                     framebuffer, lado, plot_framebuffer);

    }

    if (guardar_ppm("fuerza_bruta.ppm", framebuffer, lado) != 0) {

        free(framebuffer);
        free(tabla);

        return 1;

    }

    // Limpiar el framebuffer

    memset(framebuffer, 0, lado * lado);

    // Incremental en framebuffer

    for (long i = 0; i < lineas; i++) {

        incremental(tabla[i].x0, tabla[i].y0,
                    tabla[i].x1, tabla[i].y1,
                    framebuffer, lado, plot_framebuffer);

    }

    if (guardar_ppm("incremental.ppm", framebuffer, lado) != 0) {

        free(framebuffer);
        free(tabla);

        return 1;

    }

        memset(framebuffer, 0, lado * lado);

    for (long i = 0; i < lineas; i++) {
        incremental_v2(tabla[i].x0, tabla[i].y0,
                       tabla[i].x1, tabla[i].y1,
                       framebuffer, lado, plot_framebuffer);
    }

    if (guardar_ppm("incremental_v2.ppm", framebuffer, lado) != 0) {

        free(framebuffer);
        free(tabla);
        return 1;

    }

    memset(framebuffer, 0, lado * lado);

    for (long i = 0; i < lineas; i++) {

        bresenham(tabla[i].x0, tabla[i].y0,
                  tabla[i].x1, tabla[i].y1,
                  framebuffer, lado, plot_framebuffer);
                  
    }

    if (guardar_ppm("bresenham.ppm", framebuffer, lado) != 0) {
        free(framebuffer);
        free(tabla);
        return 1;
    }

    free(framebuffer);

    int resultado = mostrar_grafica(tabla, lineas, (int)resolucion);

    free(tabla);

    return resultado;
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