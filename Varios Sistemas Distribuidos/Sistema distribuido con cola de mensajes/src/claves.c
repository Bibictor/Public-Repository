#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "claves.h"

#define FILE_NAME "storage.dat"

// Estructura tupla
typedef struct {
  int key;
  char value1[255];
  int N_value2;
  double V_value2[32];
  struct Coord value3;
} Tupla;


int destroy() {
  FILE *file = fopen(FILE_NAME, "wb"); // Sobrescribe el archivo
  if (!file) return -1;
  fclose(file);
  return 0;
}


int set_value(int key, char *value1, int N_value2, double *V_value2, struct Coord value3) {
  FILE *file;
  Tupla tuple;

  if (strlen(value1) >= 255 || N_value2 < 1 || N_value2 > 32) {
    return -1;
  }

  file = fopen(FILE_NAME, "rb+");
  if (!file) {
    file = fopen(FILE_NAME, "wb+");
    if (!file) return -1;
  }

  while (fread(&tuple, sizeof(Tupla), 1, file)) {
    if (tuple.key == key) {
      fclose(file);
      return -1;
    }
  }

  tuple.key = key; // Asignamos la clave a la tupla
  strncpy(tuple.value1, value1, 255); // Copiamos la cadena "value1" adentro de la tupla
  tuple.N_value2 = N_value2; // Establecemos la dimensión del vector
  memcpy(tuple.V_value2, V_value2, N_value2 * sizeof(double)); // Copiamos el espacio vectorial desde el puntero "V_value2"
  tuple.value3 = value3; // Copiamos el valor "value3" 

  // Escribimos la tupla al final del fichero
  fseek(file, 0, SEEK_END);
  fwrite(&tuple, sizeof(Tupla), 1, file);

  fclose(file);

  return 0;
}

int get_value(int key, char *value1, int *N_value2, double *V_value2, struct Coord *value3) {
  FILE *file = fopen(FILE_NAME, "rb");
  if (!file) return -1;

  Tupla tuple;

  // Recorremos el archivo buscando la clave y en caso positivo, extraemos la info a los parametros
  while (fread(&tuple, sizeof(Tupla), 1, file)) {
    if (tuple.key == key) {
      strncpy(value1, tuple.value1, 255);
      *N_value2 = tuple.N_value2;
      memcpy(V_value2, tuple.V_value2, tuple.N_value2 * sizeof(double));
      *value3 = tuple.value3;  

      fclose(file);
      return 0;
    }
  }
  fclose(file);
  return -1;
}

int modify_value(int key, char *value1, int N_value2, double *V_value2, struct Coord value3) {
  if (strlen(value1) >= 255 || N_value2 < 1 || N_value2 > 32) return -1; // Validación de parametros

  FILE *file = fopen(FILE_NAME, "rb+");
  if (!file) return -1;

  Tupla tuple;
  long pos;

  // Buscamos la clave, mientras haya tuplas disponibles durante la lectura secuencial del archivo, guardando la 
  // posición actual del puntero en "pos"
  while ((pos = ftell(file)) >= 0 && fread(&tuple, sizeof(Tupla), 1, file)) {
    if (tuple.key == key) {
      //Proceso similar que en el "set_value"
      strncpy(tuple.value1, value1, 255);
      tuple.N_value2 = N_value2;
      memcpy(tuple.V_value2, V_value2, N_value2 * sizeof(double));
      tuple.value3 = value3;

      // Volvemos atrás y escribimos la tupla modificada
      fseek(file, pos, SEEK_SET);
      fwrite(&tuple, sizeof(Tupla), 1, file);
      fclose(file);
      return 0;
    }
  }

  fclose(file);
  return -1;
}

int delete_key(int key) {
  FILE *file = fopen(FILE_NAME, "rb");
  if (!file) return -1;

  // Abrimos archivo temporal
  FILE *temp = fopen("temp.dat", "wb");
  if (!temp) {
    fclose(file);
    return -1;
  }

  Tupla tuple;
  int found = 0;

  // Escribimos todas las tuplas que NO coincidan con la clave en el archivo temporal
  while (fread(&tuple, sizeof(Tupla), 1, file)) {
    if (tuple.key == key) {
      found = 1;
    } else {
      fwrite(&tuple, sizeof(Tupla), 1, temp);
    }
  }

  fclose(file);
  fclose(temp);

  // Si se ha encontrado la tupla correspondiente, eliminamos el archivo inicial y lo sustituimos por el temporal
  if (found) {
    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);
    return 0;
  } else {
    remove("temp.dat");
    return -1;
  }
}

int exist(int key) {
  FILE *file = fopen(FILE_NAME, "rb");
  if (!file) return 0;

  Tupla tuple;

  // Busca en el archivo, si lo encuentra 1, si no lo encuentra 0
  while (fread(&tuple, sizeof(Tupla), 1, file)) {
    if (tuple.key == key) {
      fclose(file);
      return 1;
    }
  }
  fclose(file);
  return 0;
}