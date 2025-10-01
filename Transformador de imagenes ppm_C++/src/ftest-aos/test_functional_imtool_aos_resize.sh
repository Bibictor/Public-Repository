#!/bin/sh

# ----------------------------- #
# TESTS FUNCIONALES DE RESIZE #
# ----------------------------- #

# Ejecuta la operación resize sobre deer-small
../cmake-build-release/imtool-aos/imtool-aos ../in/entrada/deer-small.ppm ../in/mis_out/deer-small-resize100-aos.ppm resize 100 100

# Ejecuta la operación resize sobre lake-small
../cmake-build-release/imtool-aos/imtool-aos ../in/entrada/lake-small.ppm ../in/mis_out/lake-small-resize1000-aos.ppm resize 1000 1000

echo "\nTEST 1: Caso donde se compara el resultado deer-small resize 100 con deer-small-100 esperado"
if cmp -s "../in/mis_out/deer-small-resize100-aos.ppm" "../in/output-esperado/resize/deer-small-100.ppm"; then
	echo "Test resize-aos-deer-small correcto."
else
	echo "Test resize-aos-deer-small fallido."
fi

echo "\nTEST 2: Caso donde se compara el resultado lake-small resize 1000 con lake-small-1000 esperado"
if cmp -s "../in/mis_out/lake-small-resize1000-aos.ppm" "../in/output-esperado/resize/lake-small-1000.ppm"; then
	echo "Test resize-aos-lake-small correcto."
else
	echo "Test resize-aos-lake-small fallido."
fi

echo "\nTEST 3: Caso donde se compara un resultado erroneo resize con deer-small-100 esperado"
if cmp -s "../in/mis_out/lake-small-resize1000-aos.ppm" "../in/output-esperado/resize/deer-small-100.ppm"; then
	echo "Test resize-aos-deer-small-erroneo fallido, los archivos son iguales."
else
	echo "Test resize-aos-deer-small-erroneo correcto, los archivos son distintos."
fi

echo "\nTEST 4: Caso donde se compara un resultado erroneo resize con lake-small-1000 esperado"
if cmp -s "../in/mis_out/deer-small-resize100-aos.ppm" "../in/output-esperado/resize/lake-small-1000.ppm"; then
	echo "Test resize-aos-deer-small-erroneo fallido, los archivos son iguales."
else
	echo "Test resize-aos-deer-small-erroneo correcto, los archivos son distintos."
fi

echo "\n"
