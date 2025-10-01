#include <stdio.h>
#include "claves.h"
int main (int argc, char **argv)
{
    destroy();

    for (int key = 1; key <= 3000; key++) {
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

    destroy();

    return 0;
}