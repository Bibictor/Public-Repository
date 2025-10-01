#include "cutfreq.hpp"
#include "binaryio.hpp"

#include <fstream>
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <unordered_map>

static constexpr int salto_comentarios = 256;

//Funciones propias read y write binary dependiendo del tamaño del rgb
namespace {
  std :: uint16_t read_binary16(std::istream & input) {
    std :: uint16_t value= 0;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    input.read(reinterpret_cast<char*>(&value), sizeof(value));
    return value;
  }
  void write_binary16(std::ostream & output, std::uint16_t const & value) {
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    output.write(reinterpret_cast<char const*>(&value), sizeof(value));
  }

  std :: uint8_t read_binary8(std::istream & input) {
    std :: uint8_t value=0;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    input.read(reinterpret_cast<char*>(&value), sizeof(value));
    return value;
  }
  void write_binary8(std::ostream & output, std::uint8_t const & value) {
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    output.write(reinterpret_cast<char const*>(&value), sizeof(value));
  }

}



// Comparador para PixelFreq
static const auto pixelFreqComparator = [](const PixelFreq& pix1, const PixelFreq& pix2) {
  if (pix1.frecuencia != pix2.frecuencia) {
    return pix1.frecuencia < pix2.frecuencia;  // Menor frecuencia tiene prioridad
  }
  // Desempate en caso de frecuencias iguales
  if (pix1.pixel.b != pix2.pixel.b) {
    return pix1.pixel.b > pix2.pixel.b;  // Prioriza mayor valor de b
  }
  if (pix1.pixel.g != pix2.pixel.g) {
    return pix1.pixel.g > pix2.pixel.g;  // Prioriza mayor valor de g
  }
  return pix1.pixel.r > pix2.pixel.r;      // Prioriza mayor valor de r
};

static const auto pixelFreqComparator8 = [](const PixelFreq& pix1, const PixelFreq& pix2) {
  if (pix1.frecuencia != pix2.frecuencia) {
    return pix1.frecuencia < pix2.frecuencia;  // Menor frecuencia tiene prioridad
  }
  // Desempate en caso de frecuencias iguales
  if (pix1.pixel8.b != pix2.pixel8.b) {
    return pix1.pixel8.b > pix2.pixel8.b;  // Prioriza mayor valor de b
  }
  if (pix1.pixel8.g != pix2.pixel8.g) {
    return pix1.pixel8.g > pix2.pixel8.g;  // Prioriza mayor valor de g
  }
  return pix1.pixel8.r > pix2.pixel8.r;      // Prioriza mayor valor de r
};



//FUNCIONES CUTFREQ AOS

//FUNCIÓN PARA CONOCER LA MAX INTENSIDAD
ImagenAOS leerPPM_(const std::string& nombreArchivo) {
  std::ifstream archivo(nombreArchivo, std::ios::binary);
  Dimensions const dim;
  ImagenAOS imagen(dim, 0);

  if (!archivo.is_open()) {
    std::cerr << "Error al abrir el archivo." << '\n'; //Si no se puede abir el archivo
    imagen.fallo = true;
    return imagen;
  }
  std::string tipo;
  archivo >> tipo;
  if (tipo != "P6") {
    std::cerr << "Formato no soportado. Se requiere P6." << '\n'; //Error en el formato
    imagen.fallo = true;
    return imagen;
  }
  archivo >> imagen.ancho >> imagen.alto >> imagen.max_color; //Obtenemos datos
  archivo.ignore(salto_comentarios, '\n');
  if (imagen.max_color>intensidad255){
    imagen.pixels.resize(imagen.ancho * imagen.alto);
  }
  else{
    imagen.pixels8.resize(imagen.ancho * imagen.alto);
  }

  return imagen;
}

//FUNCIÓN PARA LEER LOS PIXELES Y CONTAR SU FRECUENCIA (MAXINTENSIDAD>255)
Imagen_mapa lectura_frecuencias16(const std::string& nombreArchivo,ImagenAOS imagen) {
  std::ifstream archivo(nombreArchivo, std::ios::binary);
  std::unordered_map<Pixel, int> frecuencia_pixeles; //Mapa donde estarán los pixeles con su freq
  if (!archivo.is_open()) {
    std::cerr << "Error al abrir el archivo." << '\n';
    imagen.fallo = true;
    return Imagen_mapa{.imagen = imagen, .frecuencia_pixeles = frecuencia_pixeles};
    // Devuelve imagen fallida
  }
  std::string tipo;
  archivo >> tipo;
  if (tipo != "P6") {
    std::cerr << "Formato no soportado. Se requiere P6." << '\n';
    imagen.fallo = true;
    return Imagen_mapa{.imagen = imagen, .frecuencia_pixeles = frecuencia_pixeles};
  }
  archivo >> imagen.ancho >> imagen.alto >> imagen.max_color;
  archivo.ignore(salto_comentarios, '\n');

  //Obtenemos los datos y aumentamos freq
  for (size_t i = 0; i < imagen.ancho * imagen.alto; ++i) {
    imagen.pixels[i].r = read_binary16(archivo);
    imagen.pixels[i].g = read_binary16(archivo);
    imagen.pixels[i].b = read_binary16(archivo);
    ++frecuencia_pixeles[imagen.pixels[i]];
  }
  archivo.close();
  return Imagen_mapa{.imagen = imagen, .frecuencia_pixeles = frecuencia_pixeles};
}

//FUNCIÓN PARA LEER LOS DATOS Y OBTENER FRECUENCIAS (MAXINTENSIDAD=255)
Imagen_mapa8 lectura_frecuencias8(const std::string& nombreArchivo,ImagenAOS imagen) {
  std::ifstream archivo(nombreArchivo, std::ios::binary);
  std::unordered_map<Pixel8, int> frecuencia_pixeles; //Mapa donde estarán los pixeles con su freq

  if (!archivo.is_open()) {
    std::cerr << "Error al abrir el archivo." << '\n';
    imagen.fallo = true;
    return Imagen_mapa8{.imagen = imagen, .frecuencia_pixeles8 = frecuencia_pixeles};
  }

  std::string tipo;
  archivo >> tipo;
  if (tipo != "P6") {
    std::cerr << "Formato no soportado. Se requiere P6." << '\n';
    imagen.fallo = true;
    return Imagen_mapa8{.imagen = imagen, .frecuencia_pixeles8 = frecuencia_pixeles};
  }

  archivo >> imagen.ancho >> imagen.alto >> imagen.max_color;
  archivo.ignore(salto_comentarios, '\n');

  //Obtenemos datos y aumentamos freq
  for (size_t i = 0; i < imagen.ancho * imagen.alto; ++i) {
    const auto red = read_binary8(archivo);
    const auto green = read_binary8(archivo);
    const auto blue = read_binary8(archivo);
    const Pixel8 pixel8(red,green,blue);
    imagen.pixels8[i]=pixel8;
    frecuencia_pixeles[pixel8]++;
  }

  archivo.close();
  return Imagen_mapa8{.imagen = imagen, .frecuencia_pixeles8 = frecuencia_pixeles};
}


// FUNCIÓN QUE ORDENA LOS PIXELES POR FRECUENCIA Y RGB (MAXINTENSIDAD>255)
std::vector<PixelFreq> least_frequent(std::unordered_map<Pixel, int>& frecuencia_pixeles) {
  // Crear un vector para almacenar todos los píxeles junto con su frecuencia
  std::vector<PixelFreq> pixel_frequencies;
  pixel_frequencies.reserve(frecuencia_pixeles.size());

  // Rellenar el vector con los píxeles y sus frecuencias
  for (const auto& [pixel, freq] : frecuencia_pixeles) {
    pixel_frequencies.push_back(PixelFreq{.pixel=pixel, .frecuencia=freq});
  }

  // Ordenar el vector usando el comparador
  std::ranges::sort(pixel_frequencies.begin(), pixel_frequencies.end(), pixelFreqComparator);

  return pixel_frequencies;
}

// FUNCIÓN QUE ORDENA LOS PIXELES POR FRECUENCIA Y RGB (MAXINTENSIDAD=255)
std::vector<PixelFreq> least_frequent8(std::unordered_map<Pixel8, int>& frecuencia_pixeles) {
  // Crear un vector para almacenar todos los píxeles junto con su frecuencia
  std::vector<PixelFreq> pixel_frequencies;
  pixel_frequencies.reserve(frecuencia_pixeles.size());

  // Rellenar el vector con los píxeles y sus frecuencias
  for (const auto& [pixel, freq] : frecuencia_pixeles) {
    pixel_frequencies.push_back(PixelFreq{.pixel8=pixel, .frecuencia=freq});
  }

  // Ordenar el vector usando el comparador
  std::ranges::sort(pixel_frequencies.begin(), pixel_frequencies.end(), pixelFreqComparator8);

  return pixel_frequencies;
}

//FUNCIÓN QUE OBTIENE LOS PIXELES MÁS CERCANOS DE LOS PIXELES MENOS FRECUENTES (INTENS>255)
std::vector<Pixel> find_closest_pixels(const std::vector<PixelFreq>& pixel_frequencies, std::size_t n) {
  std::vector<Pixel> closest_pixels;
  closest_pixels.reserve(n);

  //Bucle que recorre todos los pixeles menos frecuentes
  for (std::size_t i = 0; i < n; ++i) {
    const Pixel& target_pixel = pixel_frequencies[i].pixel;
    Pixel closest_pixel;
    double min_distance = std::numeric_limits<double>::max();


    // Calcular la distancia entre el píxel actual y cada uno desde el índice n hasta el final
    //Así nos aseguramos de que no se comparan con los menos frecuentes
    for (std::size_t j = n; j < pixel_frequencies.size(); ++j) {
      const Pixel& candidate_pixel = pixel_frequencies[j].pixel;
      //Calculo de la distancia euclidea
      const int diff_r = target_pixel.r - candidate_pixel.r;
      const int diff_g = target_pixel.g - candidate_pixel.g;
      const int diff_b = target_pixel.b - candidate_pixel.b;
      const double distance = (diff_r * diff_r) + (diff_g * diff_g) + (diff_b * diff_b);

      //Escogemos ese pixel si su distancia es menor
      if (distance < min_distance) {
        min_distance = distance;
        closest_pixel = candidate_pixel;
      }
    }
    //Añadimos el pixel al vector
    closest_pixels.push_back(closest_pixel);
  }

  return closest_pixels;
}

//FUNCIÓN QUE OBTIENE LOS PIXELES MÁS CERCANOS DE LOS PIXELES MENOS FRECUENTES (INTENS=255)
std::vector<Pixel8> find_closest_pixels8(const std::vector<PixelFreq>& pixel_frequencies, std::size_t n) {
  std::vector<Pixel8> closest_pixels;
  closest_pixels.reserve(n);

  //Bucle que recorre todos los pixeles menos frecuentes
  for (std::size_t i = 0; i < n; ++i) {
    const Pixel8& target_pixel = pixel_frequencies[i].pixel8;
    Pixel8 closest_pixel;
    double min_distance = std::numeric_limits<double>::max();

    // Calcular la distancia entre el píxel actual y cada uno desde el índice n hasta el final
    //Así nos aseguramos de que no se comparan con los menos frecuentes
    for (std::size_t j = n; j < pixel_frequencies.size(); ++j) {
      const Pixel8& candidate_pixel = pixel_frequencies[j].pixel8;
      //Calculo de la distancia euclidea
      const int diff_r = target_pixel.r - candidate_pixel.r;
      const int diff_g = target_pixel.g - candidate_pixel.g;
      const int diff_b = target_pixel.b - candidate_pixel.b;
      const double distance = (diff_r * diff_r) + (diff_g * diff_g) + (diff_b * diff_b);

      //Escogemos ese pixel si su distancia es menor
      if (distance < min_distance) {
        min_distance = distance;
        closest_pixel = candidate_pixel;
      }
    }
    //Añadimos el pixel al vector
    closest_pixels.push_back(closest_pixel);
  }

  return closest_pixels;
}


// FUNCIÓN PARA REMPLAZAR LOS PIX MENOS FREQ POR LOS CERCANOS Y ESCRIBIR EL ARCHIVO (INT>255)
void replace_pixels_write_AOS(ImagenAOS& imagen,
                              const std::vector<PixelFreq>& less_frequent_pixels,
                              const std::vector<Pixel>& closest_pixels,const std::string& nombreArchivo) {

  if (imagen.ancho <= 0 || imagen.alto <= 0 || imagen.max_color <= 0) {
    std::cerr << "Dimensiones o valor de color no válidos."<< '\n';
  }

  std::ofstream archivo(nombreArchivo, std::ios::binary);
  if (!archivo) {
    std::cerr << "Error al abrir el archivo para escritura." << '\n';
    return;
  }

  archivo << "P6\n" << imagen.ancho << " " << imagen.alto << "\n"
          << imagen.max_color << "\n";

  //Mapa de remplazo con los pixeles menos freq y sus respectivos colores cercanos
  std::unordered_map<Pixel, Pixel> replacement_map;
  replacement_map.reserve(closest_pixels.size());
  for (std::size_t i = 0; i < closest_pixels.size(); ++i) {
    replacement_map[less_frequent_pixels[i].pixel] = closest_pixels[i];}

  //Remplazo y escritura de los pixeles
  for (size_t i = 0; i < imagen.ancho * imagen.alto; ++i) {
    auto repl = replacement_map.find(imagen.pixels[i]);
    if (repl != replacement_map.end()) {
      // Si el píxel está en el mapa de reemplazo, hacer la sustitución
      imagen.pixels[i] = repl->second;}

    write_binary16(archivo, imagen.pixels[i].r);
    write_binary16(archivo, imagen.pixels[i].g);
    write_binary16(archivo, imagen.pixels[i].b);
  }
  archivo.close();
}

// FUNCIÓN PARA REMPLAZAR LOS PIX MENOS FREQ POR LOS CERCANOS Y ESCRIBIR EL ARCHIVO (INT=255)
void replace_pixels_write_AOS8(ImagenAOS& imagen,
                              const std::vector<PixelFreq>& less_frequent_pixels,
                              const std::vector<Pixel8>& closest_pixels,const std::string& nombreArchivo) {

  if (imagen.ancho <= 0 || imagen.alto <= 0 || imagen.max_color <= 0) {
    std::cerr << "Dimensiones o valor de color no válidos."<< '\n';
  }

  std::ofstream archivo(nombreArchivo, std::ios::binary);
  if (!archivo) {
    std::cerr << "Error al abrir el archivo para escritura." << '\n';
    return;
  }

  archivo << "P6\n" << imagen.ancho << " " << imagen.alto << "\n"
          << imagen.max_color << "\n";

  //Mapa de remplazo con los pixeles menos freq y sus respectivos colores cercanos
  std::unordered_map<Pixel8, Pixel8> replacement_map;
  replacement_map.reserve(closest_pixels.size());
  for (std::size_t i = 0; i < closest_pixels.size(); ++i) {
    replacement_map[less_frequent_pixels[i].pixel8] = closest_pixels[i];}
  //Remplazo y escritura de los pixeles
  for (size_t i = 0; i < imagen.ancho * imagen.alto; ++i) {
    auto repl = replacement_map.find(imagen.pixels8[i]);
    if (repl != replacement_map.end()) {
      // Si el píxel está en el mapa de reemplazo, hacer la sustitución
      imagen.pixels8[i] = repl->second;}

    write_binary8(archivo, imagen.pixels8[i].r);
    write_binary8(archivo, imagen.pixels8[i].g);
    write_binary8(archivo, imagen.pixels8[i].b);
  }
  archivo.close();
}

//FUNCIONES CUTFREQ SOA

//FUNCIÓN PARA CONOCER LA MAX INTENSIDAD
ImagenSOA leerPPM_cfSOA(const std::string& nombreArchivo) {
  std::ifstream archivo(nombreArchivo, std::ios::binary);
  Dimensions const dim;
  ImagenSOA imagen(dim, 0);

  if (!archivo.is_open()) {
    std::cerr << "Error al abrir el archivo." << '\n';//Si no se puede abrir el archivo
    imagen.fallo = true;
    return imagen;
  }
  std::string tipo;
  archivo >> tipo;
  if (tipo != "P6") {
    std::cerr << "Formato no soportado. Se requiere P6." << '\n';//Error en el formato
    imagen.fallo = true;
    return imagen;
  }
  archivo >> imagen.ancho >> imagen.alto >> imagen.max_color;//Obtenemos datos
  archivo.ignore(salto_comentarios, '\n');
  if (imagen.max_color>intensidad255){
    imagen.r.resize(imagen.ancho * imagen.alto);
    imagen.g.resize(imagen.ancho * imagen.alto);
    imagen.b.resize(imagen.ancho * imagen.alto);
  }
  else{
    imagen.r8.resize(imagen.ancho * imagen.alto);
    imagen.g8.resize(imagen.ancho * imagen.alto);
    imagen.b8.resize(imagen.ancho * imagen.alto);
  }

  return imagen;
}

//FUNCIÓN PARA LEER LOS DATOS Y OBTENER FRECUENCIAS (MAXINTENSIDAD=255)
Imagen_mapaSOA lectura_frecuencias_SOA(const std::string& nombreArchivo,ImagenSOA imagen) {
  std::ifstream archivo(nombreArchivo, std::ios::binary);
  std::unordered_map<Pixel8, int> frecuencia_pixeles;//Mapa de freq

  if (!archivo.is_open()) {
    std::cerr << "Error al abrir el archivo." << '\n';
    imagen.fallo = true;
    return Imagen_mapaSOA{.imagen = imagen, .frecuencia_pixeles = frecuencia_pixeles};}

  std::string tipo;
  archivo >> tipo;
  if (tipo != "P6") {
    std::cerr << "Formato no soportado. Se requiere P6." << '\n';
    imagen.fallo = true;
    return Imagen_mapaSOA{.imagen = imagen, .frecuencia_pixeles = frecuencia_pixeles};
  }

  archivo >> imagen.ancho >> imagen.alto >> imagen.max_color;
  archivo.ignore(salto_comentarios, '\n');
  // Leer y almacenar cada componente por separado en los vectores r, g y b
  for (size_t i = 0; i < imagen.ancho * imagen.alto; ++i) {
    const uint8_t red = read_binary8(archivo);
    const uint8_t green = read_binary8(archivo);
    const uint8_t blue = read_binary8(archivo);
    imagen.r8[i] = red;
    imagen.g8[i] = green;
    imagen.b8[i] = blue;

    const Pixel8 pixel(red,green,blue);
    //Aumentamos freq
    ++frecuencia_pixeles[pixel];}
  archivo.close();
  return Imagen_mapaSOA{.imagen = imagen, .frecuencia_pixeles = frecuencia_pixeles};
}

//FUNCIÓN PARA LEER LOS DATOS Y OBTENER FRECUENCIAS (MAXINTENSIDAD>255)
Imagen_mapaSOA16 lectura_frecuencias_SOA16(const std::string& nombreArchivo,ImagenSOA imagen) {
  std::ifstream archivo(nombreArchivo, std::ios::binary);
  std::unordered_map<Pixel, int> frecuencia_pixeles;//Mapa de freq

  if (!archivo.is_open()) {
    std::cerr << "Error al abrir el archivo." << '\n';
    imagen.fallo = true;
    return Imagen_mapaSOA16{.imagen = imagen, .frecuencia_pixeles = frecuencia_pixeles};}

  std::string tipo;
  archivo >> tipo;
  if (tipo != "P6") {
    std::cerr << "Formato no soportado. Se requiere P6." << '\n';
    imagen.fallo = true;
    return Imagen_mapaSOA16{.imagen = imagen, .frecuencia_pixeles = frecuencia_pixeles};
  }

  archivo >> imagen.ancho >> imagen.alto >> imagen.max_color;
  archivo.ignore(salto_comentarios, '\n');

  // Leer y almacenar cada componente por separado en los vectores r, g y b
  for (size_t i = 0; i < imagen.ancho * imagen.alto; ++i) {
    const uint16_t red = read_binary8(archivo);
    const uint16_t green = read_binary8(archivo);
    const uint16_t blue = read_binary8(archivo);
    imagen.r[i] = red;
    imagen.g[i] = green;
    imagen.b[i] = blue;

    const Pixel pixel(red,green,blue);
    //Aumentamos freq
    ++frecuencia_pixeles[pixel];}
  archivo.close();
  return Imagen_mapaSOA16{.imagen = imagen, .frecuencia_pixeles = frecuencia_pixeles};
}

// FUNCIÓN PARA REMPLAZAR LOS PIX MENOS FREQ POR LOS CERCANOS Y ESCRIBIR EL ARCHIVO (INT=255)
void replace_pixels_write_SOA(ImagenSOA& imagen,
                              const std::vector<PixelFreq>& less_frequent_pixels,
                              const std::vector<Pixel8>& closest_pixels,
                              const std::string& nombreArchivo) {
  if (imagen.ancho <= 0 || imagen.alto <= 0 || imagen.max_color <= 0) {
    std::cerr << "Dimensiones o valor de color no válidos." << '\n';}

  std::ofstream archivo(nombreArchivo, std::ios::binary);
  if (!archivo) {
    std::cerr << "Error al abrir el archivo para escritura." << '\n';
    return;}
  archivo << "P6\n" << imagen.ancho << " " << imagen.alto << "\n"
          << imagen.max_color << "\n";

  // Crear el mapa de reemplazo con los píxeles menos frecuentes y sus correspondientes píxeles más cercanos
  std::unordered_map<Pixel8, Pixel8> replacement_map;
  replacement_map.reserve(closest_pixels.size());
  for (std::size_t i = 0; i < closest_pixels.size(); ++i) {
    replacement_map[less_frequent_pixels[i].pixel8] = closest_pixels[i];}

  // Reemplazar los píxeles en los vectores SOA y escribir el archivo
  for (size_t i = 0; i < imagen.ancho * imagen.alto; ++i) {
    const Pixel8 current_pixel = Pixel8{.r=imagen.r8[i], .g=imagen.g8[i], .b=imagen.b8[i]}; // Crear el píxel actual

    auto repl = replacement_map.find(current_pixel);
    if (repl != replacement_map.end()) {
      // Si el píxel está en el mapa de reemplazo, hacer la sustitución
      imagen.r8[i] = repl->second.r;
      imagen.g8[i] = repl->second.g;
      imagen.b8[i] = repl->second.b;}
    write_binary8(archivo, imagen.r8[i]);
    write_binary8(archivo, imagen.g8[i]);
    write_binary8(archivo, imagen.b8[i]);
  }
  archivo.close();
}

// FUNCIÓN PARA REMPLAZAR LOS PIX MENOS FREQ POR LOS CERCANOS Y ESCRIBIR EL ARCHIVO (INT>255)
void replace_pixels_write_SOA16(ImagenSOA& imagen,
                              const std::vector<PixelFreq>& less_frequent_pixels,
                              const std::vector<Pixel>& closest_pixels,
                              const std::string& nombreArchivo) {
  if (imagen.ancho <= 0 || imagen.alto <= 0 || imagen.max_color <= 0) {
    std::cerr << "Dimensiones o valor de color no válidos." << '\n';}

  std::ofstream archivo(nombreArchivo, std::ios::binary);
  if (!archivo) {
    std::cerr << "Error al abrir el archivo para escritura." << '\n';
    return;}
  archivo << "P6\n" << imagen.ancho << " " << imagen.alto << "\n"
          << imagen.max_color << "\n";

  // Crear el mapa de reemplazo con los píxeles menos frecuentes y sus correspondientes píxeles más cercanos
  std::unordered_map<Pixel, Pixel> replacement_map;
  replacement_map.reserve(closest_pixels.size());
  for (std::size_t i = 0; i < closest_pixels.size(); ++i) {
    replacement_map[less_frequent_pixels[i].pixel] = closest_pixels[i];}

  // Reemplazar los píxeles en los vectores SOA y escribir el archivo
  for (size_t i = 0; i < imagen.ancho * imagen.alto; ++i) {
    const Pixel current_pixel = Pixel{.r=imagen.r[i], .g=imagen.g[i], .b=imagen.b[i]}; // Crear el píxel actual

    auto repl = replacement_map.find(current_pixel);
    if (repl != replacement_map.end()) {
      // Si el píxel está en el mapa de reemplazo, hacer la sustitución
      imagen.r[i] = repl->second.r;
      imagen.g[i] = repl->second.g;
      imagen.b[i] = repl->second.b;}
    write_binary16(archivo, imagen.r[i]);
    write_binary16(archivo, imagen.g[i]);
    write_binary16(archivo, imagen.b[i]);
  }
  archivo.close();
}
