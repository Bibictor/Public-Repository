# Add to this list all files related to common library
add_library(common
        progargs.cpp
        binaryio.cpp
        progargs.hpp
        binaryio.hpp
        compress.cpp
        compress.hpp
        cutfreq.cpp
        cutfreq.hpp
        inputs_main.cpp
        inputs_main.hpp
)
# Use this line only if you have dependencies from this library to GSL
target_link_libraries (common PRIVATE Microsoft.GSL::GSL)