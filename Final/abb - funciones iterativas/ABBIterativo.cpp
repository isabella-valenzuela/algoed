/*
 * ABB ITERATIVO: insertar, buscar y eliminar SIN recursion.
 * Ninguna de las tres necesita TAD: solo bajan por UN camino del arbol.
 * Para verificar se usa un recorrido EN ORDEN iterativo con pila (ese si necesita TAD).
 */
#include <iostream>
#include <iomanip>
using namespace std;

/* ======================= ESTRUCTURAS DEL ABB (como la biblioteca) ======================= */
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

/* ======================= TAD PILA (solo para el recorrido de verificacion) ======================= */
struct ElementoPila { struct NodoArbolBinarioBusqueda * nodo; };
struct NodoPila { struct ElementoPila elemento; struct NodoPila * siguiente; };
struct Pila { struct NodoPila * inicio; int longitud; };

void construir(struct Pila & pila) { pila.inicio = nullptr; pila.longitud = 0; }
bool esPilaVacia(const struct Pila & pila) { return pila.inicio == nullptr; }
void apilar(struct Pila & pila, const struct ElementoPila & elemento) {
    struct NodoPila * nuevo = new struct NodoPila;
    nuevo->elemento = elemento;
    nuevo->siguiente = pila.inicio;
    pila.inicio = nuevo;
    pila.longitud++;
}
struct ElementoPila desapilar(struct Pila & pila) {
    struct NodoPila * sale = pila.inicio;
    struct ElementoPila elemento = sale->elemento;
    pila.inicio = sale->siguiente;
    pila.longitud--;
    delete sale;
    return elemento;
}

/* ======================= INSERTAR ITERATIVO ======================= */

/*
 * Estrategia: se baja guardando el ultimo nodo visitado (padre) hasta llegar a nullptr.
 * Luego el nuevo nodo se planta como hijo izquierdo o derecho del padre.
 * Complejidad: O(altura): O(log n) balanceado, O(n) degenerado.
 */
void insertarIterativo(struct ArbolBinarioBusqueda & arbol, const struct ElementoArbolBinarioBusqueda & elemento) {
    struct NodoArbolBinarioBusqueda * padre = nullptr;
    struct NodoArbolBinarioBusqueda * actual = arbol.raiz;
    while (not esNodoVacio(actual)) {
        padre = actual;                                       // recordar antes de bajar
        if (elemento.numero < actual->elemento.numero) actual = actual->izquierda;
        else if (elemento.numero > actual->elemento.numero) actual = actual->derecha;
        else {
            cout << "El elemento " << elemento.numero << " ya se encuentra en el arbol" << endl;
            return;
        }
    }
    if (esNodoVacio(padre))                                   // arbol vacio
        plantarNodoArbolBinario(arbol.raiz, nullptr, elemento, nullptr);
    else if (elemento.numero < padre->elemento.numero)
        plantarNodoArbolBinario(padre->izquierda, nullptr, elemento, nullptr);
    else
        plantarNodoArbolBinario(padre->derecha, nullptr, elemento, nullptr);
}

/* ======================= BUSCAR ITERATIVO ======================= */

/*
 * Estrategia: se baja comparando; menor a la izquierda, mayor a la derecha,
 * hasta encontrarlo o llegar a nullptr. Complejidad: O(altura).
 * Devuelve el nodo (o nullptr): sirve para saber si esta y para usar sus datos.
 */
struct NodoArbolBinarioBusqueda * buscarIterativo(const struct ArbolBinarioBusqueda & arbol, int valor) {
    struct NodoArbolBinarioBusqueda * actual = arbol.raiz;
    while (not esNodoVacio(actual) and actual->elemento.numero != valor) {
        if (valor < actual->elemento.numero) actual = actual->izquierda;
        else actual = actual->derecha;
    }
    return actual;
}

bool buscar(const struct ArbolBinarioBusqueda & arbol, int valor) {
    return not esNodoVacio(buscarIterativo(arbol, valor));
}

/* ======================= ELIMINAR ITERATIVO ======================= */

/*
 * Estrategia:
 *   1. Buscar el nodo guardando a su padre.
 *   2. Si tiene DOS hijos: buscar el sucesor (el minimo del subarbol derecho) guardando
 *      tambien a SU padre. Copiar el valor del sucesor en el nodo y pasar a borrar el
 *      sucesor, que tiene a lo mas un hijo (el derecho; izquierdo no tiene porque es el minimo).
 *   3. Borrar un nodo de 0 o 1 hijo: su padre pasa a apuntar a ese hijo (o a nullptr).
 *      Si no tiene padre, era la raiz: la raiz pasa a ser el hijo.
 * Complejidad: O(altura).
 */
void eliminarIterativo(struct ArbolBinarioBusqueda & arbol, int valor) {
    // 1. Buscar el nodo y su padre
    struct NodoArbolBinarioBusqueda * padre = nullptr;
    struct NodoArbolBinarioBusqueda * actual = arbol.raiz;
    while (not esNodoVacio(actual) and actual->elemento.numero != valor) {
        padre = actual;
        if (valor < actual->elemento.numero) actual = actual->izquierda;
        else actual = actual->derecha;
    }
    if (esNodoVacio(actual)) {
        cout << "El elemento " << valor << " no esta en el arbol" << endl;
        return;
    }

    // 2. Dos hijos: reemplazar por el sucesor y pasar a borrar el sucesor
    if (not esNodoVacio(actual->izquierda) and not esNodoVacio(actual->derecha)) {
        struct NodoArbolBinarioBusqueda * padreSucesor = actual;
        struct NodoArbolBinarioBusqueda * sucesor = actual->derecha;
        while (not esNodoVacio(sucesor->izquierda)) {         // el mas a la izquierda del subarbol derecho
            padreSucesor = sucesor;
            sucesor = sucesor->izquierda;
        }
        actual->elemento = sucesor->elemento;                  // copiar el valor
        padre = padreSucesor;                                  // ahora se borra el sucesor
        actual = sucesor;
    }

    // 3. Borrar 'actual', que tiene 0 o 1 hijo
    struct NodoArbolBinarioBusqueda * hijo = esNodoVacio(actual->izquierda) ? actual->derecha : actual->izquierda;
    if (esNodoVacio(padre))
        arbol.raiz = hijo;                                     // se borro la raiz
    else if (padre->izquierda == actual)
        padre->izquierda = hijo;
    else
        padre->derecha = hijo;
    delete actual;
}

/* ======================= RECORRIDO EN ORDEN ITERATIVO (verificacion) ======================= */

void recorrerEnOrdenIterativo(const struct ArbolBinarioBusqueda & arbol) {
    struct Pila pila;
    construir(pila);
    struct NodoArbolBinarioBusqueda * actual = arbol.raiz;
    while (not esNodoVacio(actual) or not esPilaVacia(pila)) {
        while (not esNodoVacio(actual)) {
            apilar(pila, {actual});
            actual = actual->izquierda;
        }
        actual = desapilar(pila).nodo;
        cout << setw(5) << actual->elemento.numero;
        actual = actual->derecha;
    }
    cout << endl;
}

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
    int valores[] = {100, 50, 150, 125, 175, 200, 25, 75};
    for (int v : valores) insertarIterativo(arbol, {v});
    insertarIterativo(arbol, {50});                            // repetido

    cout << "En orden: ";
    recorrerEnOrdenIterativo(arbol);                           // 25 50 75 100 125 150 175 200

    cout << "Se encuentra 125: " << buscar(arbol, 125) << endl;
    cout << "Se encuentra 130: " << buscar(arbol, 130) << endl;

    eliminarIterativo(arbol, 175);     // 1 hijo (200)
    eliminarIterativo(arbol, 25);      // hoja
    eliminarIterativo(arbol, 150);     // 2 hijos: lo reemplaza 200
    eliminarIterativo(arbol, 100);     // la raiz, 2 hijos: la reemplaza 125
    eliminarIterativo(arbol, 999);     // no existe

    cout << "En orden despues del borrado: ";
    recorrerEnOrdenIterativo(arbol);                           // 50 75 125 200 (igual que Paideia)
    return 0;
}
