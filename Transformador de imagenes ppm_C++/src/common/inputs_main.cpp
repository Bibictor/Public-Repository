#include "inputs_main.hpp"

constexpr int cinco = 5;

Entrada_Resize input_resize(const std::vector<std::string>& arguments){
  Entrada_Resize archivo;
  archivo.entrada = arguments[1];
  archivo.salida = arguments[2];
  archivo.ancho = std::stoul(arguments[4]);
  archivo.alto = std::stoul(arguments[cinco]);
  return archivo;
}

Ruta_Archivo input_compress(const std::vector<std::string>& arguments) {
  Ruta_Archivo archivo;
  archivo.entrada = arguments[1];
  archivo.salida = arguments[2];
  return archivo;
}