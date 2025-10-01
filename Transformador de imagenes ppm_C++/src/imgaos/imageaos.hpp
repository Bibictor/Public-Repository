#ifndef IMAGAOS_H
#define IMAGAOS_H
#include "../common/binaryio.hpp"

#include <string>
#include <cstdint>

void info_AOS(const std::string& nombreArchivo);
void maxlevel_AOS(const std::string& archivoEntrada, uint16_t new_level, const std::string& archivoSalida);
void compress_AOS(const Ruta_Archivo & archivo);
void escalada_AOS(const Entrada_Resize & archivo);
void cutfreq_AOS(const std::string& archivoEntrada,std::size_t n,const std::string& archivoSalida);

#endif
