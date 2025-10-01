#include "../common/binaryio.hpp"
#include "../common/cutfreq.hpp"
#include "imagesoa.hpp"
#include <iostream>
#include <cmath>
#include <tuple>



void info_SOA(const std::string& nombreArchivo) {
  ImagenSOA datos = leerPPM_SOA(nombreArchivo);

  std::cout << "Dimensiones: " << datos.ancho << "x" << datos.alto << "\n";
  std::cout << "Max Color: " << datos.max_color << "\n";

  size_t const total_pixels = datos.ancho * datos.alto;
  for (size_t i = 0; i < total_pixels; ++i) {
    uint16_t const red = datos.r[i];
    uint16_t const green = datos.g[i];
    uint16_t const blue = datos.b[i];
    std::cout << "(" << red << ", " << green << ", " << blue << ")\n";
  }
}

void maxlevel_SOA(const std::string& archivoEntrada, uint16_t const new_level, const std::string& archivoSalida){
  ImagenSOA datos = leerPPM_SOA(archivoEntrada);

  for (size_t i = 0; i < datos.ancho * datos.alto; ++i) {
    datos.r[i] = static_cast<uint16_t>((datos.r[i]*new_level)/datos.max_color);
    datos.g[i] = static_cast<uint16_t>((datos.g[i]*new_level)/datos.max_color);
    datos.b[i] = static_cast<uint16_t>((datos.b[i]*new_level)/datos.max_color);
  }

  datos.max_color = new_level;
  escribirPPM_SOA(datos, archivoSalida);
}

void compress_SOA(const Ruta_Archivo & archivo) {
  Imagen_TablaRGB_SOA datos = leerPPM_y_tablaRGB_SOA(archivo.entrada);

  comprimirPPM_SOA(datos, archivo.salida);
}

namespace {
  struct Parametro_interpolado {
    //Estructura utilizada como parametro de interpolado_colores_SOA
    double t_x = 0.0;
    uint16_t pixel_r_xl = 0;
    uint16_t pixel_r_xh = 0;
    uint16_t pixel_g_xl = 0;
    uint16_t pixel_g_xh = 0;
    uint16_t pixel_b_xl = 0;
    uint16_t pixel_b_xh = 0;
  };

  std::tuple<int, int, int> Interpolado_colores_SOA(Parametro_interpolado param) {
    //Calculo del color r correspondiente
    const int c_r = static_cast<int>(round((param.pixel_r_xl * (1 - param.t_x)) +
               (param.pixel_r_xh * param.t_x)));
    //Calculo del color g correspondiente
    const int c_g = static_cast<int>(round((param.pixel_g_xl * (1 - param.t_x)) +
               (param.pixel_g_xh * param.t_x)));
    //Calculo del color b correspondiente
    const int c_b = static_cast<int>(round((param.pixel_b_xl * (1 - param.t_x)) +
               (param.pixel_b_xh * param.t_x)));
    //Devolvemos una tupla con los tres colores del pixel
    return  std::make_tuple(c_r, c_g, c_b);
  }
  ImagenSOA interpolado_SOA(const ImagenSOA& original, Dimensions dimensiones, ImagenSOA escalada) {
    const double escala_x = static_cast<double>(original.ancho-1) / static_cast<double>(dimensiones.width-1);
    const double escala_y = static_cast<double>(original.alto-1) / static_cast<double>(dimensiones.height-1);
    Parametro_interpolado p_1;
    Parametro_interpolado p_2;
    for (size_t y_nuevo = 0; y_nuevo < dimensiones.height; ++y_nuevo) {
      for (size_t x_nuevo = 0; x_nuevo < dimensiones.width; ++x_nuevo) {
        //Calculo de cordenadas correspondientes, pixeles cercanos y peso de cada uno de ellos(t_x)
        const double cord_x = static_cast<double>(x_nuevo) * escala_x;
        const double cord_y = static_cast<double>(y_nuevo) * escala_y;
        const auto x_l = static_cast<size_t>(std::floor(cord_x));
        const size_t x_h = std::min(static_cast<size_t>(std::ceil(cord_x)), original.ancho - 1);
        const auto y_l = static_cast<size_t>(std::floor(cord_y));
        const size_t y_h = std::min(static_cast<size_t>(std::ceil(cord_y)), original.alto - 1);
        const double t_x = cord_x - static_cast<double>(x_l);
        const double t_y = cord_y - static_cast<double>(y_l);
        //Modificacion de los structs
        p_1.t_x = t_x;
        p_1.pixel_r_xl = original.r[(y_l * original.ancho) + x_l];
        p_1.pixel_r_xh = original.r[(y_l * original.ancho) + x_h];
        p_1.pixel_g_xl = original.g[(y_l * original.ancho) + x_l];
        p_1.pixel_g_xh = original.g[(y_l * original.ancho) + x_h];
        p_1.pixel_b_xl = original.b[(y_l * original.ancho) + x_l];
        p_1.pixel_b_xh = original.b[(y_l * original.ancho) + x_h];
        p_2.t_x = t_x;
        p_2.pixel_r_xl = original.r[(y_h * original.ancho) + x_l];
        p_2.pixel_r_xh = original.r[(y_h * original.ancho) + x_h];
        p_2.pixel_g_xl = original.g[(y_h * original.ancho) + x_l];
        p_2.pixel_g_xh = original.g[(y_h * original.ancho) + x_h];
        p_2.pixel_b_xl = original.b[(y_h * original.ancho) + x_l];
        p_2.pixel_b_xh = original.b[(y_h * original.ancho) + x_h];
        //Interpolado de colores y de c1 y c2
        auto[ c1_r, c1_g, c1_b ]= Interpolado_colores_SOA(p_1);
        auto[ c2_r, c2_g, c2_b ]= Interpolado_colores_SOA(p_2);
        escalada.r[(y_nuevo * dimensiones.width) + x_nuevo] = static_cast<uint16_t>((c1_r * (1 - t_y)) + (c2_r * t_y));
        escalada.g[(y_nuevo * dimensiones.width) + x_nuevo] = static_cast<uint16_t>((c1_g * (1 - t_y)) + (c2_g * t_y));
        escalada.b[(y_nuevo * dimensiones.width) + x_nuevo] = static_cast<uint16_t>((c1_b * (1 - t_y)) + (c2_b * t_y));
      }
    }
    return escalada;
  }
}

void escalada_SOA(const Entrada_Resize & archivo) {
  //Convertimos el archivo en estructura
  const ImagenSOA original = leerPPM_SOA(archivo.entrada);
  Dimensions dimensiones;
  dimensiones.width = archivo.ancho;
  dimensiones.height = archivo.alto;
  //Creamos la imagen a escalar con las dimensiones correctas
  ImagenSOA escalada(dimensiones, original.max_color);
  //Realizamos la escalada
  escalada = interpolado_SOA(original, dimensiones, escalada);
  //Escribimos la imagen en el archivo de salida
  escribirPPM_SOA(escalada, archivo.salida);
}

void cutfreq_SOA(const std::string& archivoEntrada,std::size_t n,const std::string& archivoSalida){
  //Obtención de la imagen
  const ImagenSOA imagen = leerPPM_cfSOA(archivoEntrada);
  //Según su max_intensidad
  if (imagen.max_color>intensidad255){
    //Obtiene las freqs de cada pixel
    Imagen_mapaSOA16 imagenMapa = lectura_frecuencias_SOA16(archivoEntrada,imagen);
    //Ordena la lista de pixeles por freq y rgb
    const std::vector<PixelFreq> least_freq = least_frequent(imagenMapa.frecuencia_pixeles);
    //Obtiene los pixeles más cercanos a los menos freq
    const std::vector<Pixel>closest_pixels = find_closest_pixels(least_freq, n);
    //Sustituye los pixeles y escribe el archivo
    replace_pixels_write_SOA16(imagenMapa.imagen, least_freq, closest_pixels, archivoSalida);
  }
  else{
    //Obtiene las freqs de cada pixel
    Imagen_mapaSOA imagenMapa = lectura_frecuencias_SOA(archivoEntrada,imagen);
    //Ordena la lista de pixeles por freq y rgb
    const std::vector<PixelFreq> least_freq = least_frequent8(imagenMapa.frecuencia_pixeles);
    //Obtiene los pixeles más cercanos a los menos freq
    const std::vector<Pixel8>closest_pixels = find_closest_pixels8(least_freq, n);
    //Sustituye los pixeles y escribe el archivo
    replace_pixels_write_SOA(imagenMapa.imagen, least_freq, closest_pixels, archivoSalida);
  }
}
