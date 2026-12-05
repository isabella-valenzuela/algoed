#ifndef RECORRIDOSITERATIVOS_H
#define RECORRIDOSITERATIVOS_H
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"

/* Los 4 recorridos de un arbol, ITERATIVOS (sin recursion) usando TADs:
 *   Amplitud  -> Cola   (recorridoAmplitud.cpp)
 *   PreOrden  -> Pila   (recorridoPreOrden.cpp)
 *   EnOrden   -> Pila   (recorridoEnOrden.cpp)
 *   PostOrden -> 2 Pilas(recorridoPostOrden.cpp)
 */
void recorrerAmplitudIterativo(const struct ArbolBinarioBusqueda & arbol);
void recorrerPreOrdenIterativo(const struct ArbolBinarioBusqueda & arbol);
void recorrerEnOrdenIterativo(const struct ArbolBinarioBusqueda & arbol);
void recorrerPostOrdenIterativo(const struct ArbolBinarioBusqueda & arbol);

#endif //RECORRIDOSITERATIVOS_H
