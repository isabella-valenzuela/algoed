#include <iostream>
#include <iomanip>
#include "recorridosIterativos.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"
using namespace std;

/*
 * RECORRIDO EN PRE-ORDEN (Raiz, Izquierda, Derecha), ITERATIVO con PILA.
 * Estrategia (DFS): se apila la raiz. Mientras la pila no este vacia, se desapila
 * un nodo, se imprime de inmediato (por eso es PRE) y se apilan sus hijos.
 * Se apila PRIMERO el DERECHO y LUEGO el IZQUIERDO: como la pila es LIFO,
 * el izquierdo sale antes y se procesa todo su subarbol antes que el derecho.
 * Complejidad: O(n).
 */
void recorrerPreOrdenIterativo(const struct ArbolBinarioBusqueda & arbol) {
    if (esArbolVacio(arbol)) return;

    struct Pila pila;
    construir(pila);
    apilar(pila, {arbol.raiz});

    while (not esPilaVacia(pila)) {
        struct NodoArbolBinarioBusqueda * nodo = desapilar(pila).nodo;
        imprimirNodo(nodo);                                    // visitar la raiz primero

        if (not esNodoVacio(nodo->derecha))                    // derecho primero...
            apilar(pila, {nodo->derecha});
        if (not esNodoVacio(nodo->izquierda))                  // ...para que el izquierdo salga antes
            apilar(pila, {nodo->izquierda});
    }
}
