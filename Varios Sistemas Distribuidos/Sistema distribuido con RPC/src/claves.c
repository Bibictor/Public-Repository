#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "claves.h"
#include "claves_rpc.h"

#define FILE_NAME "storage.dat"

// Estructura que almacenamos en el fichero
typedef struct {
  int key;
  char value1[255];
  int N_value2;
  double V_value2[32];
  struct Coord value3;
} KeyValueTuple;


int destroy() {
  FILE *file = fopen(FILE_NAME, "wb"); // Sobrescribe el archivo
  if (!file) return -1;
  fclose(file);
  return 0;
}

// Función para insertar una tupla en el fichero
int set_value(int key, char *value1, int N_value2, double *V_value2, Coord value3) {
  FILE *file;
  KeyValueTuple tuple;

  if (strlen(value1) >= 255 || N_value2 < 1 || N_value2 > 32) {
    return -1;
  }

  // Abrimos el fichero en modo lectura/escritura (creamos si no existe)
  file = fopen(FILE_NAME, "rb+");
  if (!file) {
    file = fopen(FILE_NAME, "wb+");  // Si no existe, lo creamos
    if (!file) return -1;
  }

  // Verificar si la clave ya existe
  while (fread(&tuple, sizeof(KeyValueTuple), 1, file)) {
    if (tuple.key == key) {
      fclose(file);
      return -1;  // Error: clave duplicada
    }
  }

  // Creamos la nueva tupla
  tuple.key = key;
  strncpy(tuple.value1, value1, 255);
  tuple.N_value2 = N_value2;
  memcpy(tuple.V_value2, V_value2, N_value2 * sizeof(double));
  tuple.value3 = value3;

  // Escribimos la tupla al final del fichero
  fseek(file, 0, SEEK_END);
  fwrite(&tuple, sizeof(KeyValueTuple), 1, file);

  // Cerramos el fichero
  fclose(file);

  return 0;  // Éxito
}

int get_value(int key, char *value1, int *N_value2, double *V_value2, Coord *value3) {
  FILE *file = fopen(FILE_NAME, "rb");
  if (!file) return -1;

  KeyValueTuple tuple;

  // Recorremos el archivo buscando la clave
  while (fread(&tuple, sizeof(KeyValueTuple), 1, file)) {
    if (tuple.key == key) {
      strncpy(value1, tuple.value1, 255);
      *N_value2 = tuple.N_value2;
      memcpy(V_value2, tuple.V_value2, tuple.N_value2 * sizeof(double));
      *value3 = tuple.value3;

      fclose(file);
      return 0; // Éxito
    }
  }
  printf("\nTupla encontrada:\n");
  printf("Clave: %d\n", tuple.key);
  printf("Cadena: %s\n", tuple.value1);
  printf("Vector (%d elementos): ", tuple.N_value2);
  for (int i = 0; i < tuple.N_value2; i++) {
    printf("%lf ", tuple.V_value2[i]);
  }
  printf("\nCoordenadas: (%d, %d)\n", tuple.value3.x, tuple.value3.y);

  fclose(file);
  return -1; // Clave no encontrada
}

int modify_value(int key, char *value1, int N_value2, double *V_value2, Coord value3) {
  if (strlen(value1) >= 255 || N_value2 < 1 || N_value2 > 32) return -1; // Validación

  FILE *file = fopen(FILE_NAME, "rb+");
  if (!file) return -1;

  KeyValueTuple tuple;
  long pos;

  // Buscamos la clave
  while ((pos = ftell(file)) >= 0 && fread(&tuple, sizeof(KeyValueTuple), 1, file)) {
    if (tuple.key == key) {
      // Modificamos los valores
      strncpy(tuple.value1, value1, 255);
      tuple.N_value2 = N_value2;
      memcpy(tuple.V_value2, V_value2, N_value2 * sizeof(double));
      tuple.value3 = value3;

      // Volvemos atrás y escribimos la tupla modificada
      fseek(file, pos, SEEK_SET);
      fwrite(&tuple, sizeof(KeyValueTuple), 1, file);
      fclose(file);
      return 0; // Éxito
    }
  }

  fclose(file);
  return -1; // Clave no encontrada
}

int delete_key(int key) {
  FILE *file = fopen(FILE_NAME, "rb");
  if (!file) return -1;

  FILE *temp = fopen("temp.dat", "wb");
  if (!temp) {
    fclose(file);
    return -1;
  }

  KeyValueTuple tuple;
  int found = 0;

  while (fread(&tuple, sizeof(KeyValueTuple), 1, file)) {
    if (tuple.key == key) {
      found = 1; // No copiamos esta tupla
    } else {
      fwrite(&tuple, sizeof(KeyValueTuple), 1, temp);
    }
  }

  fclose(file);
  fclose(temp);

  if (found) {
    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);
    return 0; // Éxito
  } else {
    remove("temp.dat");
    return -1; // Clave no encontrada
  }
}

int exist(int key) {
  FILE *file = fopen(FILE_NAME, "rb");
  if (!file) return 0;

  KeyValueTuple tuple;

  while (fread(&tuple, sizeof(KeyValueTuple), 1, file)) {
    if (tuple.key == key) {
      fclose(file);
      return 1; // La clave existe
    }
  }

  fclose(file);
  return 0; // No existe
}
