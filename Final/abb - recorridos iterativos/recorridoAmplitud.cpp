#include <iostream>
#include <iomanip>
#include "recorridosIterativos.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/funcionesCola.h"
using namespace std;

/*
 * RECORRIDO POR AMPLITUD (por niveles), ITERATIVO con COLA.
 * Estrategia (BFS): se encola la raiz. Mientras la cola no este vacia,
 * se desencola un nodo, se imprime y se encolan sus hijos (izquierdo y luego derecho).
 * Como la cola es FIFO, se terminan todos los nodos de un nivel antes de pasar al siguiente.
 * Complejidad: O(n), cada nodo entra y sale de la cola una sola vez.
 */
void recorrerAmplitudIterativo(const struct ArbolBinarioBusqueda & arbol) {
    if (esArbolVacio(arbol)) return;

    struct Cola cola;
    construir(cola);
    encolar(cola, {arbol.raiz});

    while (not esColaVacia(cola)) {
        struct NodoArbolBinarioBusqueda * nodo = desencolar(cola).nodo;
        imprimirNodo(nodo);                                    // visitar

        if (not esNodoVacio(nodo->izquierda))                  // primero el hijo izquierdo
            encolar(cola, {nodo->izquierda});
        if (not esNodoVacio(nodo->derecha))                    // luego el derecho
            encolar(cola, {nodo->derecha});
    }
}
