#include <iostream>
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "recorridosIterativos.h"
using namespace std;

int main() {
    struct ArbolBinarioBusqueda arbol;
    construir(arbol);

    /* Mismo arbol del main de Paideia:
     *              100
     *            /     \
     *          50       150
     *         /  \     /   \
     *        25  75  125   175
     *                         \
     *                         200
     */
    insertar(arbol, {100});
    insertar(arbol, {50});
    insertar(arbol, {150});
    insertar(arbol, {125});
    insertar(arbol, {175});
    insertar(arbol, {200});
    insertar(arbol, {25});
    insertar(arbol, {75});

    cout << "Amplitud iterativo:  ";
    recorrerAmplitudIterativo(arbol);   cout << endl;   //  100   50  150   25   75  125  175  200

    cout << "PreOrden iterativo:  ";
    recorrerPreOrdenIterativo(arbol);   cout << endl;   //  100   50   25   75  150  125  175  200

    cout << "EnOrden iterativo:   ";
    recorrerEnOrdenIterativo(arbol);    cout << endl;   //   25   50   75  100  125  150  175  200

    cout << "PostOrden iterativo: ";
    recorrerPostOrdenIterativo(arbol);  cout << endl;   //   25   75   50  125  200  175  150  100

    /* Comparacion con los recursivos de la biblioteca (deben coincidir) */
    cout << endl << "PreOrden recursivo:  ";  recorrerPreOrden(arbol);  cout << endl;
    cout << "EnOrden recursivo:   ";          recorrerEnOrden(arbol);   cout << endl;
    cout << "PostOrden recursivo: ";          recorrerPostOrden(arbol); cout << endl;

    destruirArbolBinario(arbol);
    return 0;
}
