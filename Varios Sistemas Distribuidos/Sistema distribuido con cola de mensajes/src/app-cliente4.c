#include <stdio.h>
#include <unistd.h>
#include "claves.h"
int main (int argc, char **argv)
{
    destroy();

    int key = 5;
    char *v1 = "ejemplo de valor 1";
    double v2[] = {2.3, 0.5, 23.45};
    struct Coord v3;
    v3.x = 10;
    v3.y = 5;
    int err1 = set_value(key, v1, 3, v2, v3);
    if (err1 == -1) {
        printf("Error al insertar la tupla\n");
    }

    char value1[256];
    int N_value2;
    double V_value2[32];
    struct Coord value3;
    int a = 1;
    while (1){
        sleep(1); //Para evitar sobrepoblar la cola
        int err = get_value(key, value1, &N_value2, V_value2, &value3);
        if (err == 0) {
            printf("\nIT Nº%d ", a);
            a += 1;
            printf(" CLAVE Nº%d ", key);
            printf(" Cadena: %s ", value1);
            printf(" Dimensión del vector: %d ", N_value2);
            printf(" Componentes del vector: ");
            for (int i = 0; i < N_value2; i++) {
                printf("%.2f ", V_value2[i]);
            }
            printf(" Coordenadas: (%d, %d) ", value3.x, value3.y);
        }    
        else {
            printf("\nError: No se encontró la clave %d", key);
        }
    }

    destroy();
}