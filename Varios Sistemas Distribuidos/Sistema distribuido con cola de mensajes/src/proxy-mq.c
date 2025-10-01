// proxy-mq.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mqueue.h>
#include <unistd.h>
#include "claves.h"

#define SERVER_QUEUE "/server_queue"
#define CLIENT_QUEUE "/client_queue_%d"

typedef struct {
    int operation;
    int key;
    char value1[255];
    int N_value2;
    double V_value2[32];
    struct Coord value3;
} Request;

typedef struct {
    int status;
    char value1[255];
    int N_value2;
    double V_value2[32];
    struct Coord value3;
} Response;

int send_request(int operation, int key, char *value1, int N_value2, double *V_value2, struct Coord *value3, Response *res) {
    mqd_t server_queue = mq_open(SERVER_QUEUE, O_WRONLY);
    if (server_queue == -1) return -2;
    
    Request req = {operation, key, "", N_value2, {0}, {0, 0}};
    if (value1) strncpy(req.value1, value1, 255);
    if (V_value2) memcpy(req.V_value2, V_value2, N_value2 * sizeof(double));
    if (value3) req.value3 = *value3;
    
    char client_queue_name[64];
    sprintf(client_queue_name, CLIENT_QUEUE, key);

    //printf("Nombre de la cola del cliente_P: %s\n", client_queue_name);
    //fflush(stdout);
    
    // Definimos estructura de atributos de cola para evitar el Message too long
    struct mq_attr attr = {0, 10, sizeof(Response), 0}; 
    mqd_t client_queue = mq_open(client_queue_name, O_CREAT | O_RDWR, 0666, &attr);
    if (client_queue == -1) return -2;
    
    mq_send(server_queue, (char *)&req, sizeof(Request), 0);
    //printf("🔵 Enviada solicitud: operación=%d, key=%d\n", req.operation, req.key);
    //fflush(stdout);

    // Verificamos que mq_receive se ejecute correctametne antes de llamar a mq_unlink
    if (mq_receive(client_queue, (char *)res, sizeof(Response), NULL) == -1) {
        perror("Error al recibir respuesta del servidor");
        mq_close(client_queue);
        mq_unlink(client_queue_name);
        return -1;
    }
    
    mq_close(server_queue);
    mq_close(client_queue);
    mq_unlink(client_queue_name);
    return res->status;
}

int set_value(int key, char *value1, int N_value2, double *V_value2, struct Coord value3) {
    Response res;
    return send_request(1, key, value1, N_value2, V_value2, &value3, &res);
}

int get_value(int key, char *value1, int *N_value2, double *V_value2, struct Coord *value3) {
    Response res;
    int status = send_request(2, key, NULL, 0, NULL, NULL, &res);
    if (status == 0) {
        strncpy(value1, res.value1, 255);
        *N_value2 = res.N_value2;
        memcpy(V_value2, res.V_value2, res.N_value2 * sizeof(double));
        *value3 = res.value3;
    }
    return status;
}

int modify_value(int key, char *value1, int N_value2, double *V_value2, struct Coord value3) {
    Response res;
    return send_request(3, key, value1, N_value2, V_value2, &value3, &res);
}

int delete_key(int key) {
    Response res;
    return send_request(4, key, NULL, 0, NULL, NULL, &res);
}

int exist(int key) {
    Response res;
    return send_request(5, key, NULL, 0, NULL, NULL, &res);
}

int destroy() {
    Response res;
    return send_request(6, 0, NULL, 0, NULL, NULL, &res);
}