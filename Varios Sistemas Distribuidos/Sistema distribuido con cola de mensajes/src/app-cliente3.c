#include <stdio.h>
#include <unistd.h>
#include "claves.h"
int main (int argc, char **argv)
{
    destroy();

    int key = 4;
    char *v1 = "ejemplo de valor 1";
    double v2[] = {2.3, 0.5, 23.45};
    struct Coord v3;
    v3.x = 10;
    v3.y = 5;
    int err1 = set_value(key, v1, 3, v2, v3);
    if (err1 == -1) {
        printf("Error al insertar la tupla\n");
    }

    while (1){
        sleep(1); //Para evitar sobrepoblar la cola
        int key = 4;
        char *v1 = "LA VIDA ES BELLA";
        double v2[] = {3.1, 100.5, 23.69, 9};
        struct Coord v3;
        v3.x = 345;
        v3.y = 2;
        int err = modify_value(key, v1, 4, v2, v3);
        if (err == -1) {
            printf("Error al modificar la tupla\n");
        }
        else if (err == 0) {
            printf("Bien\n");
        }
        else{
            printf("Error\n"); 
        }
    }

    destroy();
}