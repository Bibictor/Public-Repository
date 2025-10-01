#include "../imgsoa/imagesoa.hpp"


#include <fstream>
#include <gtest/gtest.h>
#include <random>

constexpr uint16_t intensidad100 = 100;
constexpr uint16_t intensidad1000 = 1000;
constexpr uint16_t intensidad65535 = 65535;
constexpr size_t tamaño100 = 100;
constexpr size_t tamaño1000 = 1000;
constexpr size_t tamaño8000 = 8000;



TEST(infoAOS, archivo_personalizado) {

  Dimensions const dim(3, 2);
  ImagenSOA datos(dim, intensidad65535);

  std::string const nombreArchivo = "test_infoSOA.ppm";

  datos.r.resize(datos.ancho * datos.alto);
  datos.g.resize(datos.ancho * datos.alto);
  datos.b.resize(datos.ancho * datos.alto);

  // Crear píxeles de prueba
  for (size_t i = 0; i < datos.ancho * datos.alto; ++i) {
    datos.r[i] = static_cast<std::uint16_t>(i);
    datos.g[i] = static_cast<std::uint16_t>(i+1);
    datos.b[i] = static_cast<std::uint16_t>(i+2);
  }
  // Escribir la imagen en formato SOA
  escribirPPM_SOA(datos, nombreArchivo);

  std::ostringstream const salida_info;
  std::streambuf* const buffer_cout_anterior = std::cout.rdbuf(salida_info.rdbuf());

  info_SOA("test_infoSOA.ppm");

  EXPECT_EQ(salida_info.str(),"Dimensiones: 3x2\nMax Color: 65535\n"
                              "(0, 1, 2)\n(1, 2, 3)\n(2, 3, 4)\n"
                              "(3, 4, 5)\n(4, 5, 6)\n(5, 6, 7)\n");

  std::cout.rdbuf(buffer_cout_anterior);
}

TEST(maxlevelSOA, deer_small100) {
  std::string const archivo_entrada = "../../in/entrada/deer-small.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/maxlevel/deer-small-100.ppm";
  std::string const archivo_salida = "../../in/mis_out/salida.ppm";

  maxlevel_SOA(archivo_entrada, intensidad100, archivo_salida);

  GTEST_ASSERT_TRUE(compararImagenes_SOA(archivo_salida, archivo_esperado));
}

TEST(maxlevelSOA, deer_small1000) {
  std::string const archivo_entrada = "../../in/entrada/deer-small.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/maxlevel/deer-small-1000.ppm";
  std::string const archivo_salida = "../../in/mis_out/salida.ppm";

  maxlevel_SOA(archivo_entrada, intensidad1000, archivo_salida);

  GTEST_ASSERT_TRUE(compararImagenes_SOA(archivo_salida, archivo_esperado));
}

TEST(maxlevelSOA, deer_small65535) {
  std::string const archivo_entrada = "../../in/entrada/deer-small.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/maxlevel/deer-small-65535.ppm";
  std::string const archivo_salida = "../../in/mis_out/salida.ppm";

  maxlevel_SOA(archivo_entrada, intensidad65535, archivo_salida);

  GTEST_ASSERT_TRUE(compararImagenes_SOA(archivo_salida, archivo_esperado));
}


TEST(compressSOA, deer_small) {
  std::string const archivo_entrada = "../../in/entrada/deer-small.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/compress/deer-small.cppm";
  std::string const archivo_comprimido = "../../in/mis_out/salida.ppm";
  Ruta_Archivo archivo;
  archivo.entrada = archivo_entrada;
  archivo.salida = archivo_comprimido;

  compress_SOA(archivo);

  std::vector<char> const contenido_salida = leer_archivo_binario(archivo_comprimido);
  std::vector<char> const contenido_esperado = leer_archivo_binario(archivo_esperado);

  EXPECT_EQ(contenido_salida, contenido_esperado);}

TEST(compressSOA, lake_small) {
  std::string const archivo_entrada = "../../in/entrada/lake-small.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/compress/lake-small.cppm";
  std::string const archivo_comprimido = "../../in/mis_out/salida.ppm";
  Ruta_Archivo archivo;
  archivo.entrada = archivo_entrada;
  archivo.salida = archivo_comprimido;

  compress_SOA(archivo);

  std::vector<char> const contenido_salida = leer_archivo_binario(archivo_comprimido);
  std::vector<char> const contenido_esperado = leer_archivo_binario(archivo_esperado);

  EXPECT_EQ(contenido_salida, contenido_esperado);}

TEST(cutfreq_SOA,lakelarge100K){
  const int numero=100000;
  std::string const archivo_entrada = "../../in/entrada/lake-large.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/cutfreq/lake-large-100K.ppm";
  std::string const archivo_salida = "../../in/mis_out/lake-large-cutfreq-100K-soa.ppm";

  cutfreq_SOA(archivo_entrada,numero,archivo_salida);

  GTEST_ASSERT_TRUE(compararImagenes_SOA(archivo_salida, archivo_esperado));
}

TEST(cutfreq_SOA,lakelarge162K){
  const int numero=162000;
  std::string const archivo_entrada = "../../in/entrada/lake-large.ppm";
  std::string const archivo_esperado = "../../in/output-esperado/cutfreq/lake-large-162K.ppm";
  std::string const archivo_salida = "../../in/mis_out/lake-large-cutfreq-162K-soa.ppm";

  cutfreq_SOA(archivo_entrada,numero,archivo_salida);

  GTEST_ASSERT_TRUE(compararImagenes_SOA(archivo_salida, archivo_esperado));
}


TEST(escaladaSOA, deersmall100) {
  std::string const archivo_esperado = "../../in/output-esperado/resize/deer-small-100.ppm";

  Entrada_Resize in_resize;
  in_resize.entrada = "../../in/entrada/deer-small.ppm";
  in_resize.salida = "../../in/mis_out/imagen_escaladaSOA1.ppm";
  in_resize.ancho = tamaño100;
  in_resize.alto = tamaño100;

  escalada_SOA(in_resize);

  GTEST_ASSERT_TRUE(compararImagenes_SOA(in_resize.salida, archivo_esperado));

}

TEST(escaladaSOA, deersmall1000) {
  std::string const archivo_esperado = "../../in/output-esperado/resize/deer-small-1000.ppm";

  Entrada_Resize in_resize;
  in_resize.entrada = "../../in/entrada/deer-small.ppm";
  in_resize.salida = "../../in/mis_out/imagen_escaladaSOA2.ppm";
  in_resize.ancho = tamaño1000;
  in_resize.alto = tamaño1000;

  escalada_SOA(in_resize);

  GTEST_ASSERT_TRUE(compararImagenes_SOA(in_resize.salida, archivo_esperado));

}

TEST(escaladaSOA, deerlarge100) {
  std::string const archivo_esperado = "../../in/output-esperado/resize/deer-large-100.ppm";

  Entrada_Resize in_resize;
  in_resize.entrada = "../../in/entrada/deer-large.ppm";
  in_resize.salida = "../../in/mis_out/imagen_escaladaSOA3.ppm";
  in_resize.ancho = tamaño100;
  in_resize.alto = tamaño100;

  escalada_SOA(in_resize);

  GTEST_ASSERT_TRUE(compararImagenes_SOA(in_resize.salida, archivo_esperado));

}

TEST(escaladaSOA, deerlarge1000) {
  std::string const archivo_esperado = "../../in/output-esperado/resize/deer-large-1000.ppm";

  Entrada_Resize in_resize;
  in_resize.entrada = "../../in/entrada/deer-large.ppm";
  in_resize.salida = "../../in/mis_out/imagen_escaladaSOA4.ppm";
  in_resize.ancho = tamaño1000;
  in_resize.alto = tamaño1000;

  escalada_SOA(in_resize);

  GTEST_ASSERT_TRUE(compararImagenes_SOA(in_resize.salida, archivo_esperado));

}
TEST(escaladaSOA, lakelarge8000) {

  Entrada_Resize in_resize;
  in_resize.entrada = "../../in/entrada/lake-large.ppm";
  in_resize.salida = "../../in/mis_out/imagen_escaladaSOA5.ppm";
  in_resize.ancho = tamaño8000;
  in_resize.alto = tamaño8000;

  escalada_SOA(in_resize);

}



int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}