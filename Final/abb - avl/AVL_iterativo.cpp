/*
 * ARBOL AVL - VERSION ITERATIVA (con TAD Pila)
 * Mismo AVL que la version recursiva, pero sin recursion.
 * Idea clave: en la version recursiva, la "vuelta" de la recursion revisa los nodos
 * del camino de abajo hacia arriba. Aqui ese camino se guarda en una PILA al bajar,
 * y al terminar se desapila nodo por nodo (de abajo hacia arriba) para balancear.
 */
#include <iostream>
#include <iomanip>
using namespace std;

/* ======================= ESTRUCTURAS DEL ARBOL ======================= */

struct ElementoArbolBinarioBusqueda {
    int numero;
};

struct NodoArbolBinarioBusqueda {
    struct ElementoArbolBinarioBusqueda elemento;
    struct NodoArbolBinarioBusqueda * izquierda;
    struct NodoArbolBinarioBusqueda * derecha;
    int altura;     // altura del subarbol (hoja = 1)
    int size;       // cantidad de nodos del subarbol
};

struct ArbolBinarioBusqueda {
    struct NodoArbolBinarioBusqueda * raiz;
};

/* ======================= TAD PILA (estilo biblioteca del curso) ======================= */

struct ElementoPila {
    struct NodoArbolBinarioBusqueda * nodo;     // guarda nodos del camino
};

struct NodoPila {
    struct ElementoPila elemento;
    struct NodoPila * siguiente;
};

struct Pila {
    struct NodoPila * inicio;
    int longitud;
};

void construir(struct Pila & pila) {
    pila.inicio = nullptr;
    pila.longitud = 0;
}

bool esPilaVacia(const struct Pila & pila) {
    return pila.inicio == nullptr;
}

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

struct ElementoPila cima(const struct Pila & pila) {
    return pila.inicio->elemento;
}

void destruir(struct Pila & pila) {
    while (not esPilaVacia(pila)) desapilar(pila);
}

/* ======================= FUNCIONES BASICAS DEL ARBOL ======================= */

void construir(struct ArbolBinarioBusqueda & arbol) {
    arbol.raiz = nullptr;
}

bool esNodoVacio(const struct NodoArbolBinarioBusqueda * nodo) {
    return nodo == nullptr;
}

void plantarNodoArbolBinario(struct NodoArbolBinarioBusqueda *& nodo, struct NodoArbolBinarioBusqueda * izquierda,
                             const struct ElementoArbolBinarioBusqueda & elemento, struct NodoArbolBinarioBusqueda * derecha) {
    struct NodoArbolBinarioBusqueda * nuevo = new struct NodoArbolBinarioBusqueda;
    nuevo->elemento = elemento;
    nuevo->izquierda = izquierda;
    nuevo->derecha = derecha;
    nuevo->altura = 1;
    nuevo->size = 1;
    nodo = nuevo;
}

int alturaNodo(const struct NodoArbolBinarioBusqueda * nodo) {
    return esNodoVacio(nodo) ? 0 : nodo->altura;
}

int sizeNodo(const struct NodoArbolBinarioBusqueda * nodo) {
    return esNodoVacio(nodo) ? 0 : nodo->size;
}

int maximo(int a, int b) {
    return a >= b ? a : b;
}

void actualizar(struct NodoArbolBinarioBusqueda * nodo) {
    nodo->altura = 1 + maximo(alturaNodo(nodo->izquierda), alturaNodo(nodo->derecha));
    nodo->size = 1 + sizeNodo(nodo->izquierda) + sizeNodo(nodo->derecha);
}

int factorBalance(const struct NodoArbolBinarioBusqueda * nodo) {
    return alturaNodo(nodo->izquierda) - alturaNodo(nodo->derecha);
}

/* ======================= ROTACIONES (no usan recursion) ======================= */

struct NodoArbolBinarioBusqueda * rotarDerecha(struct NodoArbolBinarioBusqueda * y) {
    struct NodoArbolBinarioBusqueda * x = y->izquierda;
    struct NodoArbolBinarioBusqueda * B = x->derecha;
    x->derecha = y;
    y->izquierda = B;
    actualizar(y);
    actualizar(x);
    return x;
}

struct NodoArbolBinarioBusqueda * rotarIzquierda(struct NodoArbolBinarioBusqueda * x) {
    struct NodoArbolBinarioBusqueda * y = x->derecha;
    struct NodoArbolBinarioBusqueda * B = y->izquierda;
    y->izquierda = x;
    x->derecha = B;
    actualizar(x);
    actualizar(y);
    return y;
}

/* Igual que en la version recursiva: 4 casos LL, LR, RR, RL. Devuelve la nueva raiz del subarbol. */
struct NodoArbolBinarioBusqueda * balancear(struct NodoArbolBinarioBusqueda * nodo) {
    actualizar(nodo);
    int fb = factorBalance(nodo);
    if (fb > 1) {
        if (factorBalance(nodo->izquierda) < 0) {
            cout << "  Rotacion doble izquierda-derecha en " << nodo->elemento.numero << endl;
            nodo->izquierda = rotarIzquierda(nodo->izquierda);
        } else
            cout << "  Rotacion simple a la derecha en " << nodo->elemento.numero << endl;
        return rotarDerecha(nodo);
    }
    if (fb < -1) {
        if (factorBalance(nodo->derecha) > 0) {
            cout << "  Rotacion doble derecha-izquierda en " << nodo->elemento.numero << endl;
            nodo->derecha = rotarDerecha(nodo->derecha);
        } else
            cout << "  Rotacion simple a la izquierda en " << nodo->elemento.numero << endl;
        return rotarIzquierda(nodo);
    }
    return nodo;
}

/*
 * Rebalancea todo el camino guardado en la pila, de abajo hacia arriba.
 * Por cada nodo desapilado:
 *   1. se balancea (puede cambiar la raiz de su subarbol por una rotacion);
 *   2. se vuelve a enganchar ese subarbol a su padre (que es la nueva cima de la pila),
 *      o a arbol.raiz si ya no quedan padres.
 * Esto reemplaza al "nodo = balancear(nodo)" que hace la recursion al volver.
 */
void rebalancearCamino(struct ArbolBinarioBusqueda & arbol, struct Pila & camino) {
    while (not esPilaVacia(camino)) {
        struct NodoArbolBinarioBusqueda * nodo = desapilar(camino).nodo;
        struct NodoArbolBinarioBusqueda * nuevaRaiz = balancear(nodo);

        if (esPilaVacia(camino))
            arbol.raiz = nuevaRaiz;                            // era la raiz del arbol
        else {
            struct NodoArbolBinarioBusqueda * padre = cima(camino).nodo;
            if (padre->izquierda == nodo) padre->izquierda = nuevaRaiz;
            else padre->derecha = nuevaRaiz;
        }
    }
}

/* ======================= INSERTAR (ITERATIVO) ======================= */

/*
 * Estrategia: se baja desde la raiz como en un ABB, apilando cada nodo visitado
 * (el camino). Se planta el nuevo nodo como hoja. Luego se rebalancea el camino
 * desapilando de abajo hacia arriba.
 * Complejidad: O(log n) (el camino tiene la altura del arbol).
 */
void insertarIterativo(struct ArbolBinarioBusqueda & arbol, const struct ElementoArbolBinarioBusqueda & elemento) {
    if (esNodoVacio(arbol.raiz)) {
        plantarNodoArbolBinario(arbol.raiz, nullptr, elemento, nullptr);
        return;
    }
    struct Pila camino;
    construir(camino);
    struct NodoArbolBinarioBusqueda * actual = arbol.raiz;

    while (true) {
        apilar(camino, {actual});                              // guardar el camino
        if (elemento.numero < actual->elemento.numero) {
            if (esNodoVacio(actual->izquierda)) {
                plantarNodoArbolBinario(actual->izquierda, nullptr, elemento, nullptr);
                break;
            }
            actual = actual->izquierda;
        } else if (elemento.numero > actual->elemento.numero) {
            if (esNodoVacio(actual->derecha)) {
                plantarNodoArbolBinario(actual->derecha, nullptr, elemento, nullptr);
                break;
            }
            actual = actual->derecha;
        } else {
            cout << "El elemento " << elemento.numero << " ya se encuentra en el arbol" << endl;
            destruir(camino);
            return;
        }
    }
    rebalancearCamino(arbol, camino);
}

/* ======================= ELIMINAR (ITERATIVO) ======================= */

/*
 * Estrategia:
 *   1. Bajar buscando el valor, apilando los ancestros (el camino).
 *   2. Si el nodo tiene 2 hijos: se apila el nodo y se baja al minimo del subarbol
 *      derecho (sucesor), apilando ese tramo tambien. Se copia el valor del sucesor
 *      al nodo y ahora el que se borra fisicamente es el sucesor (tiene 0 o 1 hijo).
 *   3. Se borra el nodo de 0 o 1 hijo enganchando su hijo a su padre (cima de la pila).
 *   4. Se rebalancea el camino desapilando de abajo hacia arriba.
 * Complejidad: O(log n).
 */
void eliminarIterativo(struct ArbolBinarioBusqueda & arbol, int valor) {
    struct Pila camino;
    construir(camino);
    struct NodoArbolBinarioBusqueda * actual = arbol.raiz;

    // 1. Buscar el nodo, apilando sus ancestros
    while (not esNodoVacio(actual) and actual->elemento.numero != valor) {
        apilar(camino, {actual});
        if (valor < actual->elemento.numero) actual = actual->izquierda;
        else actual = actual->derecha;
    }
    if (esNodoVacio(actual)) {
        cout << "El elemento " << valor << " no esta en el arbol" << endl;
        destruir(camino);
        return;
    }

    // 2. Dos hijos: buscar el sucesor y copiar su valor
    if (not esNodoVacio(actual->izquierda) and not esNodoVacio(actual->derecha)) {
        apilar(camino, {actual});
        struct NodoArbolBinarioBusqueda * sucesor = actual->derecha;
        while (not esNodoVacio(sucesor->izquierda)) {
            apilar(camino, {sucesor});
            sucesor = sucesor->izquierda;
        }
        actual->elemento = sucesor->elemento;
        actual = sucesor;                         // ahora se borra el sucesor
    }

    // 3. Borrar 'actual' (tiene 0 o 1 hijo) enganchando su hijo al padre
    struct NodoArbolBinarioBusqueda * hijo = esNodoVacio(actual->izquierda) ? actual->derecha : actual->izquierda;
    if (esPilaVacia(camino))
        arbol.raiz = hijo;                                     // se borro la raiz
    else {
        struct NodoArbolBinarioBusqueda * padre = cima(camino).nodo;
        if (padre->izquierda == actual) padre->izquierda = hijo;
        else padre->derecha = hijo;
    }
    delete actual;

    // 4. Rebalancear el camino
    rebalancearCamino(arbol, camino);
}

/* ======================= K-ESIMO MENOR Y MEDIANA (ITERATIVO) ======================= */

int kEsimoMenor(const struct ArbolBinarioBusqueda & arbol, int k) {
    if (k < 1 or k > sizeNodo(arbol.raiz)) {
        cout << "k fuera de rango" << endl;
        return -1;
    }
    struct NodoArbolBinarioBusqueda * actual = arbol.raiz;
    while (true) {
        int L = sizeNodo(actual->izquierda);
        if (k == L + 1) return actual->elemento.numero;
        if (k <= L) actual = actual->izquierda;
        else {
            k = k - L - 1;
            actual = actual->derecha;
        }
    }
}

double mediana(const struct ArbolBinarioBusqueda & arbol) {
    int n = sizeNodo(arbol.raiz);
    if (n % 2 == 1) return kEsimoMenor(arbol, (n + 1) / 2);
    return (kEsimoMenor(arbol, n / 2) + kEsimoMenor(arbol, n / 2 + 1)) / 2.0;
}

/* ======================= RECORRIDOS ITERATIVOS ======================= */

void recorrerPreOrdenIterativo(const struct ArbolBinarioBusqueda & arbol) {
    if (esNodoVacio(arbol.raiz)) return;
    struct Pila pila;
    construir(pila);
    apilar(pila, {arbol.raiz});
    while (not esPilaVacia(pila)) {
        struct NodoArbolBinarioBusqueda * nodo = desapilar(pila).nodo;
        cout << setw(5) << nodo->elemento.numero;
        if (not esNodoVacio(nodo->derecha)) apilar(pila, {nodo->derecha});
        if (not esNodoVacio(nodo->izquierda)) apilar(pila, {nodo->izquierda});
    }
}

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
}

/* Muestra cada nodo con su altura y factor de balance (preorden iterativo) */
void mostrarBalances(const struct ArbolBinarioBusqueda & arbol) {
    if (esNodoVacio(arbol.raiz)) return;
    struct Pila pila;
    construir(pila);
    apilar(pila, {arbol.raiz});
    while (not esPilaVacia(pila)) {
        struct NodoArbolBinarioBusqueda * nodo = desapilar(pila).nodo;
        cout << "  " << nodo->elemento.numero << " (altura=" << nodo->altura
             << ", fb=" << factorBalance(nodo) << ")" << endl;
        if (not esNodoVacio(nodo->derecha)) apilar(pila, {nodo->derecha});
        if (not esNodoVacio(nodo->izquierda)) apilar(pila, {nodo->izquierda});
    }
}

/* Libera todos los nodos sin recursion (postorden con pila no hace falta: basta cualquier recorrido) */
void destruirArbolIterativo(struct ArbolBinarioBusqueda & arbol) {
    if (esNodoVacio(arbol.raiz)) return;
    struct Pila pila;
    construir(pila);
    apilar(pila, {arbol.raiz});
    while (not esPilaVacia(pila)) {
        struct NodoArbolBinarioBusqueda * nodo = desapilar(pila).nodo;
        if (not esNodoVacio(nodo->izquierda)) apilar(pila, {nodo->izquierda});
        if (not esNodoVacio(nodo->derecha)) apilar(pila, {nodo->derecha});
        delete nodo;            // los hijos ya estan guardados en la pila
    }
    arbol.raiz = nullptr;
}

/* ======================= MAIN ======================= */

int main() {
    struct ArbolBinarioBusqueda arbol;
    construir(arbol);

    int valores[] = {10, 20, 30, 40, 50, 25};
    for (int v : valores) {
        cout << "Insertando " << v << endl;
        insertarIterativo(arbol, {v});
    }
    cout << endl << "Nodos (preorden) con altura y factor de balance:" << endl;
    mostrarBalances(arbol);
    cout << "PreOrden: ";  recorrerPreOrdenIterativo(arbol); cout << endl;   // 30 20 10 25 40 50
    cout << "EnOrden:  ";  recorrerEnOrdenIterativo(arbol);  cout << endl;

    cout << endl << "3er menor: " << kEsimoMenor(arbol, 3) << endl;           // 25
    cout << "Mediana: " << mediana(arbol) << endl;                          // 27.5

    cout << endl << "Eliminando 10" << endl;
    eliminarIterativo(arbol, 10);
    cout << "Eliminando 20" << endl;
    eliminarIterativo(arbol, 20);
    cout << endl << "Nodos (preorden) con altura y factor de balance:" << endl;
    mostrarBalances(arbol);
    cout << "PreOrden: ";  recorrerPreOrdenIterativo(arbol); cout << endl;

    destruirArbolIterativo(arbol);
    return 0;
}
