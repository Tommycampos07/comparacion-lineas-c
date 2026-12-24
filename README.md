# Comparación de algoritmos de dibujo de líneas

Programa en C que compara cuatro algoritmos de dibujo de líneas rectas: fuerza
bruta, incremental V1, incremental V2 y Bresenham por punto medio. El proyecto
se compiló y probó en Ubuntu nativo con SDL2.

## Requisitos

- GCC y Make.
- `pkg-config` y el paquete de desarrollo de SDL2 (`libsdl2-dev`).
- Una sesión gráfica para abrir la ventana SDL2.

## Compilación y ejecución

Desde la carpeta del proyecto, ejecutá:

```bash
make
./lineas 500 2 1
```

El programa recibe tres argumentos:

```text
./lineas <resolucion> <lineas> <veces>
```

| Argumento | Descripción |
| --- | --- |
| `resolucion` | Ancho y alto, en píxeles, de la imagen y la ventana cuadradas. |
| `lineas` | Cantidad de segmentos que se generan. |
| `veces` | Cantidad de veces que cada algoritmo recorre la tabla completa en cada modo. |

El ejemplo abre una ventana de 500 × 500 píxeles y dibuja dos segmentos
una vez por algoritmo y modo. Para reconstruir el ejecutable desde cero,
usá `make clean && make`.

Al iniciar, el programa usa la hora como semilla para generar una tabla de
segmentos con extremos pseudoaleatorios dentro de la resolución. Los cuatro
algoritmos reutilizan esa misma tabla en todos los modos y repeticiones.
Las coordenadas se muestran en la terminal.

## Modos de ejecución

- **Plot vacío.** Cada algoritmo calcula los píxeles de los segmentos y
  llama a una función `plot` vacía.
- **PPM.** En cada repetición se limpia el framebuffer, se dibujan los
  segmentos en memoria y se guarda la imagen en formato P3. Cada algoritmo
  sobrescribe su propio archivo, por lo que al final quedan cuatro imágenes
  en la carpeta actual: `fuerza_bruta.ppm`, `incremental.ppm`,
  `incremental_v2.ppm` y `bresenham.ppm`.
- **SDL2.** Los segmentos se dibujan píxel por píxel en una sola ventana.
  Fuerza bruta se muestra en blanco, incremental V1 en rojo, incremental V2
  en verde y Bresenham en azul. La consola anuncia cada algoritmo al
  comenzar su dibujo.

### Controles de la ventana

El primer algoritmo empieza al abrir la ventana. Cuando el título indique
**Espacio para continuar**, presioná **Espacio** con la ventana activa.
Los píxeles del algoritmo anterior se conservan al pasar al siguiente.
Cerrá la ventana después del dibujo azul para ver la tabla de tiempos.

## Medición de tiempos

Al terminar, el programa imprime 12 tiempos acumulados en milisegundos.
Cada valor corresponde a todas las repeticiones de un algoritmo en un modo.

| Modo | Qué mide |
| --- | --- |
| Plot vacío | El recorrido de los segmentos y el cálculo de sus píxeles con la función `plot` vacía. |
| PPM | La limpieza del framebuffer, el dibujo en memoria y la escritura y cierre del archivo en cada repetición. |
| SDL | El dibujo y la actualización de la ventana por píxel. Se descuentan las demoras de animación de la primera repetición y se excluyen las pausas de teclado. |

## Pruebas realizadas

- Compilación desde cero en Ubuntu nativo con `make clean && make`.
- Coincidencia byte por byte de los cuatro archivos PPM en corridas con
  `200 10 3`, `31 2 1`, `300 4 2`, `64 25 5`, `200 6 2` y `500 2 1`.
- Prueba dirigida con segmentos horizontales, verticales, de pendiente
  positiva y negativa, con pendientes pronunciadas y extremos invertidos.
- Caso de un solo píxel con `1 1 1`. Los cuatro archivos PPM contenían un
  píxel blanco. La comparación se hizo después de interrumpir la ventana SDL.
- Empate de redondeo en el segmento `(0, 1) → (12, 0)`. Los cuatro
  algoritmos eligieron el píxel `(6, 1)` en la columna del empate.
- Rechazo de argumentos faltantes, resolución cero, cantidad de líneas cero
  y repeticiones no numéricas.
- Verificación de los cuatro colores, las pausas con Espacio, la
  conservación del dibujo anterior y los 12 tiempos al cerrar la ventana.

Para comprobar la coincidencia de los PPM de una misma corrida, ejecutá
lo siguiente después de cerrar la ventana:

```bash
cmp fuerza_bruta.ppm incremental.ppm &&
cmp fuerza_bruta.ppm incremental_v2.ppm &&
cmp fuerza_bruta.ppm bresenham.ppm &&
echo "Los cuatro PPM coinciden"
```