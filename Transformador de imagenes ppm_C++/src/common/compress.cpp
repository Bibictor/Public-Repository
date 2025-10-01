#include "compress.hpp"

void asignar_indices_AOS(std::map<Pixel, size_t> & tabla) {
  size_t posicion = 0;

  for (auto & [pixel, indice]: tabla) {
    indice = posicion++;
  }
}

void asignar_indices_SOA(std::map<std::vector<uint16_t>, size_t> & tabla) {
  size_t posicion = 0;

  for (auto & [pixel, indice]: tabla) {
    indice = posicion++;
  }
}
