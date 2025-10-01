#include <stdio.h>
#include "claves.h"
int main (int argc, char **argv)
{
    destroy();

    // Creamos 100 tuplas/claves
    for (int key = 1; key <= 100; key++) {
        char v1[255];
        sprintf(v1, "Valor-%d", key);

        double v2[3] = {key * 1.1, key * 2.2, key * 3.3};

        struct Coord v3;
        v3.x = key * 10;
        v3.y = key * 5;

        int err = set_value(key, v1, 3, v2, v3);
        if (err == -1) {
            printf("❌ Error al insertar la tupla con clave %d\n", key);
        } else {
            printf("✅ Tupla insertada: key=%d, v1=%s, v2=[%.2f, %.2f, %.2f], v3=(%d, %d)\n",
                   key, v1, v2[0], v2[1], v2[2], v3.x, v3.y);
        }
    }

    // Buscamos unas tuplas concretas y MODIFICAMOS sus valores
    int tuplas_a_modificar[] = {6, 78, 55};
    int n = sizeof(tuplas_a_modificar) / sizeof(tuplas_a_modificar[0]);

    for (int i = 0; i < n; i++) {
        int key = tuplas_a_modificar[i];
        char *v1 = "Valor-modificado";
        double v2[] = {1.2, 345.6, 78.91, 0};
        struct Coord v3;
        v3.x = key;
        v3.y = key;
        int err = modify_value(key, v1, 4, v2, v3);
        if (err == -1) {
            printf("Error al modificar la tupla\n");
        }
    }

    // Buscamos unas tuplas concretas y OBTENEMOS sus valores
    int tuplas_a_buscar[] = {31, 68, 99, 6, 78, 55};
    int m = sizeof(tuplas_a_buscar) / sizeof(tuplas_a_buscar[0]);

    char value1[256];
    int N_value2;
    double V_value2[32];
    struct Coord value3;

    for (int i = 0; i < m; i++) {
        int key = tuplas_a_buscar[i];
        int err = get_value(key, value1, &N_value2, V_value2, &value3);
        if (err == 0) {
            printf("\nCLAVE Nº%d\n", key);
            printf("Cadena: %s\n", value1);
            printf("Dimensión del vector: %d\n", N_value2);
            printf("Componentes del vector: ");
            for (int i = 0; i < N_value2; i++) {
                printf("%.2f ", V_value2[i]);
            }
            printf("\nCoordenadas: (%d, %d)\n", value3.x, value3.y);
        }    
        else {
            printf("Error: No se encontró la clave %d\n", key);
        }
    }

    printf("\n");

    // Buscamos unas tuplas concretas y las ELIMINAMOS
    int tuplas_a_eliminar[] = {30, 55, 100};
    int x = sizeof(tuplas_a_eliminar) / sizeof(tuplas_a_eliminar[0]);

    for (int i = 0; i < x; i++) {
        int key = tuplas_a_eliminar[i];
        int err = delete_key(key);
        if (err == 0) {
            printf("Éxito eliminando la clave %d\n", key);
        }    
        else  {
            printf("Error al eliminar la clave %d\n", key);
        } 
    }
    
    printf("\n");
    
    // Comprobamos la existencia de unas tuplas concretas
    int tuplas_existentes[] = {31, 68, 99, 6, 78, 30, 55, 100};
    int y = sizeof(tuplas_existentes) / sizeof(tuplas_existentes[0]);

    for (int i = 0; i < y; i++) {
        int key = tuplas_existentes[i];
        int err = exist(key);
        if (err == 1) {
            printf("Existe la tupla con clave %d\n", key);
        }    
        else  {
            printf("No existe la tupla con clave %d\n", key);
        } 
    }
    
    destroy();

    return 0;
}