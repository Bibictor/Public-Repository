#include <stdio.h>
#include <unistd.h>
#include "claves.h"
int main (int argc, char **argv)
{
    int key = 4;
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