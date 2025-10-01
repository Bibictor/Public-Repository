#!/bin/sh

# ----------------------------- #
# TESTS FUNCIONALES DE MAXLEVEL #
# ----------------------------- #

# Ejecuta la operación maxlevel sobre deer-small con intensidad de 100
../cmake-build-release/imtool-aos/imtool-aos ../in/entrada/deer-small.ppm ../in/mis_out/deer-small100-aos.ppm maxlevel 100

# Ejecuta la operación maxlevel sobre deer-small con intensidad de 1000
../cmake-build-release/imtool-aos/imtool-aos ../in/entrada/deer-small.ppm ../in/mis_out/deer-small1000-aos.ppm maxlevel 1000

# Ejecuta la operación maxlevel sobre deer-small con intensidad de 65535
../cmake-build-release/imtool-aos/imtool-aos ../in/entrada/deer-small.ppm ../in/mis_out/deer-small65535-aos.ppm maxlevel 65535

echo "\nTEST 1: Caso donde se compara el resultado deer-small maxlevel 100 con deer-small100 esperado"
if cmp -s "../in/mis_out/deer-small100-aos.ppm" "../in/output-esperado/maxlevel/deer-small-100.ppm"; then
	echo "Test maxlevel-aos-deer-small100 correcto."
else
	echo "Test maxlevel-aos-deer-small100 fallido."
fi


echo "\nTEST 2: Caso donde se compara el resultado deer-small maxlevel 1000 con deer-small1000 esperado"
if cmp -s "../in/mis_out/deer-small1000-aos.ppm" "../in/output-esperado/maxlevel/deer-small-1000.ppm"; then
	echo "Test maxlevel-aos-deer-small1000 correcto."
else
	echo "Test maxlevel-aos-deer-small1000 fallido."
fi

echo "\nTEST 3: Caso donde se compara el resultado deer-small maxlevel 65535 con deer-small65535 esperado"
if cmp -s "../in/mis_out/deer-small65535-aos.ppm" "../in/output-esperado/maxlevel/deer-small-65535.ppm"; then
	echo "Test maxlevel-aos-deer-small65535 correcto."
else
	echo "Test maxlevel-aos-deer-small65535 fallido."
fi

echo "\n"
