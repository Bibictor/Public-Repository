#include "binaryio.hpp"
#include "compress.hpp"

#include <fstream>
#include <iostream>

constexpr int intensidad255     = 255;
constexpr uint16_t intensidad65535   = 65535;
constexpr int salto_comentarios = 256;
constexpr int num_2_a_8         = 256;
constexpr int num_2_a_16        = 65536;
constexpr long num_2_a_32       = 4294967296;

namespace {
  std::uint16_t read_binary16(std::istream & input, int lectura) {
    std ::uint16_t value = 0;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    input.read(reinterpret_cast<char *>(&value), lectura);
    return value;
  }

  void write_binary16(std::ostream & output, std::uint16_t const & value, int lectura) {
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    output.write(reinterpret_cast<char const *>(&value), lectura);
  }

  void write_index(std::ostream & output, std::size_t const & value, int lectura) {
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    output.write(reinterpret_cast<char const *>(&value), lectura);
  }
}


ImagenAOS leerPPM_AOS(const std::string& nombreArchivo) {
  std::ifstream archivo(nombreArchivo, std::ios::binary);
  Dimensions const dim;
  ImagenAOS imagen(dim, 0);

  if (!archivo.is_open()) {
    std::cerr << "Error al abrir el archivo." << '\n';
    imagen.fallo = true;
  }

  std::string tipo;
  archivo >> tipo;
  if (tipo != "P6") {
    std::cerr << "Formato no soportado. Se requiere P6." << '\n';
    imagen.fallo = true;
  }
  archivo >> imagen.ancho >> imagen.alto >> imagen.max_color;


  int lectura = 1;
  if (imagen.max_color > intensidad255) {
    lectura = 2;
  }
    archivo.ignore(salto_comentarios, '\n');

    imagen.pixels.resize(imagen.ancho * imagen.alto);
    for (size_t i = 0; i < imagen.ancho * imagen.alto; ++i) {
      imagen.pixels[i].r = read_binary16(archivo,lectura);
      imagen.pixels[i].g = read_binary16(archivo, lectura);
      imagen.pixels[i].b = read_binary16(archivo, lectura);
    }
    archivo.close();
    return imagen;
}
ImagenSOA leerPPM_SOA(const std::string&nombreArchivo){

  std::ifstream archivo(nombreArchivo, std::ios::binary);
  Dimensions const dim;
  ImagenSOA imagen(dim, 0);

  if (!archivo.is_open()) {
    std::cerr << "Error al abrir el archivo." << '\n';
    imagen.fallo = true;
  }

  std::string tipo;
  archivo >> tipo;
  if (tipo != "P6") {
    std::cerr << "Formato no soportado. Se requiere P6." << '\n';
    imagen.fallo = true;
  }

  archivo >> imagen.ancho >> imagen.alto >> imagen.max_color;

  int lectura = 1;
  if (imagen.max_color > intensidad255){
    lectura = 2;
  }
  archivo.ignore(salto_comentarios, '\n');

  imagen.r.resize(imagen.ancho * imagen.alto);
  imagen.g.resize(imagen.ancho * imagen.alto);
  imagen.b.resize(imagen.ancho * imagen.alto);

  for (size_t i = 0; i < imagen.ancho * imagen.alto; ++i) {
    imagen.r[i] = read_binary16(archivo, lectura);
    imagen.g[i] = read_binary16(archivo, lectura);
    imagen.b[i] = read_binary16(archivo, lectura);
  }

  archivo.close();
  return imagen;
}

void escribirPPM_AOS(const ImagenAOS &arrayEstructuras, const std::string& nombreArchivo) {

  if (arrayEstructuras.ancho <= 0 || arrayEstructuras.alto <= 0 || arrayEstructuras.max_color <= 0) {
    std::cerr << "Dimensiones o valor de color no válidos."<< '\n';
  }

  std::ofstream archivo(nombreArchivo, std::ios::binary);
  if (!archivo) {
    std::cerr << "Error al abrir el archivo para escritura." << '\n';
    return;
  }

  archivo << "P6\n" << arrayEstructuras.ancho << " " << arrayEstructuras.alto << "\n"
  << arrayEstructuras.max_color << "\n";


  int lectura = 1;
  if (arrayEstructuras.max_color > intensidad255) {
    lectura = 2;
  }

  for (size_t i = 0; i < arrayEstructuras.ancho * arrayEstructuras.alto; ++i) {
    write_binary16(archivo, arrayEstructuras.pixels[i].r, lectura);
    write_binary16(archivo, arrayEstructuras.pixels[i].g, lectura);
    write_binary16(archivo, arrayEstructuras.pixels[i].b, lectura);
  }

  archivo.close();
}

void escribirPPM_SOA(ImagenSOA const &estructuraArrays, const std::string& nombreArchivo) {
 if (estructuraArrays.ancho <= 0 || estructuraArrays.alto <= 0 || estructuraArrays.max_color <= 0
    || estructuraArrays.max_color > intensidad65535) {
    std::cerr << "Dimensiones o valor de color no válidos."<< '\n';
  }

  std::ofstream archivo(nombreArchivo, std::ios::binary);
  if (!archivo) {
    std::cerr << "Error al abrir el archivo para escritura." << '\n';
    return;
  }

  archivo << "P6\n" << estructuraArrays.ancho << " " << estructuraArrays.alto<< "\n"
  << estructuraArrays.max_color << "\n";

  int lectura = 1;
  if (estructuraArrays.max_color > intensidad255) {
    lectura = 2;
  }

  for (size_t i = 0; i < estructuraArrays.ancho * estructuraArrays.alto; ++i) {
    write_binary16(archivo, estructuraArrays.r[i], lectura);
    write_binary16(archivo, estructuraArrays.g[i], lectura);
    write_binary16(archivo, estructuraArrays.b[i], lectura);
  }

  archivo.close();
}
/* ---------------------------- */
/* FUNCIONES BINARIAS: COMPRESS */
/* ---------------------------- */
Imagen_TablaRGB_AOS leer_PPM_y_tablaRGB_AOS(std::string const & nombreArchivo) {
  std::ifstream archivo(nombreArchivo, std::ios::binary);
  Dimensions const dim;
  Imagen_TablaRGB_AOS imagen(dim, 0);

  if (!archivo.is_open()) {
    std::cerr << "Error al abrir el archivo." << '\n';
    imagen.fallo = true;
    return imagen;
  }

  std::string tipo;
  archivo >> tipo;

  if (tipo != "P6") {
    std::cerr << "Formato no soportado. Se requiere P6." << '\n';
    imagen.fallo = true;
    return imagen;
  }
  archivo >> imagen.ancho >> imagen.alto >> imagen.max_color;

  int lectura = 1;
  if (imagen.max_color > intensidad255) { lectura = 2; }
  archivo.ignore(salto_comentarios, '\n');

  imagen.pixels.resize(imagen.ancho * imagen.alto);
  for (size_t i = 0; i < imagen.ancho * imagen.alto; ++i) {
    imagen.pixels[i].r = read_binary16(archivo, lectura);
    imagen.pixels[i].g = read_binary16(archivo, lectura);
    imagen.pixels[i].b = read_binary16(archivo, lectura);

    imagen.tabla_colores.insert({imagen.pixels[i], 0});
  }
  asignar_indices_AOS(imagen.tabla_colores);

  archivo.close();
  return imagen;
}

void comprimirPPM_AOS(Imagen_TablaRGB_AOS const & arrayEstructuras, std::string const & nombreArchivo) {
  if (arrayEstructuras.ancho <= 0 || arrayEstructuras.alto <= 0 ||
      arrayEstructuras.max_color <= 0) {
    std::cerr << "Dimensiones o valor de color no válidos." << '\n';
    return;
  }

  std::ofstream archivo(nombreArchivo, std::ios::binary);
  if (!archivo) {
    std::cerr << "Error al abrir el archivo para escritura." << '\n';
    return;
  }

  archivo << "C6" << " " << arrayEstructuras.ancho << " " << arrayEstructuras.alto << " "
          << arrayEstructuras.max_color << " " << arrayEstructuras.tabla_colores.size() << "\n";

  int lectura = 1;
  if (arrayEstructuras.max_color > intensidad255) { lectura = 2; }

  for (const auto& [color, indice] : arrayEstructuras.tabla_colores) {
    write_binary16(archivo, color.r , lectura);
    write_binary16(archivo, color.g, lectura);
    write_binary16(archivo, color.b, lectura);
  }

  lectura = 1;
  if (arrayEstructuras.tabla_colores.size() > num_2_a_8) {lectura = 2;}
  else if (arrayEstructuras.tabla_colores.size() > num_2_a_16) {lectura = 4;}
  else if (arrayEstructuras.tabla_colores.size() > num_2_a_32) {
    std::cerr << "No se soportan tablas de colores mayores a " << num_2_a_32 << ".\n";
    return;
  }

  for (const auto color : arrayEstructuras.pixels) {
    write_index(archivo,  arrayEstructuras.tabla_colores.find(color)->second, lectura);
  }

  archivo.close();
}

Imagen_TablaRGB_SOA leerPPM_y_tablaRGB_SOA(std::string const & nombreArchivo){
  std::ifstream archivo(nombreArchivo, std::ios::binary);
  Dimensions const dim;
  Imagen_TablaRGB_SOA imagen(dim, 0);

  if (!archivo.is_open()) {
    std::cerr << "Error al abrir el archivo." << '\n';
    imagen.fallo = true;
    return imagen;
  }

  std::string tipo;
  archivo >> tipo;
  if (tipo != "P6") {
    std::cerr << "Formato no soportado. Se requiere P6." << '\n';
    imagen.fallo = true;
    return imagen;
  }

  archivo >> imagen.ancho >> imagen.alto >> imagen.max_color;

  int lectura = 1;
  if (imagen.max_color > intensidad255){
    lectura = 2;
  }
  archivo.ignore(salto_comentarios, '\n');
  imagen.r.resize(imagen.ancho * imagen.alto);
  imagen.g.resize(imagen.ancho * imagen.alto);
  imagen.b.resize(imagen.ancho * imagen.alto);

  for (size_t i = 0; i < imagen.ancho * imagen.alto; ++i) {
    imagen.r[i] = read_binary16(archivo, lectura);
    imagen.g[i] = read_binary16(archivo, lectura);
    imagen.b[i] = read_binary16(archivo, lectura);
    imagen.tabla_colores.insert({{imagen.r[i], imagen.g[i], imagen.b[i]}, 0});
  }
  asignar_indices_SOA(imagen.tabla_colores);

  archivo.close();
  return imagen;
}

void comprimirPPM_SOA(Imagen_TablaRGB_SOA &estructuraArrays, const std::string& nombreArchivo) {
  if (estructuraArrays.ancho <= 0 || estructuraArrays.alto <= 0 || estructuraArrays.max_color <= 0
      || estructuraArrays.max_color > intensidad65535) {
    std::cerr << "Dimensiones o valor de color no válidos."<< '\n';
    return;
  }

  std::ofstream archivo(nombreArchivo, std::ios::binary);
  if (!archivo) {
    std::cerr << "Error al abrir el archivo para escritura." << '\n';
    return;
  }

  archivo << "C6" << " " << estructuraArrays.ancho << " " << estructuraArrays.alto << " "
          << estructuraArrays.max_color << " " << estructuraArrays.tabla_colores.size() << "\n";

  int lectura = 1;
  if (estructuraArrays.max_color > intensidad255) {
    lectura = 2;
  }

  for (const auto& [color, indice] : estructuraArrays.tabla_colores) {
    write_binary16(archivo, color[0] , lectura);
    write_binary16(archivo, color[1], lectura);
    write_binary16(archivo, color[2], lectura);
  }

  lectura = 1;
  if (estructuraArrays.tabla_colores.size() > num_2_a_8) {lectura = 2;}
  else if (estructuraArrays.tabla_colores.size() > num_2_a_16) {lectura = 4;}
  else if (estructuraArrays.tabla_colores.size() > num_2_a_32) {
    std::cerr << "No se soportan tablas de colores mayores a " << num_2_a_32 << ".\n";
    return;
  }

  for (size_t i = 0; i < estructuraArrays.ancho * estructuraArrays.alto; ++i) {
    write_index(archivo, estructuraArrays.tabla_colores.find({estructuraArrays.r[i], estructuraArrays.g[i], estructuraArrays.b[i]})->second, lectura);
  }

  archivo.close();
}

bool compararImagenes_AOS( const std::string& miArchivo,  const std::string& ArchivoResultado) {
  const ImagenAOS original = leerPPM_AOS(miArchivo);
  const ImagenAOS resultado = leerPPM_AOS(ArchivoResultado);
  const int diferencia_color = 5;

  if ((original.ancho != resultado.ancho)||(original.alto != resultado.alto)) {
    return false;
  }
  const size_t dimensiones = original.ancho * original.alto;
  for (size_t i = 0; i < dimensiones; ++i) {
    if ((abs(original.pixels[i].r - resultado.pixels[i].r) > diferencia_color) || (abs(original.pixels[i].g - resultado.pixels[i].g) > diferencia_color) || (abs(original.pixels[i].b - resultado.pixels[i].b) > diferencia_color)) {
      std::cerr << "Diferencia encontrada en el píxel " << i << '\n';
      return false;
    }
  }
  return true;
}

bool compararImagenes_SOA( const std::string& miArchivo,  const std::string& ArchivoResultado) {
  const ImagenSOA original = leerPPM_SOA(miArchivo);
  const ImagenSOA resultado = leerPPM_SOA(ArchivoResultado);
  const int diferencia_color = 5;

  if ((original.ancho != resultado.ancho)||(original.alto != resultado.alto)) {
    return false;
  }
  const size_t dimensiones = original.ancho * original.alto;
  for (size_t i = 0; i < dimensiones; ++i) {
    if ((abs(original.r[i] - resultado.r[i]) > diferencia_color) || (abs(original.g[i] - resultado.g[i]) > diferencia_color) || (abs(original.b[i] - resultado.b[i]) > diferencia_color)) {
      std::cerr << "Diferencia encontrada en el píxel " << i << '\n';
      return false;
    }
  }
  return true;
}

std::vector<char> leer_archivo_binario(const std::string& nombre_archivo) {
  std::ifstream archivo(nombre_archivo, std::ios::binary);

  std::vector<char> contenido;
  char byte = 0;

  for (archivo.get(byte); archivo; archivo.get(byte)) {
    contenido.push_back(byte);
  }
  return contenido;
}