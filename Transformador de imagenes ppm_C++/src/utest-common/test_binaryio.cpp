#include "../common/binaryio.hpp"
#include "../common/cutfreq.hpp"

#include <fstream>
#include <gtest/gtest.h>
#include <random>
#include <unordered_map>


static constexpr uint16_t intensidad65535 = 65535;


TEST(PPMTest, EscribirYLeerPPM_AOS) {
  std::random_device ramdom;
  std::mt19937 gen(ramdom());
  std::uniform_int_distribution<> distrib(0, intensidad65535);
  Dimensions const dim(50, 25);
  ImagenAOS datos(dim, intensidad65535);

  std::string const nombreArchivo = "test_escrituraAOS.ppm";

  datos.pixels.resize(datos.ancho * datos.alto);
  for (size_t i = 0; i < datos.ancho * datos.alto; ++i) {
    datos.pixels[i].r = static_cast<std::uint16_t>(distrib(gen));
    datos.pixels[i].g = static_cast<std::uint16_t>(distrib(gen));
    datos.pixels[i].b = static_cast<std::uint16_t>(distrib(gen));
  }
  // Escribir la imagen en formato AOS
  escribirPPM_AOS(datos, nombreArchivo);

  // Leer la imagen del archivo
  ImagenAOS imagenLeida = leerPPM_AOS(nombreArchivo);

  // Verificar dimensiones y max color
  EXPECT_EQ(datos.ancho, imagenLeida.ancho);
  EXPECT_EQ(datos.alto, imagenLeida.alto);
  EXPECT_EQ(datos.max_color, imagenLeida.max_color);

  // Verificar píxeles
  for (size_t i = 0; i < datos.pixels.size(); ++i) {
    EXPECT_EQ(datos.pixels[i].r, imagenLeida.pixels[i].r);
    EXPECT_EQ(datos.pixels[i].g, imagenLeida.pixels[i].g);
    EXPECT_EQ(datos.pixels[i].b, imagenLeida.pixels[i].b);
  }
}

TEST(PPMTest, EscribirYLeerPPM_SOA) {
  std::random_device ramdom;
  std::mt19937 gen(ramdom());
  std::uniform_int_distribution<> distrib(0, intensidad65535);
  Dimensions const dim(50, 25);
  ImagenSOA datos(dim, intensidad65535);

  std::string const nombreArchivo = "test_escrituraAOS.ppm";

  datos.r.resize(datos.ancho * datos.alto);
  datos.g.resize(datos.ancho * datos.alto);
  datos.b.resize(datos.ancho * datos.alto);

  // Crear píxeles de prueba
  for (size_t i = 0; i < datos.ancho * datos.alto; ++i) {
    datos.r[i] = static_cast<std::uint16_t>(distrib(gen));
    datos.g[i] = static_cast<std::uint16_t>(distrib(gen));
    datos.b[i] = static_cast<std::uint16_t>(distrib(gen));
  }
  // Escribir la imagen en formato SOA
  escribirPPM_SOA(datos, nombreArchivo);

  // Leer la imagen del archivo
  ImagenSOA imagenLeida = leerPPM_SOA(nombreArchivo);

  // Verificar dimensiones y max color
  EXPECT_EQ(datos.ancho, imagenLeida.ancho);
  EXPECT_EQ(datos.alto, imagenLeida.alto);
  EXPECT_EQ(datos.max_color, imagenLeida.max_color);

  // Verificar píxeles
  for (size_t i = 0; i < datos.r.size(); ++i) {
    EXPECT_EQ(datos.r[i], imagenLeida.r[i]);
    EXPECT_EQ(datos.g[i], imagenLeida.g[i]);
    EXPECT_EQ(datos.b[i], imagenLeida.b[i]);
  }
}



TEST(lecturaPPM_y_TablaRGB_AOS, caso_archivo_no_abierto) {
  std::ostringstream const captura_error;
  std::streambuf* const buffer_cerr_anterior = std::cerr.rdbuf(captura_error.rdbuf());

  Imagen_TablaRGB_AOS const datos = leer_PPM_y_tablaRGB_AOS("");

  EXPECT_EQ(captura_error.str(), "Error al abrir el archivo.\n");

  std::cerr.rdbuf(buffer_cerr_anterior);
}

TEST(lecturaPPM_y_TablaRGB_AOS, caso_archivo_no_ppm) {
  std::ostringstream const captura_error;
  std::streambuf* const buffer_cerr_anterior = std::cerr.rdbuf(captura_error.rdbuf());

  Imagen_TablaRGB_AOS const datos = leer_PPM_y_tablaRGB_AOS("../../in/output-esperado/compress/deer-small.cppm");

  EXPECT_EQ(captura_error.str(), "Formato no soportado. Se requiere P6.\n");

  std::cerr.rdbuf(buffer_cerr_anterior);
}

TEST(compresionCPPM_AOS, caso_archivo_atributos_no_validos) {
  std::ostringstream const captura_error;
  std::streambuf* const buffer_cerr_anterior = std::cerr.rdbuf(captura_error.rdbuf());

  Dimensions const dim;
  Imagen_TablaRGB_AOS const datos = Imagen_TablaRGB_AOS(dim, 0);
  std::string const archivo_salida = "../../in/mis_out/salida.ppm";

  comprimirPPM_AOS(datos, archivo_salida);

  EXPECT_EQ(captura_error.str(), "Dimensiones o valor de color no válidos.\n");

  std::cerr.rdbuf(buffer_cerr_anterior);
}

TEST(compresionCPPM_AOS, caso_archivo_escritura_no_abierto) {
  std::ostringstream const captura_error;
  std::streambuf* const buffer_cerr_anterior = std::cerr.rdbuf(captura_error.rdbuf());

  Dimensions const dim(50, 50);
  std::uint16_t const max_col = 50;
  Imagen_TablaRGB_AOS const datos = Imagen_TablaRGB_AOS(dim, max_col);

  comprimirPPM_AOS(datos, "");

  EXPECT_EQ(captura_error.str(), "Error al abrir el archivo para escritura.\n");

  std::cerr.rdbuf(buffer_cerr_anterior);
}

TEST(lecturaPPM_y_TablaRGB_SOA, caso_archivo_no_abierto) {
  std::ostringstream const captura_error;
  std::streambuf* const buffer_cerr_anterior = std::cerr.rdbuf(captura_error.rdbuf());

  Imagen_TablaRGB_SOA const datos = leerPPM_y_tablaRGB_SOA("");

  EXPECT_EQ(captura_error.str(), "Error al abrir el archivo.\n");

  std::cerr.rdbuf(buffer_cerr_anterior);
}

TEST(lecturaPPM_y_TablaRGB_SOA, caso_archivo_no_ppm) {
  std::ostringstream const captura_error;
  std::streambuf* const buffer_cerr_anterior = std::cerr.rdbuf(captura_error.rdbuf());

  Imagen_TablaRGB_SOA const datos = leerPPM_y_tablaRGB_SOA("../../in/output-esperado/compress/deer-small.cppm");

  EXPECT_EQ(captura_error.str(), "Formato no soportado. Se requiere P6.\n");

  std::cerr.rdbuf(buffer_cerr_anterior);
}

TEST(compresionCPPM_SOA, caso_archivo_atributos_no_validos) {
  std::ostringstream const captura_error;
  std::streambuf* const buffer_cerr_anterior = std::cerr.rdbuf(captura_error.rdbuf());

  Dimensions const dim;
  Imagen_TablaRGB_SOA datos = Imagen_TablaRGB_SOA(dim, 0);
  std::string const archivo_salida = "../../in/mis_out/salida.ppm";

  comprimirPPM_SOA(datos, archivo_salida);

  EXPECT_EQ(captura_error.str(), "Dimensiones o valor de color no válidos.\n");

  std::cerr.rdbuf(buffer_cerr_anterior);
}

TEST(compresionCPPM_SOA, caso_archivo_escritura_no_abierto) {
  std::ostringstream const captura_error;
  std::streambuf* const buffer_cerr_anterior = std::cerr.rdbuf(captura_error.rdbuf());

  Dimensions const dim(50, 50);
  std::uint16_t const max_col = 50;
  Imagen_TablaRGB_SOA datos = Imagen_TablaRGB_SOA(dim, max_col);

  comprimirPPM_SOA(datos, "");

  EXPECT_EQ(captura_error.str(), "Error al abrir el archivo para escritura.\n");

  std::cerr.rdbuf(buffer_cerr_anterior);
}
TEST(least_frequent,caso_correcto){
  const int numero=128;
  std::unordered_map<Pixel8,int>mapa;
  std::vector<PixelFreq> salida_esperada = {
    {.pixel=Pixel{}, .pixel8=Pixel8{.r=0, .g=0, .b=numero}, .frecuencia=1},
    {.pixel=Pixel{}, .pixel8=Pixel8{.r=numero, .g=numero, .b=0}, .frecuencia=1},
    {.pixel=Pixel{}, .pixel8=Pixel8{.r=0, .g=numero, .b=0}, .frecuencia=3},
    {.pixel=Pixel{}, .pixel8=Pixel8{.r=numero, .g=0, .b=0}, .frecuencia=3}
  };
  const Pixel8 pixel1={.r=0,.g=0,.b=numero};
  const Pixel8 pixel2={.r=numero,.g=numero,.b=0};
  mapa[pixel1]++;
  mapa[pixel2]++;
  const Pixel8 pixel3={.r=0,.g=numero,.b=0};
  const Pixel8 pixel4={.r=numero,.g=0,.b=0};
  for (int i=0;i<3;i++){
    mapa[pixel3]++;
    mapa[pixel4]++;
  }
  std::vector<PixelFreq>salida_real= least_frequent8(mapa);
  for (size_t i=0; i<4; i++){
    EXPECT_EQ(salida_real[i].pixel8,salida_esperada[i].pixel8);
  }
}
TEST(find_closest,caso_correcto){
  const int numero=128;
  const int numero2=100;
  const std::vector<PixelFreq> entrada = {
    {.pixel=Pixel{}, .pixel8=Pixel8{.r=0, .g=0, .b=numero}, .frecuencia=1},
    {.pixel=Pixel{}, .pixel8=Pixel8{.r=numero, .g=0, .b=0}, .frecuencia=1},
    {.pixel=Pixel{}, .pixel8=Pixel8{.r=0, .g=numero2, .b=numero}, .frecuencia=3},
    {.pixel=Pixel{}, .pixel8=Pixel8{.r=numero, .g=numero2, .b=0}, .frecuencia=3}
  };
  std::vector<Pixel8>closest;
  const Pixel8 pixel1={.r=0,.g=numero2,.b=numero};
  const Pixel8 pixel2={.r=numero,.g=numero2,.b=0};
  closest.push_back(pixel1);
  closest.push_back(pixel2);
  const std::vector<Pixel8> salidad_real= find_closest_pixels8(entrada,2);
  EXPECT_EQ(closest,salidad_real);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}