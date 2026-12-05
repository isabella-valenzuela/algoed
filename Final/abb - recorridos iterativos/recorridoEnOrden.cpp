#include <iostream>
#include <iomanip>
#include "recorridosIterativos.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"
using namespace std;

/*
 * RECORRIDO EN ORDEN (Izquierda, Raiz, Derecha), ITERATIVO con PILA.
 * Estrategia: desde el nodo actual se baja TODO a la izquierda apilando cada nodo
 * (quedan pendientes de imprimir). Cuando ya no hay izquierda, se desapila un nodo,
 * se imprime (ya se termino su subarbol izquierdo) y se pasa a su subarbol derecho,
 * donde se repite lo mismo.
 * El ciclo sigue mientras haya un nodo por explorar (actual) O pendientes en la pila.
 * En un ABB este recorrido imprime los valores ORDENADOS.
 * Complejidad: O(n).
 */
void recorrerEnOrdenIterativo(const struct ArbolBinarioBusqueda & arbol) {
    struct Pila pila;
    construir(pila);
    struct NodoArbolBinarioBusqueda * actual = arbol.raiz;

    while (not esNodoVacio(actual) or not esPilaVacia(pila)) {
        while (not esNodoVacio(actual)) {                      // bajar todo a la izquierda
            apilar(pila, {actual});
            actual = actual->izquierda;
        }
        actual = desapilar(pila).nodo;                         // el mas a la izquierda pendiente
        imprimirNodo(actual);                                  // visitar (su izquierda ya se hizo)
        actual = actual->derecha;                              // ahora su subarbol derecho
    }
}
