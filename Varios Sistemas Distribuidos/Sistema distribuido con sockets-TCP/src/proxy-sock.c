// proxy-sock.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "claves.h"
#include <netdb.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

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

void serializar_request(Request *req, char *buffer, size_t buffer_size) {
    char temp[1024];

    // Convertimos a string los datos de enteros separados por |
    snprintf(temp, sizeof(temp), "%d|%d|%s|%d|%d|%d|", req->operation, req->key, req->value1, req->N_value2, req->value3.x, req->value3.y);

    // Concatenamos los valores del array de doubles V_value2
    for (int i = 0; i < req->N_value2; i++) {
        char num[32];
        snprintf(num, sizeof(num), "%f", req->V_value2[i]);
        strncat(temp, num, sizeof(temp) - strlen(temp) - 1);

        // Insertamos la "," como separador
        if (i < req->N_value2 - 1) {
            strncat(temp, ",", sizeof(temp) - strlen(temp) - 1);
        }
    }
    // Guardamos el resultado final en el buffer
    snprintf(buffer, buffer_size, "%s", temp);
}

void deserializar_response(const char *buffer, Response *res) {
    char temp[1024];
    strncpy(temp, buffer, sizeof(temp));

    char *token = strtok(temp, "|");
    if (token) res->status = atoi(token);

    token = strtok(NULL, "|");
    if (token) strncpy(res->value1, token, sizeof(res->value1));

    token = strtok(NULL, "|");
    if (token) res->N_value2 = atoi(token);

    token = strtok(NULL, "|");
    if (token) res->value3.x = atoi(token);

    token = strtok(NULL, "|");
    if (token) res->value3.y = atoi(token);

    token = strtok(NULL, "|");
    if (token) {
        int i = 0;
        char *subtoken = strtok(token, ",");
        while (subtoken) {
            res->V_value2[i++] = atof(subtoken);
            subtoken = strtok(NULL, ",");
        }
    }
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

int recvMessage(int socket, char *buffer, int len) {
    int total_received = 0;
    int r;

    // Recibimos hasta que se haya recibido todo el mensaje
    while (total_received < len) {
        r = read(socket, buffer + total_received, len - total_received);
        if (r <= 0) {
            return -1;
        }
        total_received += r;
    }
    return 0;
}

int send_request(int operation, int key, char *value1, int N_value2, double *V_value2, struct Coord *value3, Response *res) {
    int sock;
    struct sockaddr_in serv_addr;
    struct hostent *hp;

    // Obtenemos la IP y el puerto desde las variables de entorno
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

    // Creamos el socket
    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock < 0) {
        perror("Error en socket");
        exit(EXIT_FAILURE);
    }

    // Obtenemos la dirección del servidor
    bzero((char *)&serv_addr, sizeof(serv_addr));
    hp = gethostbyname(ip);
    if (hp == NULL) {
        perror("Error en gethostbyname");
        exit(EXIT_FAILURE);
    }
    memcpy(&(serv_addr.sin_addr), hp->h_addr_list[0], hp->h_length);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    // Nos conectamos con el servidor
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error en connect");
        exit(EXIT_FAILURE);
    }

    // Enviamos mensaje al servidor
    Request req = {operation, key, "", N_value2, {0}, {0, 0}};
    if (value1) strncpy(req.value1, value1, 255);
    if (V_value2) memcpy(req.V_value2, V_value2, N_value2 * sizeof(double));
    if (value3) req.value3 = *value3;

    char buffer_req[BUFFER_SIZE];
    serializar_request(&req, buffer_req, BUFFER_SIZE);
    sendMessage(sock, buffer_req, BUFFER_SIZE);
    printf("mensaje enviado\n");
    fflush(stdout);

    /**
    //Para depuración
    char buffer[BUFFER_SIZE];
    bzero(buffer, BUFFER_SIZE);
    int n;
    n = read(sock, buffer, BUFFER_SIZE - 1);
    printf("Respuesta del servidor: %s\n", buffer);
    */

    // Recibimos respuesta del servidor
    char buffer_res[BUFFER_SIZE];
    recvMessage(sock, buffer_res, BUFFER_SIZE);
    // printf("depurar = %d\n", depurar);
    // printf("contenido res: %s\n", buffer_res);
    // fflush(stdout);

    deserializar_response(buffer_res, res);

    /**
    // Impresión de la estructura generada Response para depurar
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

    // fflush(stdout);

    // Cerramos el socket
    close(sock);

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