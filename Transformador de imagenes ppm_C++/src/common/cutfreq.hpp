#ifndef IMTOOL_2024_CUTFREQ_HPP
#define IMTOOL_2024_CUTFREQ_HPP
#include "binaryio.hpp"
#include <string>
#include <vector>
#include <cstdint>
#include <unordered_map>

constexpr uint16_t intensidad255     = 255;
const int dieciseis = 16;
const int ocho = 8;

//Struct con pixel y su freq
struct PixelFreq {
    Pixel pixel{};
    Pixel8 pixel8{};
    int frecuencia = 0;  // Inicializar frecuencia a 0 por defecto
};

// Función hash para Pixel
namespace std {
  template <>
  struct [[maybe_unused]] hash<Pixel> {
      size_t operator()(const Pixel& pix) const {
        return hash<int>()(pix.r) ^ hash<int>()(pix.g) ^ hash<int>()(pix.b);
      }
  };
  template <>
  struct [[maybe_unused]] hash<Pixel8> {
      size_t operator()(const Pixel8& pix) const {
        return static_cast<size_t>((pix.r << dieciseis) | (pix.g << ocho) | pix.b);
      }
  };
}
//Estructuras que contienen la imagen y un mapa con los pixeles y sus freq
struct Imagen_mapa{
    ImagenAOS imagen;
    std::unordered_map<Pixel, int> frecuencia_pixeles;
};
struct Imagen_mapa8{
    ImagenAOS imagen;
    std::unordered_map<Pixel8, int> frecuencia_pixeles8;
};
struct Imagen_mapaSOA{
    ImagenSOA imagen;
    std::unordered_map<Pixel8, int> frecuencia_pixeles;
                     };
struct Imagen_mapaSOA16{
    ImagenSOA imagen;
    std::unordered_map<Pixel, int> frecuencia_pixeles;
};

//AOS
ImagenAOS leerPPM_(const std::string& nombreArchivo);
Imagen_mapa lectura_frecuencias16(const std::string& nombreArchivo,ImagenAOS imagen);
Imagen_mapa8 lectura_frecuencias8(const std::string& nombreArchivo,ImagenAOS imagen);
void replace_pixels_write_AOS(ImagenAOS& imagen,
                              const std::vector<PixelFreq>& less_frequent_pixels,
                              const std::vector<Pixel>& closest_pixels,const std::string& nombreArchivo);
void replace_pixels_write_AOS8(ImagenAOS& imagen,
                               const std::vector<PixelFreq>& less_frequent_pixels,
                               const std::vector<Pixel8>& closest_pixels,const std::string& nombreArchivo);
//SOA

ImagenSOA leerPPM_cfSOA(const std::string& nombreArchivo);
Imagen_mapaSOA lectura_frecuencias_SOA(const std::string& nombreArchivo,ImagenSOA imagen);
Imagen_mapaSOA16 lectura_frecuencias_SOA16(const std::string& nombreArchivo,ImagenSOA imagen);
void replace_pixels_write_SOA(ImagenSOA& imagen,
                              const std::vector<PixelFreq>& less_frequent_pixels,
                              const std::vector<Pixel8>& closest_pixels,
                              const std::string& nombreArchivo);
void replace_pixels_write_SOA16(ImagenSOA& imagen,
                              const std::vector<PixelFreq>& less_frequent_pixels,
                              const std::vector<Pixel>& closest_pixels,
                              const std::string& nombreArchivo);
//COMMON

std::vector<PixelFreq> least_frequent(std::unordered_map<Pixel, int>& frecuencia_pixeles);
std::vector<PixelFreq> least_frequent8(std::unordered_map<Pixel8, int>& frecuencia_pixeles);
std::vector<Pixel> find_closest_pixels(const std::vector<PixelFreq>& pixel_frequencies, std::size_t n);
std::vector<Pixel8> find_closest_pixels8(const std::vector<PixelFreq>& pixel_frequencies, std::size_t n);

#endif  // IMTOOL_2024_CUTFREQ_HPP
