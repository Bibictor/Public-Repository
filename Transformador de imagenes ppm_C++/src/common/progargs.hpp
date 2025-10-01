#ifndef progargs_h
#define progargs_h

#include <string>
#include <vector>


bool es_numero(const std::string& str);
bool validar_parametros(int argc);
bool validar_info(int argc, const std::vector<std::string>& argv);
bool validar_maxlevel(int argc, const std::vector<std::string>& argv);
bool validar_resize(int argc, const std::vector<std::string>& argv);
bool validar_cutfreq(int argc, const std::vector<std::string>& argv);
bool validar_compress(int argc, const std::vector<std::string>& argv);


#endif