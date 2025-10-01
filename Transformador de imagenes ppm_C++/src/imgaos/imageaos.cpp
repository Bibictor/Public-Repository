#include "../common/binaryio.hpp"
#include "../common/cutfreq.hpp"
#include "imageaos.hpp"
#include <iostream>
#include <cmath>
#include <vector>


void info_AOS(const std::string& nombreArchivo) {

  ImagenAOS datos = leerPPM_AOS(nombreArchivo);

  std::cout << "Dimensiones: " << datos.ancho << "x" << datos.alto << "\n";
  std::cout << "Max Color: " << datos.max_color << "\n";

  size_t const total_pixels = datos.ancho * datos.alto;
  for (size_t i = 0; i < total_pixels; ++i) {
    auto const & [r, g, b] = datos.pixels[i];
      std::cout << "(" << r << ", " << g << ", " << b << ")\n";
    }
}

void maxlevel_AOS(const std::string& archivoEntrada, uint16_t const new_level, const std::string& archivoSalida) {
  ImagenAOS datos = leerPPM_AOS(archivoEntrada);

  for (size_t i = 0; i < datos.ancho * datos.alto; ++i) {
    datos.pixels[i].r = static_cast<uint16_t>((datos.pixels[i].r * new_level) / datos.max_color);
    datos.pixels[i].g = static_cast<uint16_t>((datos.pixels[i].g * new_level) / datos.max_color);
    datos.pixels[i].b = static_cast<uint16_t>((datos.pixels[i].b * new_level) / datos.max_color);
  }

  datos.max_color = new_level;
  escribirPPM_AOS(datos, archivoSalida);
}

void compress_AOS(const Ruta_Archivo & archivo) {
  Imagen_TablaRGB_AOS const datos = leer_PPM_y_tablaRGB_AOS(archivo.entrada);


  comprimirPPM_AOS(datos, archivo.salida);
}

namespace {
  struct Parametro_interpolado {
    //Estructura utilizada como parametro de interpolado_colores_AOS
    Pixel c_pixel ;
    double t_x = 0.0;
    Pixel pixel_xh;
    Pixel pixel_xl;
  };

  Pixel Interpolado_colores_AOS(Parametro_interpolado param) {
    //Calculo del color r correspondiente
    param.c_pixel.r = static_cast<uint16_t>((param.pixel_xl.r * (1 - param.t_x)) +
                (param.pixel_xh.r * param.t_x));
    //Calculo del color g correspondiente
    param.c_pixel.g = static_cast<uint16_t>((param.pixel_xl.g * (1 - param.t_x)) +
           (param.pixel_xh.g * param.t_x));
    //Calculo del color b correspondiente
    param.c_pixel.b = static_cast<uint16_t>((param.pixel_xl.b * (1 - param.t_x)) +
           (param.pixel_xh.b * param.t_x));
    //Devolvemos el pixel modificado
    return param.c_pixel;
  }

  ImagenAOS interpolado_AOS(const ImagenAOS& original, Dimensions dimensiones, ImagenAOS escalada) {
    //Escala del resize
    const double escala_x = static_cast<double>(original.ancho-1) / static_cast<double>(dimensiones.width-1);
    const double escala_y = static_cast<double>(original.alto-1) / static_cast<double>(dimensiones.height-1);
    Parametro_interpolado p_1;
    Parametro_interpolado p_2;
    Pixel c_1;
    Pixel c_2;
    Pixel interpolado;
    for (size_t y_nuevo = 0; y_nuevo < dimensiones.height; ++y_nuevo) {
      for (size_t x_nuevo = 0; x_nuevo < dimensiones.width; ++x_nuevo) {
        // Coordenadas correspondietes en la imagen original
        const double cord_x = static_cast<double>(x_nuevo) * escala_x;
        const double cord_y = static_cast<double>(y_nuevo) * escala_y;
        //Calculo de pixeles cercanos y de peso de cada uno de ellos(t_x)
        const auto x_l = static_cast<size_t>(std::floor(cord_x));
        const size_t x_h = std::min(static_cast<size_t>(std::ceil(cord_x)), original.ancho - 1);
        const auto y_l = static_cast<size_t>(std::floor(cord_y));
        const size_t y_h = std::min(static_cast<size_t>(std::ceil(cord_y)), original.alto - 1);
        const double t_x = cord_x - static_cast<double>(x_l);
        const double t_y = cord_y - static_cast<double>(y_l);
        //Modificamos las estructuras p_1 y p_2
        p_1.c_pixel = c_1;
        p_1.t_x = t_x;
        p_1.pixel_xh = original.pixels[(y_l * original.ancho) + x_h];
        p_1.pixel_xl = original.pixels[(y_l * original.ancho) + x_l];
        p_2.c_pixel = c_2;
        p_2.t_x = t_x;
        p_2.pixel_xh = original.pixels[(y_h * original.ancho) + x_h];
        p_2.pixel_xl = original.pixels[(y_h * original.ancho) + x_l];
        //Interpolaciion rgb de p_1 y p_2
        c_1 = Interpolado_colores_AOS(p_1);
        c_2 = Interpolado_colores_AOS(p_2);
        interpolado.r = static_cast<uint16_t>((c_1.r * (1 - t_y)) + (c_2.r * t_y));
        interpolado.g = static_cast<uint16_t>((c_1.g * (1 - t_y)) + (c_2.g * t_y));
        interpolado.b = static_cast<uint16_t>((c_1.b * (1 - t_y)) + (c_2.b * t_y));
        escalada.pixels[(y_nuevo * dimensiones.width) + x_nuevo] = interpolado;
      }
    }
    return escalada;
  }
}

void escalada_AOS(const Entrada_Resize & archivo) {
  //Convertimos el archivo en estructura
  const ImagenAOS original = leerPPM_AOS(archivo.entrada);
  Dimensions dimensiones;
  dimensiones.width = archivo.ancho;
  dimensiones.height = archivo.alto;
  //Creamos la imagen a escalar con las dimensiones correctas
  ImagenAOS escalada(dimensiones, original.max_color);
  //Realizamos la escalada
  escalada = interpolado_AOS(original, dimensiones, escalada);
  //Escribimos la imagen en el archivo de salida
  escribirPPM_AOS(escalada, archivo.salida);
}

void cutfreq_AOS(const std::string& archivoEntrada,std::size_t n,const std::string& archivoSalida){
  //Obtenemos la imagen
  const ImagenAOS imagen = leerPPM_(archivoEntrada);
  //Según su maxintensidad
  if (imagen.max_color>intensidad255) {
    //Obtenemos los pixeles y su freq
    Imagen_mapa imagenMapa = lectura_frecuencias16(archivoEntrada,imagen);
    //Ordenamos los pixeles por freq y rgb
    const std::vector<PixelFreq> least_freq = least_frequent(imagenMapa.frecuencia_pixeles);
    // Calculamos el color más cercano de cada pixel menos frequente
    const std::vector<Pixel>closest_pixels = find_closest_pixels(least_freq, n);
    // Sustituimos en la imagen y escribimos
    replace_pixels_write_AOS(imagenMapa.imagen, least_freq, closest_pixels, archivoSalida);
  }
  else{
    //Obtenemos los pixeles y su freq
    Imagen_mapa8 imagenMapa = lectura_frecuencias8(archivoEntrada,imagen);
    //Ordenamos los pixeles por freq y rgb
    const std::vector<PixelFreq> least_freq = least_frequent8(imagenMapa.frecuencia_pixeles8);
    // Calculamos el color más cercano de cada pixel menos frequente
    const std::vector<Pixel8>closest_pixels = find_closest_pixels8(least_freq, n);
    // Sustituimos en la imagen y escribimos
    replace_pixels_write_AOS8(imagenMapa.imagen, least_freq, closest_pixels, archivoSalida);
  }
}
