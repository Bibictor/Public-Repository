#!/bin/sh

# ----------------------------- #
# TESTS FUNCIONALES DE CUTFREQ AOS#
# ----------------------------- #

# Ejecuta la operación cutfreq sobre lake-large con n=100000
../cmake-build-release/imtool-aos/imtool-aos ../in/entrada/lake-large.ppm ../in/mis_out/lake-large-cutfreq-100K-aos.ppm cutfreq 100000

# Ejecuta la operación compress sobre lake-large con n=162000
../cmake-build-release/imtool-aos/imtool-aos ../in/entrada/lake-large.ppm ../in/mis_out/lake-large-cutfreq-162K-aos.ppm cutfreq 162000

echo "\nTEST 1: Caso donde se compara el resultado lake-large (n=100000) con lake-large-100K esperado"
if cmp -s "../in/mis_out/lake-large-cutfreq-100K-aos.ppm" "../in/output-esperado/cutfreq/lake-large-100K.ppm"; then
	echo "Test cutfreq-aos-lake-large-100K correcto."
else
	echo "Test cutfreq-aos-lake-large-100K fallido."
fi

echo "\nTEST 2: Caso donde se compara el resultado lake-large (n=162000) con lake-large-162K esperado"
if cmp -s "../in/mis_out/lake-large-cutfreq-162K-aos.ppm" "../in/output-esperado/cutfreq/lake-large-162K.ppm"; then
	echo "Test cutfreq-aos-lake-large-162K correcto."
else
	echo "Test cutfreq-aos-lake-large-162K fallido."
fi
echo "\n"