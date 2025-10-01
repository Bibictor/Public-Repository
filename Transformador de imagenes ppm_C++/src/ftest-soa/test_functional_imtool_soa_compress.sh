#!/bin/sh

# ----------------------------- #
# TESTS FUNCIONALES DE COMPRESS #
# ----------------------------- #

# Ejecuta la operación compress sobre deer-small
../cmake-build-release/imtool-soa/imtool-soa ../in/entrada/deer-small.ppm ../in/mis_out/deer-small-compress-soa.ppm compress

# Ejecuta la operación compress sobre lake-small
../cmake-build-release/imtool-soa/imtool-soa ../in/entrada/lake-small.ppm ../in/mis_out/lake-small-compress-soa.ppm compress

echo "\nTEST 1: Caso donde se compara el resultado deer-small comprimido con deer-small esperado"
if cmp -s "../in/mis_out/deer-small-compress-soa.ppm" "../in/output-esperado/compress/deer-small.cppm"; then
	echo "Test compress-soa-deer-small correcto."
else
	echo "Test compress-soa-deer-small fallido."
fi

echo "\nTEST 2: Caso donde se compara el resultado lake-small comprimido con lake-small esperado"
if cmp -s "../in/mis_out/lake-small-compress-soa.ppm" "../in/output-esperado/compress/lake-small.cppm"; then
	echo "Test compress-soa-lake-small correcto."
else
	echo "Test compress-soa-lake-small fallido."
fi

echo "\nTEST 3: Caso donde se compara un resultado erroneo comprimido con deer-small esperado"
if cmp -s "../in/mis_out/lake-small-compress-soa.ppm" "../in/output-esperado/compress/deer-small.cppm"; then
	echo "Test compress-soa-deer-small-erroneo fallido, los archivos son iguales."
else
	echo "Test compress-soa-deer-small-erroneo correcto, los archivos son distintos."
fi

echo "\nTEST 4: Caso donde se compara un resultado erroneo comprimido con lake-small esperado"
if cmp -s "../in/mis_out/deer-small-compress-soa.ppm" "../in/output-esperado/compress/lake-small.cppm"; then
	echo "Test compress-soa-deer-small-erroneo fallido, los archivos son iguales."
else
	echo "Test compress-soa-deer-small-erroneo correcto, los archivos son distintos."
fi

echo "\n"
