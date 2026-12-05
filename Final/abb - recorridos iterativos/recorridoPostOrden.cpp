#include <iostream>
#include <iomanip>
#include "recorridosIterativos.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"
using namespace std;

/*
 * RECORRIDO EN POST-ORDEN (Izquierda, Derecha, Raiz), ITERATIVO con DOS PILAS.
 * Estrategia: con pila1 se hace un recorrido Raiz, Derecha, Izquierda
 * (como el pre-orden, pero apilando primero el IZQUIERDO y luego el DERECHO).
 * Cada nodo que sale de pila1 se guarda en pila2. Ese orden, leido al reves,
 * es Izquierda, Derecha, Raiz: al vaciar pila2 (LIFO) sale justo el post-orden.
 * Complejidad: O(n).
 */
void recorrerPostOrdenIterativo(const struct ArbolBinarioBusqueda & arbol) {
    if (esArbolVacio(arbol)) return;

    struct Pila pila1, pila2;
    construir(pila1);
    construir(pila2);
    apilar(pila1, {arbol.raiz});

    while (not esPilaVacia(pila1)) {                           // genera Raiz, Der, Izq
        struct NodoArbolBinarioBusqueda * nodo = desapilar(pila1).nodo;
        apilar(pila2, {nodo});                                 // se guarda para invertir

        if (not esNodoVacio(nodo->izquierda))                  // izquierdo primero...
            apilar(pila1, {nodo->izquierda});
        if (not esNodoVacio(nodo->derecha))                    // ...para que el derecho salga antes
            apilar(pila1, {nodo->derecha});
    }

    while (not esPilaVacia(pila2))                             // al vaciar sale Izq, Der, Raiz
        imprimirNodo(desapilar(pila2).nodo);
}
