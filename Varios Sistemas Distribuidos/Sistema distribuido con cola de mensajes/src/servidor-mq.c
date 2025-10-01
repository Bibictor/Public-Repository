// servidor-mq.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mqueue.h>
#include <pthread.h>
#include "claves.h"

#define SERVER_QUEUE "/server_queue"
#define CLIENT_QUEUE "/client_queue_%d"
#define MAX_MSG_SIZE 1024

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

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

void *handle_request(void *arg) {

    pthread_mutex_lock(&mutex);
    Request req = *(Request *)arg;

    //printf("🟢 Servidor recibió solicitud: operación=%d, key=%d\n", req.operation, req.key);
    //fflush(stdout);  // Asegura que el mensaje se imprima inmediatamente

    Response res;

    char client_queue_name[64];
    sprintf(client_queue_name, CLIENT_QUEUE, req.key);
    
    //printf("🟢 Entrando a operación: operación=%d, key=%d\n", req.operation, req.key);
    //fflush(stdout);
    
    switch (req.operation) {
        case 1: res.status = set_value(req.key, req.value1, req.N_value2, req.V_value2, req.value3); break;
        case 2: res.status = get_value(req.key, res.value1, &res.N_value2, res.V_value2, &res.value3); break;
        case 3: res.status = modify_value(req.key, req.value1, req.N_value2, req.V_value2, req.value3); break;
        case 4: res.status = delete_key(req.key); break;
        case 5: res.status = exist(req.key); break;
        case 6: res.status = destroy(); break;
        default: res.status = -1;
    }

    //printf("🟢 Saliendo de operación: operación=%d, key=%d\n", req.operation, req.key);
    //fflush(stdout);

    pthread_mutex_unlock(&mutex);
    
    //printf("Nombre de la cola del cliente_S: %s\n", client_queue_name);
    //fflush(stdout);

    mqd_t client_queue = mq_open(client_queue_name, O_WRONLY);
    if (client_queue == -1) {
        perror("Error al abrir la cola del cliente");
        return NULL;
    }

    mq_send(client_queue, (char *)&res, sizeof(Response), 0);
    mq_close(client_queue);
    return NULL;
}

int main() {
    struct mq_attr attr = {0, 10, sizeof(Request), 0};
    mqd_t server_queue = mq_open(SERVER_QUEUE, O_CREAT | O_RDONLY, 0666, &attr);
    Request req;
    pthread_t thread;
    
    while (1) {
        mq_receive(server_queue, (char *)&req, MAX_MSG_SIZE, NULL);
        pthread_create(&thread, NULL, handle_request, &req);
        pthread_detach(thread);
    }
    
    mq_close(server_queue);
    mq_unlink(SERVER_QUEUE);
    pthread_mutex_destroy(&mutex);
    return 0;
}