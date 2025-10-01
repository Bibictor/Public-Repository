#ifndef binaryio_h
#define binaryio_h

#include <string>
#include <vector>
#include <cstdint>
#include <map>

struct Pixel {
    std::uint16_t r = 0;
    std::uint16_t g = 0;
    std::uint16_t b = 0;

    bool operator == (const Pixel& other) const {
      return (r == other.r) && (g == other.g) && (b == other.b);
    };

    bool operator < (const Pixel& other) const {
      return std::tie(r, g, b) < std::tie(other.r, other.g, other.b);
    };
};

struct Pixel8 {
    std::uint8_t r = 0;
    std::uint8_t g = 0;
    std::uint8_t b = 0;

    bool operator == (const Pixel8& other) const {
      return (r == other.r) && (g == other.g) && (b == other.b);
    };

    bool operator < (const Pixel8& other) const {
      return std::tie(r, g, b) < std::tie(other.r, other.g, other.b);
    };
};

struct Ruta_Archivo {
    std::string entrada;
    std::string salida;
};

struct Entrada_Resize {
    std::string entrada;
    std::string salida;
    size_t ancho = 0;
    size_t alto = 0;
};

struct Dimensions {
  size_t width = 0;
  size_t height = 0;
};

struct ImagenAOS {
  std::vector<Pixel> pixels;
  std::vector<Pixel8> pixels8;
  size_t ancho;
  size_t alto;
  uint16_t max_color;
  bool fallo = false;

  ImagenAOS(Dimensions const dim, uint16_t const maxCol)
    : pixels(dim.width * dim.height),
      ancho(dim.width),
      alto(dim.height),
      max_color(maxCol){}
};

struct ImagenSOA {
  std::vector<uint16_t> r;
  std::vector<uint16_t> g;
  std::vector<uint16_t> b;
  std::vector<uint8_t> r8;
  std::vector<uint8_t> g8;
  std::vector<uint8_t> b8;
  size_t ancho;
  size_t alto;
  uint16_t max_color;
  bool fallo = false;

  ImagenSOA(Dimensions const dim, uint16_t const maxCol)
       : r(dim.width * dim.height),
         g(dim.width * dim.height),
         b(dim.width * dim.height),
         ancho(dim.width),
         alto(dim.height),
         max_color(maxCol){
  }
};

struct Imagen_TablaRGB_AOS {
    std::vector<Pixel> pixels;
    std::map<Pixel, size_t> tabla_colores;
    size_t ancho;
    size_t alto;
    uint16_t max_color;
    bool fallo = false;

    Imagen_TablaRGB_AOS(Dimensions dim, uint16_t maxCol)
      : pixels(dim.width * dim.height),
        ancho(dim.width),
        alto(dim.height),
        max_color(maxCol){
    }
};

struct Imagen_TablaRGB_SOA {
    std::vector<uint16_t> r;
    std::vector<uint16_t> g;
    std::vector<uint16_t> b;
    std::map<std::vector<uint16_t>, size_t> tabla_colores;
    size_t ancho;
    size_t alto;
    int max_color;
    bool fallo = false;

    Imagen_TablaRGB_SOA(Dimensions dim, int maxCol)
      : r(dim.width * dim.height),
        g(dim.width * dim.height),
        b(dim.width * dim.height),
        ancho(dim.width),
        alto(dim.height),
        max_color(maxCol){
    }
};

ImagenAOS leerPPM_AOS(const std::string& nombreArchivo);
ImagenSOA leerPPM_SOA(const std::string& nombreArchivo);
void escribirPPM_AOS(ImagenAOS const &arrayEstructuras, const std::string& nombreArchivo);
void escribirPPM_SOA(ImagenSOA const &estructuraArrays, const std::string& nombreArchivo);

bool compararImagenes_AOS( const std::string& miArchivo,  const std::string& ArchivoResultado);
bool compararImagenes_SOA( const std::string& miArchivo,  const std::string& ArchivoResultado);

std::vector<char> leer_archivo_binario(const std::string& nombre_archivo);

// Funciones binarias: COMPRESS
Imagen_TablaRGB_AOS leer_PPM_y_tablaRGB_AOS(std::string const & nombreArchivo);
void comprimirPPM_AOS(Imagen_TablaRGB_AOS const & arrayEstructuras, std::string const & nombreArchivo);
Imagen_TablaRGB_SOA leerPPM_y_tablaRGB_SOA(std::string const & nombreArchivo);
void comprimirPPM_SOA(Imagen_TablaRGB_SOA &estructuraArrays, const std::string& nombreArchivo);

#endif