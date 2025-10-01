#include "../imgaos/imageaos.hpp"

#include <fstream>
#include <gtest/gtest.h>

constexpr uint16_t intensidad100 = 100;
constexpr uint16_t intensidad1000 = 1000;
constexpr uint16_t intensidad65535 = 65535;
constexpr size_t tamaño100 = 100;
constexpr size_t tamaño1000 = 1000;
constexpr size_t tamaño8000 = 8000;


TEST(infoAOS, archivo_personalizado) {

  Dimensions const dim(3, 2);
  ImagenAOS datos(dim, intensidad65535);

  std::string const nombreArchivo = "test_infoAOS.ppm";

  datos.pixels.resize(datos.ancho * datos.alto);
  for (size_t i = 0; i < datos.ancho * datos.alto; ++i) {
    datos.pixels[i].r = static_cast<std::uint16_t>(i);
    datos.pixels[i].g = static_cast<std::uint16_t>(i+1);
    datos.pixels[i].b = static_cast<std::uint16_t>(i+2);
  }
  // Escribir la imagen en formato AOS
  escribirPPM_AOS(datos, nombreArchivo);

  std::ostringstream const salida_info;
  std::streambuf* const buffer_cout_anterior = std::cout.rdbuf(salida_info.rdbuf());

  info_AOS("test_infoAOS.ppm");

  EXPECT_EQ(salida_info.str(),"Dimensiones: 3x2\nMax Color: 65535\n"
                              "(0, 1, 2)\n(1, 2, 3)\n(2, 3, 4)\n"
                              "(3, 4, 5)\n(4, 5, 6)\n(5, 6, 7)\n");

  std::cout.rdbuf(buffer_cout_anterior);
}



TEST(maxlevelAOS, deer_small100) {
  std::string const archivo_entrada = "../../in/entrada/deer-small.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/maxlevel/deer-small-100.ppm";
  std::string const archivo_salida = "../../in/mis_out/salida.ppm";

  maxlevel_AOS(archivo_entrada, intensidad100, archivo_salida);

  GTEST_ASSERT_TRUE(compararImagenes_AOS(archivo_salida, archivo_esperado));
}

TEST(maxlevelAOS, deer_small1000) {
  std::string const archivo_entrada = "../../in/entrada/deer-small.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/maxlevel/deer-small-1000.ppm";
  std::string const archivo_salida = "../../in/mis_out/salida.ppm";

  maxlevel_AOS(archivo_entrada, intensidad1000, archivo_salida);

  GTEST_ASSERT_TRUE(compararImagenes_AOS(archivo_salida, archivo_esperado));
}

TEST(maxlevelAOS, deer_small65535) {
  std::string const archivo_entrada = "../../in/entrada/deer-small.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/maxlevel/deer-small-65535.ppm";
  std::string const archivo_salida = "../../in/mis_out/salida.ppm";

  maxlevel_AOS(archivo_entrada, intensidad65535, archivo_salida);

  GTEST_ASSERT_TRUE(compararImagenes_AOS(archivo_salida, archivo_esperado));
}

TEST(compressAOS, deer_small) {
  std::string const archivo_entrada = "../../in/entrada/deer-small.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/compress/deer-small.cppm";
  std::string const archivo_comprimido = "../../in/mis_out/salida.ppm";
  Ruta_Archivo archivo;
  archivo.entrada = archivo_entrada;
  archivo.salida = archivo_comprimido;

  compress_AOS(archivo);

  std::vector<char> const contenido_salida = leer_archivo_binario(archivo_comprimido);
  std::vector<char> const contenido_esperado = leer_archivo_binario(archivo_esperado);

  EXPECT_EQ(contenido_salida, contenido_esperado);
}

TEST(compressAOS, lake_small) {
  std::string const archivo_entrada = "../../in/entrada/lake-small.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/compress/lake-small.cppm";
  std::string const archivo_comprimido = "../../in/mis_out/salida.ppm";
  Ruta_Archivo archivo;
  archivo.entrada = archivo_entrada;
  archivo.salida = archivo_comprimido;

  compress_AOS(archivo);

  std::vector<char> const contenido_salida = leer_archivo_binario(archivo_comprimido);
  std::vector<char> const contenido_esperado = leer_archivo_binario(archivo_esperado);

  EXPECT_EQ(contenido_salida, contenido_esperado);
}


TEST(escaladaAOS, deersmall100) {
  std::string const archivo_esperado = "../../in/output-esperado/resize/deer-small-100.ppm";

  Entrada_Resize in_resize;
  in_resize.entrada = "../../in/entrada/deer-small.ppm";
  in_resize.salida = "../../in/mis_out/imagen_escaladaAOS1.ppm";
  in_resize.ancho = tamaño100;
  in_resize.alto = tamaño100;


  escalada_AOS(in_resize);

  GTEST_ASSERT_TRUE(compararImagenes_AOS(in_resize.salida, archivo_esperado));

}

TEST(escaladaAOS, deersmall1000) {
  std::string const archivo_esperado = "../../in/output-esperado/resize/deer-small-1000.ppm";

  Entrada_Resize in_resize;
  in_resize.entrada = "../../in/entrada/deer-small.ppm";
  in_resize.salida = "../../in/mis_out/imagen_escaladaAOS2.ppm";
  in_resize.ancho = tamaño1000;
  in_resize.alto = tamaño1000;

  escalada_AOS(in_resize);

  GTEST_ASSERT_TRUE(compararImagenes_AOS(in_resize.salida, archivo_esperado));

}

TEST(escaladaAOS, deerlarge100) {
  std::string const archivo_esperado = "../../in/output-esperado/resize/deer-large-100.ppm";

  Entrada_Resize in_resize;
  in_resize.entrada = "../../in/entrada/deer-large.ppm";
  in_resize.salida = "../../in/mis_out/imagen_escaladaAOS3.ppm";
  in_resize.ancho = tamaño100;
  in_resize.alto = tamaño100;

  escalada_AOS(in_resize);

  GTEST_ASSERT_TRUE(compararImagenes_AOS(in_resize.salida, archivo_esperado));

}

TEST(escaladaAOS, deerlarge1000) {
  std::string const archivo_esperado = "../../in/output-esperado/resize/deer-large-1000.ppm";

  Entrada_Resize in_resize;
  in_resize.entrada = "../../in/entrada/deer-large.ppm";
  in_resize.salida = "../../in/mis_out/imagen_escaladaAOS4.ppm";
  in_resize.ancho = tamaño1000;
  in_resize.alto = tamaño1000;

  escalada_AOS(in_resize);

  GTEST_ASSERT_TRUE(compararImagenes_AOS(in_resize.salida, archivo_esperado));
}

TEST(escaladaAOS, lakelarge8000) {

  Entrada_Resize in_resize;
  in_resize.entrada = "../../in/entrada/lake-large.ppm";
  in_resize.salida = "../../in/mis_out/imagen_escaladaAOS5.ppm";
  in_resize.ancho = tamaño8000;
  in_resize.alto = tamaño8000;

  escalada_AOS(in_resize);

}

TEST(cutfreq_AOS,lakelarge100K){
  const int numero=100000;
  std::string const archivo_entrada = "../../in/entrada/lake-large.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/cutfreq/lake-large-100K.ppm";
  std::string const archivo_salida = "../../in/mis_out/lake-large-cutfreq-100K-aos.ppm";

  cutfreq_AOS(archivo_entrada,numero,archivo_salida);

  GTEST_ASSERT_TRUE(compararImagenes_AOS(archivo_salida, archivo_esperado));
}

TEST(cutfreq_AOS,lakelarge162K){
  const int numero=162000;
  std::string const archivo_entrada = "../../in/entrada/lake-large.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/cutfreq/lake-large-162K.ppm";
  std::string const archivo_salida = "../../in/mis_out/lake-large-cutfreq-162K-aos.ppm";

  cutfreq_AOS(archivo_entrada,numero,archivo_salida);

  GTEST_ASSERT_TRUE(compararImagenes_AOS(archivo_salida, archivo_esperado));
}


int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}