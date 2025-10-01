#include "../common/progargs.hpp"


#include <algorithm>
#include <cctype>
#include <cstring>
#include <iostream>
#include <string>

constexpr int max_arg = 5;
constexpr int max_arg_resize = 6;
constexpr int max_intensity = 65535;



bool es_numero(const std::string& str) {
  return std::ranges::all_of(str, [](auto character) {
      return std::isdigit(character);
  });
}


bool validar_parametros(int const argc) {
  if (argc < 3) {
    std::cerr << "Error:Invalid number of arguments:" << argc << '\n';
    return false;
  }
  return true;
}

bool validar_info(int const argc, const std::vector<std::string>& argv) {
  if (argc != 4) {
    std::cerr << "Error:Invalid extra arguments for info:";
    for (size_t i = max_arg; i < static_cast<size_t>(argc); ++i) { std::cerr << " " << argv[i]; }
    std::cerr << '\n';
    return false;
  }
  return true;
}

bool validar_maxlevel(int const argc, const std::vector<std::string>& argv) {
  if (argc != max_arg) {
    std::cerr << "Error:Invalid number of extra arguments for maxlevel:" << argc - 4 << '\n';
    return false;
  }
  if (!es_numero(argv[4])) {
    std::cerr << "Error: Invalid maxlevel:" << argv[4] << '\n';
    return false;
  }
  if (std::stoi(argv[4]) > max_intensity || std::stoi(argv[4]) < 0) {
    std::cerr << "Error: Invalid maxlevel:" << argv[4] << '\n';
    return false;
  }
  return true;
}
bool validar_resize(int const argc, const std::vector<std::string>& argv) {
  if (argc != max_arg_resize) {
    std::cerr << "Error:Invalid number of extra arguments for resize:" << argc - 4 << '\n';
    return false;
  }
  if (!es_numero(argv[4])||std::stoi(argv[4]) < 0) {
    std::cerr << "Error: Invalid resize width:" << argv[4] << '\n';
    return false;
  }
  if (!es_numero(argv[max_arg]) || std::stoi(argv[max_arg]) < 0) {
    std::cerr << "Error: Invalid resize  height:" << argv[max_arg] << '\n';
    return false;
  }
  return true;
}

bool validar_cutfreq(int const argc, const std::vector<std::string>& argv) {
  if (argc != max_arg) {
  std::cerr << "Error: Invalid number of extra arguments for cutfreq:" << argc - 4 << '\n';
  return false;
}
  if (!es_numero(argv[4]) || std::stoi(argv[4]) < 0) {
  std::cerr << "Error: Invalid cutfreq:" << argv[4] << '\n';
  return false;
}
return true;
}


bool validar_compress(int const argc, const std::vector<std::string>& argv) {
  if (argc != 4) {
    std::cerr << "Error:Invalid extra arguments for compress:";
    for (size_t i = max_arg; i < static_cast<size_t>(argc); ++i) { std::cerr << " " << argv[i]; }
    std::cerr << '\n';
    return false;
  }
  return true;
}