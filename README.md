# comparacion-lineas-c

En el presente proyecto vamos a comparar los algoritmos de fuerza bruta, incremental, una 2da version de incremental, Bresenham (Punto medio) y otro de Bresenham hecho en asm.

## Estado actual

El programa recibe la resolución, la cantidad de líneas y la cantidad de repeticiones como argumentos. Genera una tabla de segmentos con extremos pseudoaleatorios y reutiliza esa misma tabla para los tres modos implementados de fuerza bruta.

- `fuerza_bruta.ppm` guarda la imagen final en formato PPM (P3).
- La ventana SDL2 muestra cómo se construyen los segmentos píxel por píxel.
- El modo con `plot` vacío recorre la tabla y calcula los píxeles sin guardarlos ni mostrarlos.

Se probó en Ubuntu nativo que el archivo PPM y la ventana muestran los mismos segmentos. En esta versión, cada salida recorre la tabla una vez. El argumento de repeticiones se valida y se imprime, y se incorporará al ejecutar las mediciones.

## Compilación y ejecución

Se necesita GCC, `pkg-config` y el paquete de desarrollo `libsdl2-dev`.

Desde la carpeta del proyecto:

```bash
gcc -Wall -Wextra main.c fuerza_bruta.c grafica.c -o lineas \
    $(pkg-config --cflags --libs sdl2) -lm
./lineas 200 2 3
```

Los argumentos del ejemplo son una resolución de 200 × 200 píxeles, dos segmentos y tres repeticiones solicitadas. El programa guarda `fuerza_bruta.ppm` en la carpeta actual y abre la ventana de dibujo. Para volver a la terminal, cerrá la ventana con la X.

## Pendientes

- Implementar incremental, incremental V2 y Bresenham en archivos separados.
- Comparar los píxeles de los cuatro algoritmos usando la misma tabla.
- Integrar los colores por algoritmo y la pausa por teclado entre ellos, conservando el dibujo en la ventana.
- Aplicar las repeticiones y presentar los 12 tiempos de ejecución.
- Agregar el Makefile y preparar la entrega.
