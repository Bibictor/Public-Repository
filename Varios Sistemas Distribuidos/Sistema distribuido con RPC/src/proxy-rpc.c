// proxy-rpc.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "claves.h"

// Funcion para crear conexión cliente
CLIENT* crear_cliente() {
    CLIENT *clnt;
    char *host;

    // Obtener la direccion de la variable de entorno IP_TUPLAS
    host = getenv("IP_TUPLAS");
    if (host == NULL) {
        fprintf(stderr, "Error: IP_TUPLAS no definida\n");
        return NULL;
    }

    // Crear conexión del cliente
    clnt = clnt_create(host, CLAVES_PROG, CLAVES_VERS, "tcp");
    if (clnt == NULL) {
        clnt_pcreateerror(host);
        return NULL;
    }

    return clnt;
}


int set_value(int key, char *value1, int N_value2, double *V_value2, struct Coord value3) {
    CLIENT *clnt;
    Request req = {0};
    Response res = {0};
    enum clnt_stat retval;
    int status = -1;

    // Crear conexión del cliente
    clnt = crear_cliente();
    if (clnt == NULL) {
        return -1;
    }


    req.operation = 1;
    req.key = key;
    req.value1 = strdup(value1);
    if (req.value1 == NULL) {
        clnt_destroy(clnt);
        return -1;
    }
    req.N_value2 = N_value2;
    req.V_value2.V_value2_len = N_value2;
    req.V_value2.V_value2_val = V_value2;
    req.value3 = value3;

    // RPC
    retval = set_value_1(req, &res, clnt);
    if (retval != RPC_SUCCESS) {
        clnt_perror(clnt, "Fallo en RPC set_value");
    } else {
        status = res.status;
    }

    // Liberamos memoria y terminamos cliente
    free(req.value1);
    clnt_destroy(clnt);
    return status;
}

int get_value(int key, char *value1, int *N_value2, double *V_value2, struct Coord *value3) {
    CLIENT *clnt;
    Request req = {0};
    Response res = {0};
    enum clnt_stat retval;
    int status = -1;

    // Crear conexión del cliente
    clnt = crear_cliente();
    if (clnt == NULL) {
        return -1;
    }

    req.operation = 2;
    req.key = key;
    req.value1 = strdup("");
    if (req.value1 == NULL) {
        clnt_destroy(clnt);
        return -1;
    }
    req.N_value2 = 0;
    req.V_value2.V_value2_len = 0;
    req.V_value2.V_value2_val = NULL;
    req.value3.x = 0;
    req.value3.y = 0;

    // RPC
    retval = get_value_1(req, &res, clnt);
    if (retval != RPC_SUCCESS) {
        clnt_perror(clnt, "Fallo en RPC get_value ");
        free(req.value1);
        clnt_destroy(clnt);
        return -1;
    }

    status = res.status;
    if (status == 0) {
        // Verificar que los punteros sean válidos
        if (res.value1 && res.N_value2 > 0 && res.V_value2.V_value2_val) {
            strncpy(value1, res.value1, 255);
            value1[255 - 1] = '\0'; // Asegurar terminación nula
            *N_value2 = res.N_value2;
            memcpy(V_value2, res.V_value2.V_value2_val, res.N_value2 * sizeof(double));
            *value3 = res.value3;
        } else {
            status = -1;
        }
    }

    // Liberamos memoria y terminamos cliente
    free(req.value1);
    clnt_destroy(clnt);
    return status;
}

int modify_value(int key, char *value1, int N_value2, double *V_value2, struct Coord value3) {
    CLIENT *clnt;
    Request req = {0};
    Response res = {0};
    enum clnt_stat retval;
    int status = -1;

    // Crear conexión del cliente
    clnt = crear_cliente();
    if (clnt == NULL) {
        return -1;
    }

    // Preparamos request
    req.operation = 3;
    req.key = key;
    req.value1 = strdup(value1);
    if (req.value1 == NULL) {
        clnt_destroy(clnt);
        return -1;
    }
    req.N_value2 = N_value2;
    req.V_value2.V_value2_len = N_value2;
    req.V_value2.V_value2_val = V_value2;
    req.value3 = value3;

    // RPC
    retval = modify_value_1(req, &res, clnt);
    if (retval != RPC_SUCCESS) {
        clnt_perror(clnt, "Fallo en RPC modify_value");
    } else {
        status = res.status;
    }

    // Liberamos memoria y terminamos cliente
    free(req.value1);
    clnt_destroy(clnt);
    return status;
}

int delete_key(int key) {
    CLIENT *clnt;
    Request req = {0};
    Response res = {0};
    enum clnt_stat retval;
    int status = -1;

    // Crear conexión del cliente
    clnt = crear_cliente();
    if (clnt == NULL) {
        return -1;
    }

    // Preparamos request
    req.operation = 4;
    req.key = key;
    req.value1 = strdup("");
    if (req.value1 == NULL) {
        clnt_destroy(clnt);
        return -1;
    }
    req.N_value2 = 0;
    req.V_value2.V_value2_len = 0;
    req.V_value2.V_value2_val = NULL;
    req.value3.x = 0;
    req.value3.y = 0;

    // RPC
    retval = delete_key_1(req, &res, clnt);
    if (retval != RPC_SUCCESS) {
        clnt_perror(clnt, "Fallo en RPC delete_key");
    } else {
        status = res.status;
    }

    // Liberamos memoria y terminamos cliente
    free(req.value1);
    clnt_destroy(clnt);
    return status;
}

int exist(int key) {
    CLIENT *clnt;
    Request req = {0};
    int result;
    enum clnt_stat retval;

    // Crear conexión del cliente
    clnt = crear_cliente();
    if (clnt == NULL) {
        return -1;
    }

    // Preparamos request
    req.operation = 5;
    req.key = key;
    req.value1 = strdup("");
    if (req.value1 == NULL) {
        clnt_destroy(clnt);
        return -1;
    }
    req.N_value2 = 0;
    req.V_value2.V_value2_len = 0;
    req.V_value2.V_value2_val = NULL;
    req.value3.x = 0;
    req.value3.y = 0;

    // RPC
    retval = exist_1(req, &result, clnt);
    if (retval != RPC_SUCCESS) {
        clnt_perror(clnt, "Fallo en  RPC exist");
        free(req.value1);
        clnt_destroy(clnt);
        return -1;
    }

    // Liberamos memoria y terminamos cliente
    free(req.value1);
    clnt_destroy(clnt);
    return result;
}

int destroy() {
    CLIENT *clnt;
    int result;
    enum clnt_stat retval;

    // Crear conexión del cliente
    clnt = crear_cliente();
    if (clnt == NULL) {
        return -1;
    }

    // RPC
    retval = destroy_1(&result, clnt);
    if (retval != RPC_SUCCESS) {
        clnt_perror(clnt, "Fallo en RPC destroy");
        clnt_destroy(clnt);
        return -1;
    }

    // Terminamos cliente
    clnt_destroy(clnt);
    return result;
}