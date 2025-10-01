#include <stdio.h>
#include "claves.h"
int main (int argc, char **argv)
{
    printf("hola\n");
    int key = 4;
    char *v1 = "ejemplo de valor 1";
    double v2[] = {2.3, 0.5, 23.45};
    struct Coord v3;
    v3.x = 10;
    v3.y = 5;
    printf("hola1\n");
    int err = set_value(key, v1, 3, v2, v3);
    printf("err\n%d", err);
    if (err == -1) {
        printf("Error al insertar la tupla\n");
    }
    printf("hola2\n");
    char value1[256];  // Espacio para la cadena (255 caracteres máximo)
    int N_value2;      // Dimensión del vector
    double V_value2[32];  // Espacio para el vector de valores (hasta 32 componentes)
    struct Coord value3;

    int err2 = get_value(key, value1, &N_value2, V_value2, &value3);
    if (err2 == -1) {
      printf("Error al imprimir la tupla\n");
    }
    if (err2 == 0) {
        printf("Cadena: %s\n", value1);
        printf("Dimensión del vector: %d\n", N_value2);
        printf("Componentes del vector: ");
        for (int i = 0; i < N_value2; i++) {
            printf("%.2f ", V_value2[i]);
        }
        printf("\n");
        printf("Coordenadas: (%d, %d)\n", value3.x, value3.y);
    } else {
        printf("Error: No se encontró la clave %d\n", key);
      }
    return 0;
}