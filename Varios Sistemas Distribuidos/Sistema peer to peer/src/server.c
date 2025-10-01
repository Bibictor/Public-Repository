#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>
#include <signal.h>
#include <errno.h>
#include <sys/stat.h>
#include <dirent.h>
#include <sys/ioctl.h>
#include <net/if.h>

#define MAX_USER_LENGTH 256
#define MAX_DESCRIPTION_LENGTH 256
#define MAX_FILEPATH_LENGTH 1024
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 100

// Estructura para un archivo publicado
typedef struct {
    char filepath[MAX_FILEPATH_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
} File;

// Estructura para un usuario
typedef struct {
    char username[MAX_USER_LENGTH];
    int is_connected;
    char ip[INET_ADDRSTRLEN];
    int port;
    File *files;
    int num_files;
    int max_files;
} User;

// Variables globales
User *users = NULL;
int num_users = 0;
int max_users = 0;
int server_socket;
pthread_mutex_t users_mutex = PTHREAD_MUTEX_INITIALIZER;
int server_running = 1;

// Prototipos de funciones
void handle_sigint(int sig);
void *handle_client(void *arg);
char *receive_message(int socket);
int send_message(int socket, const char *message);
int find_user(const char *username);
void add_user(const char *username);
void remove_user(int index);
void add_file(int user_index, const char *filepath, const char *description);
void remove_file(int user_index, const char *filepath);
int find_file(int user_index, const char *filepath);
void free_resources();
int user_exists(const char *username);
int file_exists(const char *filename);
void create_user_file(const char *username);
void get_eth0_ip(char *ip_buffer, size_t buffer_size);

// Manejador de señal SIGINT
void handle_sigint(int sig) {
    printf("\nRecibida señal SIGINT. Cerrando el servidor...\n");
    server_running = 0;
    close(server_socket);
    free_resources();
    exit(0);
}

// Buscamos un usuario por nombre y se devuelve su índice o -1 si no existe
int find_user(const char *username) {
    for (int i = 0; i < num_users; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return i;
        }
    }
    return -1;
}

// Añade un nuevo usuario a la memoria de usuarios (users)
void add_user(const char *username) {
    // Si el usuario ya existe, no hacemos nada
    if (find_user(username) != -1) {
        return;
    }

    // Si necesitamos más espacio
    if (num_users >= max_users) {
        max_users *= 2;
        User *temp = (User *)realloc(users, max_users * sizeof(User));
        if (temp == NULL) {
            perror("Error al reasignar memoria para usuarios");
            free(users);
            exit(EXIT_FAILURE);
        }
        users = temp;
    }
    
    // Inicializamos el nuevo usuario
    strncpy(users[num_users].username, username, MAX_USER_LENGTH - 1);
    users[num_users].username[MAX_USER_LENGTH - 1] = '\0';
    users[num_users].is_connected = 0;
    users[num_users].ip[0] = '\0';
    users[num_users].port = -1;
    users[num_users].files = NULL;
    users[num_users].num_files = 0;
    users[num_users].max_files = 0;
    
    num_users++;
}

// Eliminamos un usuario por índice de la memoria de users
void remove_user(int index) {
    if (index < 0 || index >= num_users) {
        return;
    }
    
    // Eliminar archivo .txt del usuario
    char filepath[MAX_FILEPATH_LENGTH];
    snprintf(filepath, sizeof(filepath), "users/%s.txt", users[index].username);
    remove(filepath);
    
    // Eliminar directorio del usuario y su contenido
    char user_dir[MAX_FILEPATH_LENGTH];
    snprintf(user_dir, sizeof(user_dir), "files/%s", users[index].username);
    
    // Primero eliminar todos los archivos dentro del directorio
    DIR *dir = opendir(user_dir);
    if (dir) {
        struct dirent *entry;
        while ((entry = readdir(dir)) != NULL) {
            if (entry->d_name[0] != '.') {  // Ignorar . y ..
                char file_path[MAX_FILEPATH_LENGTH];
                int len = snprintf(file_path, sizeof(file_path), "%s/%s", user_dir, entry->d_name);
                if (len < 0 || len >= sizeof(file_path)) {
                    // Path too long, skip this file
                    continue;
                }
                remove(file_path);
            }
        }
        closedir(dir);
    }
    // Eliminamos el directorio vacío
    rmdir(user_dir);
    
    // Liberamos la memoria de los archivos
    if (users[index].files != NULL) {
        free(users[index].files);
        users[index].files = NULL;
    }
    
    // Movemos el último usuario a esta posición
    if (index < num_users - 1) {
        users[index] = users[num_users - 1];
    }
    
    num_users--;
}

// Buscamos un archivo en un usuario y devuelve su índice o -1 si no existe
int find_file(int user_index, const char *filepath) {
    User *user = &users[user_index];
    
    // Extraemos solo el nombre del archivo si viene con ruta completa
    const char *filename = strrchr(filepath, '/');
    filename = filename ? filename + 1 : filepath;
    
    for (int i = 0; i < user->num_files; i++) {
        // Extraemos el nombre del archivo almacenado
        const char *stored_name = strrchr(user->files[i].filepath, '/');
        stored_name = stored_name ? stored_name + 1 : user->files[i].filepath;
        
        if (strcmp(stored_name, filename) == 0) {
            return i;
        }
    }
    return -1;
}

// Añadimos un archivo a un usuario
void add_file(int user_index, const char *filepath, const char *description) {
    User *user = &users[user_index];
    
    // Si necesitamos más espacio
    if (user->num_files >= user->max_files) {
        int new_max = user->max_files == 0 ? 5 : user->max_files * 2;
        File *temp = (File *)realloc(user->files, new_max * sizeof(File));
        if (temp == NULL) {
            perror("Error al reasignar memoria para archivos");
            free(user->files);
            user->files = NULL;
            user->num_files = 0;
            user->max_files = 0;
            return;
        }
        user->files = temp;
        user->max_files = new_max;
    }
    
    // Extraemos nombre del archivo del path
    const char *filename = strrchr(filepath, '/');
    filename = filename ? filename + 1 : filepath;
    
    // Guardamos el nombre
    strncpy(user->files[user->num_files].filepath, filename, MAX_FILEPATH_LENGTH - 1);
    user->files[user->num_files].filepath[MAX_FILEPATH_LENGTH - 1] = '\0';
    
    strncpy(user->files[user->num_files].description, description, MAX_DESCRIPTION_LENGTH - 1);
    user->files[user->num_files].description[MAX_DESCRIPTION_LENGTH - 1] = '\0';
    
    // Creamos el archivo de registro (.txt) en el directorio del usuario
    char file_record[MAX_FILEPATH_LENGTH];
    int len = snprintf(file_record, sizeof(file_record), "files/%s/%s.txt", 
                      user->username, filename);
    if (len < 0 || len >= sizeof(file_record)) {
        free(user->files);
        user->files = NULL;
        user->num_files = 0;
        user->max_files = 0;
        return;
    }
    
    FILE *file = fopen(file_record, "w");
    if (file != NULL) {
        fprintf(file, "%s", description);
        fclose(file);
    } else {
        perror("Error al crear archivo de registro");
    }
    
    user->num_files++;
}

// Eliminamos un archivo de un usuario
void remove_file(int user_index, const char *filepath) {
    User *user = &users[user_index];
    int file_index = find_file(user_index, filepath);
    
    if (file_index == -1) {
        return;
    }
    
    // Extraemos el nombre del archivo
    const char *filename = strrchr(filepath, '/');
    filename = filename ? filename + 1 : filepath;
    
    // Eliminamos el archivo .txt del contenido
    char file_record[MAX_FILEPATH_LENGTH];
    int len = snprintf(file_record, sizeof(file_record), "files/%s/%s.txt", 
                      users[user_index].username, filename);
    if (len < 0 || len >= sizeof(file_record)) {
        return;
    }
    remove(file_record);
    
    // Modificamos el índice de este archivo
    if (file_index < user->num_files - 1) {
        user->files[file_index] = user->files[user->num_files - 1];
    }
    
    user->num_files--;
}

// Recibimos un mensaje del socket
char *receive_message(int socket) {
    char buffer[1];
    char *message = NULL;
    size_t message_size = 0;
    
    while (1) {
        ssize_t bytes_read = recv(socket, buffer, 1, 0);
        
        if (bytes_read <= 0) {
            free(message);
            return NULL;
        }
        
        if (buffer[0] == '\0') {
            break;
        }
        
        message = realloc(message, message_size + 1);
        if (message == NULL) {
            perror("Error al asignar memoria para mensaje");
            return NULL;
        }
        
        message[message_size++] = buffer[0];
    }
    
    message = realloc(message, message_size + 1);
    if (message == NULL) {
        perror("Error al asignar memoria para mensaje");
        return NULL;
    }
    message[message_size] = '\0';
    
    return message;
}

// Envíamos un mensaje al socket
int send_message(int socket, const char *message) {
    size_t length = strlen(message);
    char *buffer = malloc(length + 1);
    if (buffer == NULL) {
        perror("Error al asignar memoria para enviar mensaje");
        return -1;
    }
    
    memcpy(buffer, message, length);
    buffer[length] = '\0';
    
    ssize_t bytes_sent = send(socket, buffer, length + 1, 0);
    free(buffer);
    
    if (bytes_sent < 0) {
        perror("Error al enviar mensaje");
        return -1;
    }
    
    return 0;
}

// Liberamos todos los recursos
void free_resources() {
    pthread_mutex_lock(&users_mutex);
    
    for (int i = 0; i < num_users; i++) {
        if (users[i].files != NULL) {
            free(users[i].files);
        }
    }
    
    if (users != NULL) {
        free(users);
        users = NULL;
    }
    
    pthread_mutex_unlock(&users_mutex);
    pthread_mutex_destroy(&users_mutex);
}

// Comprobamos si un usuario existe mirando su archivo .txt
int user_exists(const char *username) {
    char filepath[MAX_FILEPATH_LENGTH];
    snprintf(filepath, sizeof(filepath), "users/%s.txt", username);
    
    FILE *file = fopen(filepath, "r");
    if (file) {
        fclose(file);
        return 1;
    }
    return 0;
}

// Compruebamos si un archivo está publicado mirando su .txt
int file_exists(const char *filename) {
    char filepath[MAX_FILEPATH_LENGTH];
    snprintf(filepath, sizeof(filepath), "files/%s.txt", filename);
    
    FILE *file = fopen(filepath, "r");
    if (file) {
        fclose(file);
        return 1;
    }
    return 0;
}

// Creamos el archivo .txt para un nuevo usuario en users/
void create_user_file(const char *username) {
    // Creamos directorio users/ si no existe
    mkdir("users", 0777);
    
    // Creamos directorio files/ si no existe
    mkdir("files", 0777);
    
    // Creamos directorio específico del usuario en files/
    char user_dir[MAX_FILEPATH_LENGTH];
    snprintf(user_dir, sizeof(user_dir), "files/%s", username);
    mkdir(user_dir, 0777);
    
    // Creamos archivo de usuario
    char filepath[MAX_FILEPATH_LENGTH];
    snprintf(filepath, sizeof(filepath), "users/%s.txt", username);
    
    FILE *file = fopen(filepath, "w");
    if (file) {
        fprintf(file, "0.0.0.0 0\n"); // IP y puerto por defecto
        fclose(file);
    }
}

// Manejamos la conexión con un cliente
void *handle_client(void *arg) {
    int client_socket = *((int *)arg);
    free(arg);
    
    // Recibimos comando del cliente
    char *command = receive_message(client_socket);
    if (command == NULL) {
        close(client_socket);
        return NULL;
    }
    
    // Recibimos timestamp
    char *timestamp = receive_message(client_socket);
    if (timestamp == NULL) {
        free(command);
        close(client_socket);
        return NULL;
    }

    // REGISTER <username>
    if (strcmp(command, "REGISTER") == 0) {
        char *username = receive_message(client_socket);
        if (username == NULL) {
            free(command);
            free(timestamp);
            close(client_socket);
            return NULL;
        }
        
        if (user_exists(username)) {
            unsigned char response = 1;  // 1 = USERNAME IN USE
            send(client_socket, &response, 1, 0);
        } else {
            create_user_file(username);
            add_user(username);
            unsigned char response = 0;
            send(client_socket, &response, 1, 0);
            printf("[%s] OPERATION %s FROM %s\n", timestamp, command, username);
        }
        
        free(username);
    }
    // UNREGISTER <username>
    else if (strcmp(command, "UNREGISTER") == 0) {
        char *username = receive_message(client_socket);
        if (username == NULL) {
            free(command);
            free(timestamp);
            close(client_socket);
            return NULL;
        }
        
        pthread_mutex_lock(&users_mutex);
        
        int user_index = find_user(username);
        if (user_index == -1) {
            unsigned char response = 1;  // USER DOES NOT EXIST
            send(client_socket, &response, 1, 0);
        } else if (users[user_index].is_connected) {
            unsigned char response = 2;  // UNREGISTER FAIL
            send(client_socket, &response, 1, 0);
        } else {
            remove_user(user_index);
            unsigned char response = 0;  // OK
            send(client_socket, &response, 1, 0);
            printf("[%s] OPERATION %s FROM %s\n", timestamp, command, username);
        }
        
        pthread_mutex_unlock(&users_mutex);
        free(username);
    }
    // CONNECT <username> <port>
    else if (strcmp(command, "CONNECT") == 0) {
        char *username = receive_message(client_socket);
        char *port_str = receive_message(client_socket);
        
        if (username == NULL || port_str == NULL) {
            free(command);
            free(timestamp);
            if (username) free(username);
            if (port_str) free(port_str);
            close(client_socket);
            return NULL;
        }
        
        int port = atoi(port_str);
        free(port_str);
        
        pthread_mutex_lock(&users_mutex);
        
        char user_file[MAX_FILEPATH_LENGTH];
        snprintf(user_file, sizeof(user_file), "users/%s.txt", username);
        FILE *file = fopen(user_file, "r");
        
        if (file == NULL) {
            unsigned char response = 1;  // USER DOES NOT EXIST
            send(client_socket, &response, 1, 0);
        } else {
            fclose(file);
            int user_index = find_user(username);
            if (user_index == -1) {
                add_user(username);
                user_index = find_user(username);
            }
            
            if (users[user_index].is_connected) {
                unsigned char response = 2;  // USER ALREADY CONNECTED
                send(client_socket, &response, 1, 0);
            } else {
                users[user_index].is_connected = 1;
                users[user_index].port = port;
                
                struct sockaddr_in addr;
                socklen_t addr_size = sizeof(struct sockaddr_in);
                getpeername(client_socket, (struct sockaddr *)&addr, &addr_size);
                inet_ntop(AF_INET, &(addr.sin_addr), users[user_index].ip, INET_ADDRSTRLEN);
                
                char filepath[MAX_FILEPATH_LENGTH];
                snprintf(filepath, sizeof(filepath), "users/%s.txt", username);
                FILE *file = fopen(filepath, "w");
                if (file) {
                    fprintf(file, "%s %d\n", users[user_index].ip, users[user_index].port);
                    fclose(file);
                }
                
                unsigned char response = 0;  // OK
                send(client_socket, &response, 1, 0);
                printf("[%s] OPERATION %s FROM %s\n", timestamp, command, username);
            }
        }
        
        pthread_mutex_unlock(&users_mutex);
        free(username);
    }
    // DISCONNECT <username>
    else if (strcmp(command, "DISCONNECT") == 0) {
        char *username = receive_message(client_socket);
        if (username == NULL) {
            free(command);
            free(timestamp);
            close(client_socket);
            return NULL;
        }
        
        pthread_mutex_lock(&users_mutex);
        
        int user_index = find_user(username);
        if (user_index == -1) {
            unsigned char response = 1;  // USER DOES NOT EXIST
            send(client_socket, &response, 1, 0);
        } else if (!users[user_index].is_connected) {
            unsigned char response = 2;  // USER NOT CONNECTED
            send(client_socket, &response, 1, 0);
        } else {
            users[user_index].is_connected = 0;
            users[user_index].port = -1;
            users[user_index].ip[0] = '\0';
            
            char filepath[MAX_FILEPATH_LENGTH];
            snprintf(filepath, sizeof(filepath), "users/%s.txt", username);
            FILE *file = fopen(filepath, "w");
            if (file) {
                fprintf(file, "0.0.0.0 0\n");
                fclose(file);
            }
            
            unsigned char response = 0;  // OK
            send(client_socket, &response, 1, 0);
            printf("[%s] OPERATION %s FROM %s\n", timestamp, command, username);
        }
        
        pthread_mutex_unlock(&users_mutex);
        free(username);
    }
    // PUBLISH <filename> <description>
    else if (strcmp(command, "PUBLISH") == 0) {
        char *username = receive_message(client_socket);
        char *filename = receive_message(client_socket);
        char *description = receive_message(client_socket);
        
        if (username == NULL || filename == NULL || description == NULL) {
            free(command);
            free(timestamp);
            if (username) free(username);
            if (filename) free(filename);
            if (description) free(description);
            close(client_socket);
            return NULL;
        }

        pthread_mutex_lock(&users_mutex);
        int user_index = find_user(username);
        
        if (user_index == -1) {
            unsigned char response = 1;  // USER DOES NOT EXIST
            send(client_socket, &response, 1, 0);
        } else if (!users[user_index].is_connected) {
            unsigned char response = 2;  // USER NOT CONNECTED  
            send(client_socket, &response, 1, 0);
        } else if (find_file(user_index, filename) != -1) {
            unsigned char response = 3;  // CONTENT ALREADY PUBLISHED
            send(client_socket, &response, 1, 0);
        } else {
            add_file(user_index, filename, description);
            unsigned char response = 0;  // OK
            send(client_socket, &response, 1, 0);
            printf("[%s] OPERATION %s FROM %s\n", timestamp, command, username);
        }
        
        pthread_mutex_unlock(&users_mutex);
        free(username);
        free(filename);
        free(description);
    }
    // DELETE <filename>
    else if (strcmp(command, "DELETE") == 0) {
        char *username = receive_message(client_socket);
        char *filename = receive_message(client_socket);
        
        if (username == NULL || filename == NULL) {
            free(command);
            free(timestamp);
            if (username) free(username);
            if (filename) free(filename);
            close(client_socket);
            return NULL;
        }
        
        pthread_mutex_lock(&users_mutex);
        
        int user_index = find_user(username);
        
        if (user_index == -1) {
            unsigned char response = 1;  // USER DOES NOT EXIST
            send(client_socket, &response, 1, 0);
        } else if (!users[user_index].is_connected) {
            unsigned char response = 2;  // USER NOT CONNECTED
            send(client_socket, &response, 1, 0);
        } else {
            int file_index = find_file(user_index, filename);
            if (file_index == -1) {
                unsigned char response = 3;  // CONTENT NOT PUBLISHED
                send(client_socket, &response, 1, 0);
            } else {
                remove_file(user_index, filename);
                unsigned char response = 0;  // OK
                send(client_socket, &response, 1, 0);
                printf("[%s] OPERATION %s FROM %s\n", timestamp, command, username);
            }
        }
        
        pthread_mutex_unlock(&users_mutex);
        free(username);
        free(filename);
    }
    // LIST USERS
    else if (strcmp(command, "LIST USERS") == 0) {
        pthread_mutex_lock(&users_mutex);
        
        char *requesting_user = receive_message(client_socket);
        if (requesting_user == NULL) {
            pthread_mutex_unlock(&users_mutex);
            free(command);
            free(timestamp);
            close(client_socket);
            return NULL;
        }
        
        int user_index = find_user(requesting_user);
        if (user_index == -1) {
            unsigned char response = 1; // USER DOES NOT EXIST
            send(client_socket, &response, 1, 0);
            pthread_mutex_unlock(&users_mutex);
            free(requesting_user);
            return NULL;
        }
        
        if (!users[user_index].is_connected) {
            unsigned char response = 2; // USER NOT CONNECTED
            send(client_socket, &response, 1, 0);
            pthread_mutex_unlock(&users_mutex);
            free(requesting_user);
            return NULL;
        }

        unsigned char response = 0;
        send(client_socket, &response, 1, 0);

        DIR *dir = opendir("users");
        int connected_users = 0;
        struct dirent *entry;
        
        while ((entry = readdir(dir)) != NULL) {
            if (entry->d_name[0] != '.') {
                char user_file[MAX_FILEPATH_LENGTH];
                snprintf(user_file, sizeof(user_file), "users/%s", entry->d_name);
                FILE *f = fopen(user_file, "r");
                if (f) {
                    char ip[INET_ADDRSTRLEN];
                    int port;
                    if (fscanf(f, "%s %d", ip, &port) == 2) {
                        if (strcmp(ip, "0.0.0.0") != 0 && port != 0) {
                            connected_users++;
                        }
                    }
                    fclose(f);
                }
            }
        }
        closedir(dir);

        char count_str[32];
        snprintf(count_str, sizeof(count_str), "%d", connected_users);
        send_message(client_socket, count_str);

        dir = opendir("users");
        while ((entry = readdir(dir)) != NULL) {
            if (entry->d_name[0] != '.') {
                char user_file[MAX_FILEPATH_LENGTH];
                char username[256];
                snprintf(user_file, sizeof(user_file), "users/%s", entry->d_name);
                
                strncpy(username, entry->d_name, sizeof(username));
                char *dot = strrchr(username, '.');
                if (dot) *dot = '\0';
                
                FILE *f = fopen(user_file, "r");
                if (f) {
                    char ip[INET_ADDRSTRLEN];
                    int port;
                    if (fscanf(f, "%s %d", ip, &port) == 2) {
                        if (strcmp(ip, "0.0.0.0") != 0 && port != 0) {
                            send_message(client_socket, username);
                            send_message(client_socket, ip);
                            char port_str[16];
                            snprintf(port_str, sizeof(port_str), "%d", port);
                            send_message(client_socket, port_str);
                        }
                    }
                    fclose(f);
                }
            }
        }
        closedir(dir);
        
        pthread_mutex_unlock(&users_mutex);
        free(requesting_user);
    }
    // LIST CONTENT <username>
    else if (strcmp(command, "LIST CONTENT") == 0) {
        char *requesting_user = receive_message(client_socket);
        char *target_user = receive_message(client_socket);
        
        if (requesting_user == NULL || target_user == NULL) {
            free(command);
            free(timestamp);
            if (requesting_user) free(requesting_user);
            if (target_user) free(target_user);
            close(client_socket);
            return NULL;
        }
        
        pthread_mutex_lock(&users_mutex);
        
        int requesting_index = find_user(requesting_user);
        int target_index = find_user(target_user);
        
        if (requesting_index == -1) {
            unsigned char response = 1;
            send(client_socket, &response, 1, 0);
        } else if (!users[requesting_index].is_connected) {
            unsigned char response = 2;
            send(client_socket, &response, 1, 0);
        } else if (target_index == -1) {
            unsigned char response = 3;
            send(client_socket, &response, 1, 0);
        } else {
            unsigned char response = 0;
            send(client_socket, &response, 1, 0);
            
            char user_dir[MAX_FILEPATH_LENGTH];
            snprintf(user_dir, sizeof(user_dir), "files/%s", target_user);
            
            DIR *dir = opendir(user_dir);
            int file_count = 0;
            
            if (dir) {
                struct dirent *entry;
                while ((entry = readdir(dir)) != NULL) {
                    if (entry->d_name[0] != '.' && 
                        strstr(entry->d_name, ".txt") != NULL) {
                        file_count++;
                    }
                }
                closedir(dir);
            }
            
            char count_str[32];
            snprintf(count_str, sizeof(count_str), "%d", file_count);
            send_message(client_socket, count_str);
            
            dir = opendir(user_dir);
            if (dir) {
                struct dirent *entry;
                while ((entry = readdir(dir)) != NULL) {
                    if (entry->d_name[0] != '.' && 
                        strstr(entry->d_name, ".txt") != NULL) {
                        char file_path[MAX_FILEPATH_LENGTH];
                        int path_len = snprintf(file_path, sizeof(file_path),
                                                "%s/%s", user_dir, entry->d_name);
                        if (path_len < 0 || path_len >= sizeof(file_path)) {
                            continue;
                        }

                        FILE *desc_file = fopen(file_path, "r");
                        if (desc_file) {
                            char description[MAX_DESCRIPTION_LENGTH];
                            if (fgets(description, sizeof(description), desc_file)) {
                                char *newline = strchr(description, '\n');
                                if (newline) *newline = '\0';
                                
                                char basename[MAX_FILEPATH_LENGTH];
                                strncpy(basename, entry->d_name, sizeof(basename));
                                char *dot = strrchr(basename, '.');
                                if (dot) *dot = '\0';
                                
                                char full_info[MAX_FILEPATH_LENGTH + MAX_DESCRIPTION_LENGTH];
                                snprintf(full_info, sizeof(full_info), "%s %s", basename, description);
                                send_message(client_socket, full_info);
                            }
                            fclose(desc_file);
                        }
                    }
                }
                closedir(dir);
            }
        }
        
        pthread_mutex_unlock(&users_mutex);
        free(requesting_user);
        free(target_user);
    }
    
    free(command);
    free(timestamp);
    close(client_socket);
    return NULL;
}

// Función para obtener la dirección IP de la interfaz eth0
void get_eth0_ip(char *ip_buffer, size_t buffer_size) {
    int fd;
    struct ifreq ifr;

    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("Error al crear el socket");
        exit(EXIT_FAILURE);
    }

    strncpy(ifr.ifr_name, "eth0", IFNAMSIZ - 1);
    if (ioctl(fd, SIOCGIFADDR, &ifr) < 0) {
        perror("Error al obtener la dirección IP de eth0");
        close(fd);
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in *ip_addr = (struct sockaddr_in *)&ifr.ifr_addr;
    strncpy(ip_buffer, inet_ntoa(ip_addr->sin_addr), buffer_size);

    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <puerto>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    int port = atoi(argv[1]);
    if (port < 1024 || port > 65535) {
        fprintf(stderr, "Error: El puerto debe estar en el rango 1024 <= puerto <= 65535\n");
        return EXIT_FAILURE;
    }
    
    max_users = 10;
    users = (User *)malloc(max_users * sizeof(User));
    if (users == NULL) {
        perror("Error al asignar memoria para usuarios");
        exit(EXIT_FAILURE);
    }
    
    signal(SIGINT, handle_sigint);
    
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error al crear el socket");
        free_resources();
        return EXIT_FAILURE;
    }
    
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("Error en setsockopt");
        close(server_socket);
        free_resources();
        return EXIT_FAILURE;
    }
    
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    char ip[INET_ADDRSTRLEN];
    get_eth0_ip(ip, sizeof(ip));
    if (inet_pton(AF_INET, ip, &server_addr.sin_addr) <= 0) {
        perror("Error al convertir la dirección IP");
        close(server_socket);
        free_resources();
        return EXIT_FAILURE;
    }
    
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error al vincular el socket");
        close(server_socket);
        free_resources();
        return EXIT_FAILURE;
    }
    
    if (listen(server_socket, MAX_CONNECTIONS) < 0) {
        perror("Error al escuchar");
        close(server_socket);
        free_resources();
        return EXIT_FAILURE;
    }
    
    struct sockaddr_in local_addr;
    socklen_t len = sizeof(local_addr);
    if (getsockname(server_socket, (struct sockaddr *)&local_addr, &len) < 0) {
        perror("Error getting local address");
        close(server_socket);
        free_resources();
        return EXIT_FAILURE;
    }
    
    char local_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(local_addr.sin_addr), local_ip, INET_ADDRSTRLEN);
    printf("init server %s:%d\n", local_ip, port);
    
    while (server_running) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        
        int *client_socket = malloc(sizeof(int));
        if (client_socket == NULL) {
            perror("Error al asignar memoria para socket cliente");
            continue;
        }
        
        *client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (*client_socket < 0) {
            if (errno == EINTR && !server_running) {
                free(client_socket);
                break;
            }
            perror("Error al aceptar conexión");
            free(client_socket);
            continue;
        }
        
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &(client_addr.sin_addr), client_ip, INET_ADDRSTRLEN);
        
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, client_socket) != 0) {
            perror("Error al crear hilo");
            free(client_socket);
            close(*client_socket);
            continue;
        }
        
        pthread_detach(thread_id);
    }
    
    close(server_socket);
    free_resources();
    
    return EXIT_SUCCESS;
}