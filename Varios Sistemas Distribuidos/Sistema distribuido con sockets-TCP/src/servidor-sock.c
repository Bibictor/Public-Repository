// servidor-sock.c
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include "claves.h"

#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Estructuras y definiciones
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

// Estructura para pasar datos al thread
typedef struct {
    int client_sock;
} thread_args;

void deserializar_request(const char *buffer, Request *req) {
    char temp[1024];
    strncpy(temp, buffer, sizeof(temp));

    char *token = strtok(temp, "|");
    if (token) req->operation = atoi(token);

    token = strtok(NULL, "|");
    if (token) req->key = atoi(token);

    token = strtok(NULL, "|");
    if (token) strncpy(req->value1, token, sizeof(req->value1));

    token = strtok(NULL, "|");
    if (token) req->N_value2 = atoi(token);

    token = strtok(NULL, "|");
    if (token) req->value3.x = atoi(token);

    token = strtok(NULL, "|");
    if (token) req->value3.y = atoi(token);

    token = strtok(NULL, "|");
    if (token) {
        int i = 0;
        char *subtoken = strtok(token, ",");
        while (subtoken) {
            req->V_value2[i++] = atof(subtoken);
            subtoken = strtok(NULL, ",");
        }
    }
}

void serializar_response(Response *res, char *buffer, size_t buffer_size) {
    char temp[1024];

    // Convertimos a string los datos de enteros separados por |
    snprintf(temp, sizeof(temp), "%d|%s|%d|%d|%d|", res->status, res->value1, res->N_value2, res->value3.x, res->value3.y);

    // Concatenamos los valores del array de doubles V_value2
    for (int i = 0; i < res->N_value2; i++) {
        char num[32];
        snprintf(num, sizeof(num), "%f", res->V_value2[i]);
        strncat(temp, num, sizeof(temp) - strlen(temp) - 1);

        // Metemos de separador la coma en vez de la barra para diferenciar
        if (i < res->N_value2 - 1) {
            strncat(temp, ",", sizeof(temp) - strlen(temp) - 1);
        }
    }
    // Guardamos el resultado final en el buffer
    snprintf(buffer, buffer_size, "%s", temp);
}

int sendMessage(int socket, char * buffer, int len)
{
    int r;
    int l = len;

    do {
        r = write(socket, buffer, l);
        l = l -r;
        buffer = buffer + r;
    } while ((l>0) && (r>=0));

    if (r < 0)
        return (-1);
    else
        return(0);
}

int recvMessage(int socket, char *buffer, int len)
{
    int r;
    int l = len;

    do {
        r = read(socket, buffer, l);
        l = l -r ;
        buffer = buffer + r;
    } while ((l>0) && (r>=0));

    if (r < 0)
        return (-1);   
    else
        return(0);	
}

// Función para manejar la petición y generar la respuesta
void handle_request(Request *req, Response *res) {
    
    pthread_mutex_lock(&mutex);

	memset(res, 0, sizeof(Response));

    /**
 	// Impresión de la estructura Request para depurar
    printf("----- Manejo de Request -----\n");
    printf("Contenido de req:\n");
    printf("  operation: %d\n", req->operation);
    printf("  key: %d\n", req->key);
    printf("  value1: %s\n", req->value1);
    printf("  N_value2: %d\n", req->N_value2);
    printf("  value3: (%d, %d)\n", req->value3.x, req->value3.y);
    printf("  V_value2: ");
    for (int i = 0; i < req->N_value2; i++) {
        printf("%f", req->V_value2[i]);
        if (i < req->N_value2 - 1) printf(", ");
    }
    printf("\n");
    */

    switch (req->operation) {
        case 1: res->status = set_value(req->key, req->value1, req->N_value2, req->V_value2, req->value3); break;
        case 2: res->status = get_value(req->key, res->value1, &res->N_value2, res->V_value2, &res->value3); break;
        case 3: res->status = modify_value(req->key, req->value1, req->N_value2, req->V_value2, req->value3); break;
        case 4: res->status = delete_key(req->key); break;
        case 5: res->status = exist(req->key); break;
        case 6: res->status = destroy(); break;
        default: res->status = -1; break;
    }

    /**
    // Impresión de la estructura Responde para depurar
    printf("----- Generación de Response -----\n");
    printf("Contenido de res:\n");
    printf("  status: %d\n", res->status);
    printf("  value1: %s\n", res->value1);
    printf("  N_value2: %d\n", res->N_value2);
    printf("  value3: (%d, %d)\n", res->value3.x, res->value3.y);
    printf("  V_value2: ");
    for (int i = 0; i < res->N_value2; i++) {
        printf("%f", res->V_value2[i]);
        if (i < res->N_value2 - 1) printf(", ");
    }
    printf("\n");
    */

    pthread_mutex_unlock(&mutex);
}


// Función que ejecutará cada thread para manejar una conexión de cliente
void *handle_client(void *arg) {
    // Obtenemos el socket del cliente y liberamos memoria
    thread_args *args = (thread_args *)arg;
    int client_sock = args->client_sock;
    free(args);
    
    // printf("Thread iniciado para manejar cliente (socket: %d)\n", client_sock);
    
    // Leer mensaje del cliente
    char buffer_req[BUFFER_SIZE];
    if (recvMessage(client_sock, buffer_req, BUFFER_SIZE) < 0) {
        perror("Error al recibir mensaje");
        close(client_sock);
        pthread_exit(NULL);
    }
    // printf("Mensaje recibido: %s\n", buffer_req);

    // Deserializamos la solicitud y la procesamos
    Request req;
    Response res;
    deserializar_request(buffer_req, &req);

    /**
    // Impresión de la estructura Request para depurar
    printf("Contenido de req:\n");
    printf("  operation: %d\n", req.operation);
    printf("  key: %d\n", req.key);
    printf("  value1: %s\n", req.value1);
    printf("  N_value2: %d\n", req.N_value2);
    printf("  value3: (%d, %d)\n", req.value3.x, req.value3.y);
    printf("  V_value2: ");
    for (int i = 0; i < req.N_value2; i++) {
        printf("%f", req.V_value2[i]);
        if (i < req.N_value2 - 1) printf(", ");
    }
    printf("\n");
    */

    // Procesamos la solicitud
    handle_request(&req, &res);
    //printf("Mensaje deserializado y procesado\n");

    // Serializamos y enviamos la respuesta al cliente
    char buffer_res[BUFFER_SIZE];
    serializar_response(&res, buffer_res, sizeof(buffer_res));

    /**
    // Impresión de la estructura Response para depurar
    printf("Contenido de res para enviar:\n");
    printf("  status: %d\n", res.status);
    printf("  value1: %s\n", res.value1);
    printf("  N_value2: %d\n", res.N_value2);
    printf("  value3: (%d, %d)\n", res.value3.x, res.value3.y);
    printf("  V_value2: ");
    for (int i = 0; i < res.N_value2; i++) {
        printf("%f", res.V_value2[i]);
        if (i < res.N_value2 - 1) printf(", ");
    }
    printf("\n");
    */

    // printf("Enviando respuesta serializada: %s\n", buffer_res);
    if (sendMessage(client_sock, buffer_res, BUFFER_SIZE) < 0) {
        perror("Error al enviar mensaje");
    }
    // printf("Respuesta enviada al cliente\n");

    // Cerrar la conexión con el cliente
    close(client_sock);
    // printf("Conexión con cliente cerrada. Thread finalizando.\n");
    
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in serv_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    const char *ip = getenv("IP_TUPLAS");
    const char *port_str = getenv("PORT_TUPLAS");

    if (!ip || !port_str) {
        fprintf(stderr, "Error: Variables de entorno IP_TUPLAS y PORT_TUPLAS deben estar definidas.\n");
        exit(EXIT_FAILURE);
    }

    int port = atoi(port_str);
    if (port <= 0) {
        fprintf(stderr, "Error: Puerto inválido.\n");
        exit(EXIT_FAILURE);
    }

    // Inicializamos el mutex
    pthread_mutex_init(&mutex, NULL);

    // Creamos el socket
    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock < 0) {
        perror("Error en socket");
        exit(EXIT_FAILURE);
    }

    int err;
    int val = 1;
    err = setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (char *) &val, sizeof(int));
    if (err < 0) {
        perror("Error en setsockopt");
        exit(EXIT_FAILURE);
    }

    // Configuramos dirección del servidor
    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(port);

    // Enlazamos el socket a la dirección y puerto
    err = bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (err < 0) {
        perror("Error en bind");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Escuchamos conexiones entrantes
    err = listen(sock, 10);  // Aumentamos a 10 el tamaño de la cola de conexiones
    if (err < 0) {
        perror("Error al escuchar");
        close(sock);
        exit(EXIT_FAILURE);
    }
    // printf("Servidor escuchando en %s:%d...\n", ip, port);

    // Bucle principal para aceptar y manejar conexiones
    while (1) {
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &addr_len);
        if (client_sock < 0) {
            perror("Error al aceptar conexión");
            continue;
        }
        // printf("Conexión aceptada con cliente.\n");

        // Creamos la estructura para pasar argumentos al thread y le asignamos memoria
        thread_args *args = malloc(sizeof(thread_args));
        if (!args) {
            perror("Error al asignar memoria para args");
            close(client_sock);
            continue;
        }
        args->client_sock = client_sock;

        // Creamos el thread para manejar la conexión
        pthread_t thread;
        if (pthread_create(&thread, NULL, handle_client, (void *)args) != 0) {
            perror("Error al crear thread");
            free(args);
            close(client_sock);
            continue;
        }
        
        // Desvinculamos el thread para que se libere automáticamente cuando termine
        pthread_detach(thread);
    }
    
    close(sock);
    pthread_mutex_destroy(&mutex);
    return 0;
}