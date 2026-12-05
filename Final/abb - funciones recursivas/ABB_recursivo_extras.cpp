/*
 * ABB RECURSIVO: FUNCIONES QUE SUELEN CAER
 *   1. Construir un ABB BALANCEADO desde un arreglo ordenado, O(n)   (Examen 2025-1 P1)
 *   2. k-esimo menor con contador (sin campo size)
 *   3. Mediana (sin campo size)
 *   4. Imprimir los valores en un rango [a, b] con poda
 *   5. Verificar si un arbol binario es ABB
 * Mismas estructuras y nombres que la biblioteca del curso.
 */
#include <iostream>
#include <iomanip>
#include <climits>
using namespace std;

struct ElementoArbolBinarioBusqueda { int numero; };
struct NodoArbolBinarioBusqueda {
    struct ElementoArbolBinarioBusqueda elemento;
    struct NodoArbolBinarioBusqueda * izquierda;
    struct NodoArbolBinarioBusqueda * derecha;
};
struct ArbolBinarioBusqueda { struct NodoArbolBinarioBusqueda * raiz; };

void construir(struct ArbolBinarioBusqueda & arbol) { arbol.raiz = nullptr; }
bool esNodoVacio(const struct NodoArbolBinarioBusqueda * nodo) { return nodo == nullptr; }

void plantarNodoArbolBinario(struct NodoArbolBinarioBusqueda *& nodo, struct NodoArbolBinarioBusqueda * izquierda,
                             const struct ElementoArbolBinarioBusqueda & elemento, struct NodoArbolBinarioBusqueda * derecha) {
    struct NodoArbolBinarioBusqueda * nuevo = new struct NodoArbolBinarioBusqueda;
    nuevo->derecha = derecha;
    nuevo->izquierda = izquierda;
    nuevo->elemento = elemento;
    nodo = nuevo;
}

void recorrerPreOrdenRecursivo(struct NodoArbolBinarioBusqueda * nodo) {
    if (esNodoVacio(nodo)) return;
    cout << setw(4) << nodo->elemento.numero;
    recorrerPreOrdenRecursivo(nodo->izquierda);
    recorrerPreOrdenRecursivo(nodo->derecha);
}

int numeroNodosRecursivo(struct NodoArbolBinarioBusqueda * nodo) {
    if (esNodoVacio(nodo)) return 0;
    return 1 + numeroNodosRecursivo(nodo->izquierda) + numeroNodosRecursivo(nodo->derecha);
}

/* ======================= 1. ABB BALANCEADO DESDE ARREGLO ORDENADO ======================= */
/*
 * Estrategia: Divide y venceras. El elemento del MEDIO es la raiz (deja la misma cantidad
 * de elementos a cada lado); la mitad izquierda forma el subarbol izquierdo y la derecha
 * el derecho, recursivamente. Primero se construyen los hijos y luego se planta el nodo.
 * Complejidad: cada elemento se planta una vez => T(n) = 2T(n/2) + O(1) => O(n).
 */
void construirBalanceadoRecursivo(struct NodoArbolBinarioBusqueda *& nodo, int A[], int ini, int fin) {
    if (ini > fin) { nodo = nullptr; return; }            // rango vacio: subarbol vacio
    int med = (ini + fin) / 2;
    struct NodoArbolBinarioBusqueda * izq = nullptr, * der = nullptr;
    construirBalanceadoRecursivo(izq, A, ini, med - 1);
    construirBalanceadoRecursivo(der, A, med + 1, fin);
    plantarNodoArbolBinario(nodo, izq, {A[med]}, der);
}

void construirBalanceado(struct ArbolBinarioBusqueda & arbol, int A[], int n) {
    construirBalanceadoRecursivo(arbol.raiz, A, 0, n - 1);
}

/* ======================= 2. K-ESIMO MENOR (contador) ======================= */
/*
 * Estrategia: recorrido EN ORDEN (sale ordenado) contando los nodos visitados.
 * El contador va por REFERENCIA para que todas las llamadas compartan la cuenta.
 * Se corta en cuanto se encuentra. Complejidad: O(n) en el peor caso.
 */
void kEsimoRecursivo(struct NodoArbolBinarioBusqueda * nodo, int k, int & contador, int & resultado) {
    if (esNodoVacio(nodo) or contador >= k) return;
    kEsimoRecursivo(nodo->izquierda, k, contador, resultado);
    contador++;
    if (contador == k) { resultado = nodo->elemento.numero; return; }
    kEsimoRecursivo(nodo->derecha, k, contador, resultado);
}

int kEsimoMenor(const struct ArbolBinarioBusqueda & arbol, int k) {
    if (k < 1 or k > numeroNodosRecursivo(arbol.raiz)) {
        cout << "k fuera de rango" << endl;
        return -1;
    }
    int contador = 0, resultado = -1;
    kEsimoRecursivo(arbol.raiz, k, contador, resultado);
    return resultado;
}

/* ======================= 3. MEDIANA ======================= */
double mediana(const struct ArbolBinarioBusqueda & arbol) {
    int n = numeroNodosRecursivo(arbol.raiz);
    if (n == 0) { cout << "Arbol vacio" << endl; return 0; }
    if (n % 2 == 1) return kEsimoMenor(arbol, (n + 1) / 2);
    return (kEsimoMenor(arbol, n / 2) + kEsimoMenor(arbol, n / 2 + 1)) / 2.0;   // 2.0, no 2
}

/* ======================= 4. RANGO [a, b] CON PODA ======================= */
/*
 * Solo baja a la izquierda si ahi puede haber valores >= a, y a la derecha si puede
 * haber valores <= b. Sale en orden ascendente.
 */
void imprimirRango(struct NodoArbolBinarioBusqueda * nodo, int a, int b) {
    if (esNodoVacio(nodo)) return;
    if (nodo->elemento.numero > a) imprimirRango(nodo->izquierda, a, b);
    if (nodo->elemento.numero >= a and nodo->elemento.numero <= b) cout << setw(4) << nodo->elemento.numero;
    if (nodo->elemento.numero < b) imprimirRango(nodo->derecha, a, b);
}

/* ======================= 5. ¿ES ABB? ======================= */
/*
 * Cada nodo debe estar en el rango (minimo, maximo) que le imponen TODOS sus ancestros,
 * no solo su padre. Al bajar a la izquierda el maximo pasa a ser el nodo; a la derecha, el minimo.
 */
bool esABB(struct NodoArbolBinarioBusqueda * nodo, long minimo, long maximo) {
    if (esNodoVacio(nodo)) return true;
    if (nodo->elemento.numero <= minimo or nodo->elemento.numero >= maximo) return false;
    return esABB(nodo->izquierda, minimo, nodo->elemento.numero) and
           esABB(nodo->derecha, nodo->elemento.numero, maximo);
}

int main() {
    // Ejemplos del examen 2025-1 P1
    int A[] = {2, 4, 6, 8, 10, 12, 14};
    int B[] = {-5, 1, 5, 8, 12, 16, 19, 22, 66};
    struct ArbolBinarioBusqueda arbolA, arbolB;
    construir(arbolA);
    construir(arbolB);
    construirBalanceado(arbolA, A, 7);
    construirBalanceado(arbolB, B, 9);
    cout << "Preorden A: "; recorrerPreOrdenRecursivo(arbolA.raiz); cout << endl;   // 8 4 2 6 12 10 14
    cout << "Preorden B: "; recorrerPreOrdenRecursivo(arbolB.raiz); cout << endl;   // 12 1 -5 5 8 19 16 22 66

    cout << endl << "3er menor de A: " << kEsimoMenor(arbolA, 3) << endl;          // 6
    cout << "Mediana de A (7 nodos): " << mediana(arbolA) << endl;                // 8
    cout << "Mediana de B (9 nodos): " << mediana(arbolB) << endl;                // 12

    cout << "Rango [5, 13] en A: "; imprimirRango(arbolA.raiz, 5, 13); cout << endl;   // 6 8 10 12
    cout << "A es ABB: " << esABB(arbolA.raiz, LONG_MIN, LONG_MAX) << endl;        // 1

    arbolA.raiz->izquierda->derecha->elemento.numero = 9;   // rompemos el ABB: 9 a la izquierda de 8
    cout << "Tras poner 9 a la izquierda de 8, A es ABB: " << esABB(arbolA.raiz, LONG_MIN, LONG_MAX) << endl;  // 0
    return 0;
}
