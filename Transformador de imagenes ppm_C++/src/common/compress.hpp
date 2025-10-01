#ifndef compress_hpp
#define compress_hpp

#include "binaryio.hpp"

#include <iostream>
#include <map>
#include <vector>

void asignar_indices_AOS(std::map<Pixel, size_t> & tabla);
void asignar_indices_SOA(std::map<std::vector<uint16_t>, size_t> & tabla);

#endif
