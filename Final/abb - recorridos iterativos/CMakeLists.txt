cmake_minimum_required(VERSION 3.20)
project(RecorridosIterativos)
set(CMAKE_CXX_STANDARD 17)
add_executable(RecorridosIterativos
        main.cpp
        recorridoAmplitud.cpp
        recorridoPreOrden.cpp
        recorridoEnOrden.cpp
        recorridoPostOrden.cpp
        BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.cpp
        BibliotecaPila/funcionesPila.cpp
        BibliotecaCola/funcionesCola.cpp)
