#include <stdlib.h>
#include <string.h>
#include <tirpc/rpc/rpc.h>
#include <tirpc/rpc/xdr.h>
#include "claves_rpc.h"
#include "claves.h"

bool_t
set_value_1_svc(Request arg1, Response *result, struct svc_req *rqstp)
{
    // Inicializamos result completamente
    memset(result, 0, sizeof(Response));

    // Asignamos memoria para value1 (requerido por XDR aunque no se use)
    result->value1 = strdup("");
    if (result->value1 == NULL) {
        result->status = -1;
        return TRUE;
    }

    // Inicializamos V_value2
    result->V_value2.V_value2_len = 0;
    result->V_value2.V_value2_val = NULL;

    // Llamamos a set_value de claves.c
    result->status = set_value(arg1.key, arg1.value1, arg1.N_value2,
                               arg1.V_value2.V_value2_val, arg1.value3);
    return TRUE;
}

bool_t
get_value_1_svc(Request arg1, Response *result, struct svc_req *rqstp)
{
    // Inicializamos result
    memset(result, 0, sizeof(Response));

    // Asignamos memoria para result->value1
    result->value1 = malloc(255);
    if (result->value1 == NULL) {
        result->status = -1;
        return TRUE;
    }
    result->value1[0] = '\0';

    // Asignamos memoria para result->V_value2.V_value2_val
    result->V_value2.V_value2_val = malloc(sizeof(double) * 32);
    if (result->V_value2.V_value2_val == NULL) { // Si no hay memoria para malloc error
        free(result->value1);
        result->value1 = NULL;
        result->status = -1;
        return TRUE;
    }
    result->V_value2.V_value2_len = 0;

    // Llamamos a get_value
    result->status = get_value(arg1.key, result->value1, &result->N_value2,
                               result->V_value2.V_value2_val, &result->value3);

    if (result->status == 0) {
        // Configuramos la longitud del vector
        result->V_value2.V_value2_len = result->N_value2;
    } else {
        // Si hay error, limpiamos y liberamos la memoria
        free(result->value1);
        free(result->V_value2.V_value2_val);
        result->value1 = NULL;
        result->V_value2.V_value2_val = NULL;
        result->N_value2 = 0;
        result->V_value2.V_value2_len = 0;
        result->value3 = (Coord){0, 0};
    }

    return TRUE;
}

bool_t
modify_value_1_svc(Request arg1, Response *result, struct svc_req *rqstp)
{
    // Inicializarmosresult completamente
    memset(result, 0, sizeof(Response));

    // Asignamos memoria para value1 (requerido por XDR aunque no se use)
    result->value1 = strdup("");
    if (result->value1 == NULL) {
        result->status = -1; // Error de memoria
        return TRUE;
    }

    // Inicializamos V_value2
    result->V_value2.V_value2_len = 0;
    result->V_value2.V_value2_val = NULL;

    // Verificamos los datos de entrada
    if (arg1.value1 == NULL || arg1.N_value2 < 0 || arg1.N_value2 > 32 ||
        (arg1.N_value2 > 0 && arg1.V_value2.V_value2_val == NULL)) {
        free(result->value1);
        result->value1 = NULL;
        result->status = -1; // Error
        return TRUE;
    }

    // Llamamos a modify_value de claves.c
    result->status = modify_value(arg1.key, arg1.value1, arg1.N_value2,
                                  arg1.V_value2.V_value2_val, arg1.value3);
    return TRUE;
}

bool_t
delete_key_1_svc(Request arg1, Response *result, struct svc_req *rqstp)
{
    // Inicializamos result completamente
    memset(result, 0, sizeof(Response));

    // Asignamos memoria para value1 (requerido por XDR aunque no se use)
    result->value1 = strdup("");
    if (result->value1 == NULL) {
        result->status = -1; // Error de memoria
        return TRUE;
    }

    // Inicializamos V_value2
    result->V_value2.V_value2_len = 0;
    result->V_value2.V_value2_val = NULL;

    // Llamamos a delete_key de claves.c
    result->status = delete_key(arg1.key);
    return TRUE;
}

bool_t
exist_1_svc(Request arg1, int *result, struct svc_req *rqstp)
{
    // Llamamos a exist de claves.c
    *result = exist(arg1.key);
    return TRUE;
}

bool_t
destroy_1_svc(int *result, struct svc_req *rqstp)
{
    // Llamamos a destroy de claves.c
    *result = destroy();
    return TRUE;
}

int
claves_prog_1_freeresult(SVCXPRT *transp, xdrproc_t xdr_result, caddr_t result)
{
    // Liberar memoria asignada
    if (xdr_result == (xdrproc_t)xdr_Response) {
        Response *res = (Response *)result;
        // Solo liberar si los punteros son válidos
        if (res->value1 != NULL) {
            free(res->value1);
            res->value1 = NULL;
        }
        if (res->V_value2.V_value2_val != NULL) {
            free(res->V_value2.V_value2_val);
            res->V_value2.V_value2_val = NULL;
        }
    }
    xdr_free(xdr_result, result);
    return 1;
}