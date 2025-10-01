#ifndef IMAGE_SOA_H
#define IMAGE_SOA_H
#include "../common/binaryio.hpp"

#include <string>
#include <cstdint>

void info_SOA(const std::string& nombreArchivo);
void maxlevel_SOA(const std::string& archivoEntrada, uint16_t new_level, const std::string& archivoSalida);
void compress_SOA(const Ruta_Archivo & archivo);
void escalada_SOA(const Entrada_Resize & archivo);
void cutfreq_SOA(const std::string& archivoEntrada,std::size_t n,const std::string& archivoSalida);

#endif
