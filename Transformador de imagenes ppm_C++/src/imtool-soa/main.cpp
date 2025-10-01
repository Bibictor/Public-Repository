#include "../common/progargs.hpp"
#include "../imgsoa/imagesoa.hpp"
#include "../common/inputs_main.hpp"

#include <iostream>
#include <span>

int main(int const argc, char **argv) {
  std::span<char*> const args_view{argv, static_cast<std::size_t>(argc)};
  std::vector<std::string> const arguments(args_view.begin(), args_view.end());

  if(validar_parametros(argc)) {
    if (arguments[3] == "info" && validar_info(argc, arguments)){
      info_SOA(arguments[1]);
      return 0;
    }
    if (arguments[3] == "maxlevel" &&  validar_maxlevel(argc, arguments)) {
      maxlevel_SOA(arguments[1], static_cast<uint16_t>(std::stoi(arguments[4])), arguments[2]);
      return 0;
    }
    if (arguments[3] == "resize" && validar_resize(argc, arguments)) {
      const Entrada_Resize archivo = input_resize(arguments);
      escalada_SOA(archivo);
      return 0;
    }
    if (arguments[3] == "cutfreq" && validar_cutfreq(argc, arguments)) {
      cutfreq_SOA(arguments[1],std::stoul(arguments[4]),arguments[2]);

      return 0;
    }
    if (arguments[3] == "compress" && validar_compress(argc, arguments)) {
      const Ruta_Archivo archivo = input_compress(arguments);
      compress_SOA(archivo);
      return 0;
    }
  }
  std::cerr << "Invalid option:" << arguments[3] << "\n";
  return -1;
}