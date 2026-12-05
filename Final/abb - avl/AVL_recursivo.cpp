/*
 * ARBOL AVL - VERSION RECURSIVA
 * Un AVL es un ABB que se mantiene balanceado: en cada nodo, la diferencia de
 * alturas entre el subarbol izquierdo y el derecho (factor de balance) es -1, 0 o 1.
 * Despues de insertar o eliminar, al "volver" de la recursion se revisa cada nodo
 * del camino y, si quedo desbalanceado (factor 2 o -2), se corrige con rotaciones.
 * Asi la altura siempre es O(log n) y buscar/insertar/eliminar cuestan O(log n).
 */
#include <iostream>
#include <iomanip>
using namespace std;

struct ElementoArbolBinarioBusqueda {
    int numero;
};

struct NodoArbolBinarioBusqueda {
    struct ElementoArbolBinarioBusqueda elemento;
    struct NodoArbolBinarioBusqueda * izquierda;
    struct NodoArbolBinarioBusqueda * derecha;
    int altura;     // altura del subarbol que empieza en este nodo (hoja = 1)
    int size;       // cantidad de nodos del subarbol (para k-esimo menor)
};

struct ArbolBinarioBusqueda {
    struct NodoArbolBinarioBusqueda * raiz;
};

/* ======================= FUNCIONES BASICAS ======================= */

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
    nuevo->altura = 1;      // un nodo nuevo es hoja
    nuevo->size = 1;
    nodo = nuevo;
}

/* Altura y size de un nodo vacio valen 0: asi no hay que preguntar por nullptr en todos lados */
int alturaNodo(const struct NodoArbolBinarioBusqueda * nodo) {
    return esNodoVacio(nodo) ? 0 : nodo->altura;
}

int sizeNodo(const struct NodoArbolBinarioBusqueda * nodo) {
    return esNodoVacio(nodo) ? 0 : nodo->size;
}

int maximo(int a, int b) {
    return a >= b ? a : b;
}

/* Recalcula altura y size de un nodo a partir de sus hijos (que ya deben estar correctos) */
void actualizar(struct NodoArbolBinarioBusqueda * nodo) {
    nodo->altura = 1 + maximo(alturaNodo(nodo->izquierda), alturaNodo(nodo->derecha));
    nodo->size = 1 + sizeNodo(nodo->izquierda) + sizeNodo(nodo->derecha);
}

/* Factor de balance = altura(izq) - altura(der).
 *   > 1  : cargado a la IZQUIERDA
 *   < -1 : cargado a la DERECHA  */
int factorBalance(const struct NodoArbolBinarioBusqueda * nodo) {
    return alturaNodo(nodo->izquierda) - alturaNodo(nodo->derecha);
}

/* ======================= ROTACIONES ======================= */

/*
 * Rotacion simple a la DERECHA sobre y (y esta cargado a la izquierda):
 *
 *         y                x
 *        / \              / \
 *       x   C    ==>     A   y
 *      / \                  / \
 *     A   B                B   C
 *
 * x sube, y baja a la derecha, y el subarbol B (mayor que x, menor que y) pasa a ser hijo izquierdo de y.
 */
struct NodoArbolBinarioBusqueda * rotarDerecha(struct NodoArbolBinarioBusqueda * y) {
    struct NodoArbolBinarioBusqueda * x = y->izquierda;
    struct NodoArbolBinarioBusqueda * B = x->derecha;
    x->derecha = y;
    y->izquierda = B;
    actualizar(y);      // primero y, porque ahora es hijo de x
    actualizar(x);
    return x;           // x es la nueva raiz de este subarbol
}

/*
 * Rotacion simple a la IZQUIERDA sobre x (x esta cargado a la derecha):
 *
 *       x                    y
 *      / \                  / \
 *     A   y      ==>       x   C
 *        / \              / \
 *       B   C            A   B
 */
struct NodoArbolBinarioBusqueda * rotarIzquierda(struct NodoArbolBinarioBusqueda * x) {
    struct NodoArbolBinarioBusqueda * y = x->derecha;
    struct NodoArbolBinarioBusqueda * B = y->izquierda;
    y->izquierda = x;
    x->derecha = B;
    actualizar(x);
    actualizar(y);
    return y;
}

/*
 * Revisa un nodo y lo balancea si hace falta. Devuelve la nueva raiz del subarbol.
 * Los 4 casos:
 *   LL: cargado a la izquierda y el hijo izquierdo tambien  -> rotar derecha
 *   LR: cargado a la izquierda pero el hijo izquierdo a la derecha -> rotar izq el hijo, luego derecha
 *   RR: cargado a la derecha y el hijo derecho tambien      -> rotar izquierda
 *   RL: cargado a la derecha pero el hijo derecho a la izquierda -> rotar der el hijo, luego izquierda
 */
struct NodoArbolBinarioBusqueda * balancear(struct NodoArbolBinarioBusqueda * nodo) {
    actualizar(nodo);
    int fb = factorBalance(nodo);

    if (fb > 1) {                                              // cargado a la IZQUIERDA
        if (factorBalance(nodo->izquierda) < 0) {              // caso LR
            cout << "  Rotacion doble izquierda-derecha en " << nodo->elemento.numero << endl;
            nodo->izquierda = rotarIzquierda(nodo->izquierda);
        } else
            cout << "  Rotacion simple a la derecha en " << nodo->elemento.numero << endl;  // caso LL
        return rotarDerecha(nodo);
    }
    if (fb < -1) {                                             // cargado a la DERECHA
        if (factorBalance(nodo->derecha) > 0) {                // caso RL
            cout << "  Rotacion doble derecha-izquierda en " << nodo->elemento.numero << endl;
            nodo->derecha = rotarDerecha(nodo->derecha);
        } else
            cout << "  Rotacion simple a la izquierda en " << nodo->elemento.numero << endl; // caso RR
        return rotarIzquierda(nodo);
    }
    return nodo;                                               // ya estaba balanceado
}

/* ======================= INSERTAR (RECURSIVO) ======================= */

/*
 * Estrategia: insercion normal de ABB (recursiva). Al volver de cada llamada,
 * se balancea el nodo actual: asi se revisan todos los nodos del camino, de abajo hacia arriba.
 * Complejidad: O(log n).
 */
void insertarRecursivo(struct NodoArbolBinarioBusqueda *& nodo, const struct ElementoArbolBinarioBusqueda & elemento) {
    if (esNodoVacio(nodo)) {
        plantarNodoArbolBinario(nodo, nullptr, elemento, nullptr);
        return;
    }
    if (elemento.numero < nodo->elemento.numero)
        insertarRecursivo(nodo->izquierda, elemento);
    else if (elemento.numero > nodo->elemento.numero)
        insertarRecursivo(nodo->derecha, elemento);
    else {
        cout << "El elemento " << elemento.numero << " ya se encuentra en el arbol" << endl;
        return;
    }
    nodo = balancear(nodo);       // LO UNICO NUEVO respecto al ABB normal
}

void insertar(struct ArbolBinarioBusqueda & arbol, const struct ElementoArbolBinarioBusqueda & elemento) {
    insertarRecursivo(arbol.raiz, elemento);
}

/* ======================= ELIMINAR (RECURSIVO) ======================= */

struct NodoArbolBinarioBusqueda * minimoArbol(struct NodoArbolBinarioBusqueda * nodo) {
    if (esNodoVacio(nodo->izquierda)) return nodo;
    return minimoArbol(nodo->izquierda);
}

/*
 * Estrategia: eliminacion normal de ABB (recursiva):
 *   - 0 o 1 hijo: el nodo se reemplaza por su hijo (o nullptr).
 *   - 2 hijos: se copia el minimo del subarbol derecho (sucesor) y se elimina ese minimo.
 * Al volver de la recursion se balancea cada nodo del camino.
 * Complejidad: O(log n).
 */
void eliminarRecursivo(struct NodoArbolBinarioBusqueda *& nodo, int valor) {
    if (esNodoVacio(nodo)) {
        cout << "El elemento " << valor << " no esta en el arbol" << endl;
        return;
    }
    if (valor < nodo->elemento.numero)
        eliminarRecursivo(nodo->izquierda, valor);
    else if (valor > nodo->elemento.numero)
        eliminarRecursivo(nodo->derecha, valor);
    else {
        if (esNodoVacio(nodo->izquierda) or esNodoVacio(nodo->derecha)) {    // 0 o 1 hijo
            struct NodoArbolBinarioBusqueda * hijo = esNodoVacio(nodo->izquierda) ? nodo->derecha : nodo->izquierda;
            delete nodo;
            nodo = hijo;                       // el padre queda apuntando al hijo (o a nullptr)
            if (esNodoVacio(nodo)) return;     // era hoja: no hay nada que balancear aqui
        } else {                                                              // 2 hijos
            struct NodoArbolBinarioBusqueda * sucesor = minimoArbol(nodo->derecha);
            nodo->elemento = sucesor->elemento;
            eliminarRecursivo(nodo->derecha, sucesor->elemento.numero);
        }
    }
    nodo = balancear(nodo);
}

void eliminar(struct ArbolBinarioBusqueda & arbol, int valor) {
    eliminarRecursivo(arbol.raiz, valor);
}

/* ======================= K-ESIMO MENOR Y MEDIANA ======================= */

/*
 * Usa el campo size. Sea L = size(izquierda):
 *   k == L + 1 -> es este nodo
 *   k <= L     -> esta en el subarbol izquierdo
 *   k >  L + 1 -> esta en el derecho, y ahi es el (k - L - 1)-esimo
 * Complejidad: O(log n), baja un solo camino.
 */
int kEsimoMenorRecursivo(struct NodoArbolBinarioBusqueda * nodo, int k) {
    int L = sizeNodo(nodo->izquierda);
    if (k == L + 1) return nodo->elemento.numero;
    if (k <= L) return kEsimoMenorRecursivo(nodo->izquierda, k);
    return kEsimoMenorRecursivo(nodo->derecha, k - L - 1);
}

int kEsimoMenor(const struct ArbolBinarioBusqueda & arbol, int k) {
    if (k < 1 or k > sizeNodo(arbol.raiz)) {
        cout << "k fuera de rango" << endl;
        return -1;
    }
    return kEsimoMenorRecursivo(arbol.raiz, k);
}

double mediana(const struct ArbolBinarioBusqueda & arbol) {
    int n = sizeNodo(arbol.raiz);
    if (n % 2 == 1) return kEsimoMenor(arbol, (n + 1) / 2);
    return (kEsimoMenor(arbol, n / 2) + kEsimoMenor(arbol, n / 2 + 1)) / 2.0;
}

/* ======================= RECORRIDOS E IMPRESION ======================= */

void recorrerPreOrdenRecursivo(struct NodoArbolBinarioBusqueda * nodo) {
    if (esNodoVacio(nodo)) return;
    cout << setw(5) << nodo->elemento.numero;
    recorrerPreOrdenRecursivo(nodo->izquierda);
    recorrerPreOrdenRecursivo(nodo->derecha);
}

void recorrerEnOrdenRecursivo(struct NodoArbolBinarioBusqueda * nodo) {
    if (esNodoVacio(nodo)) return;
    recorrerEnOrdenRecursivo(nodo->izquierda);
    cout << setw(5) << nodo->elemento.numero;
    recorrerEnOrdenRecursivo(nodo->derecha);
}

/* Dibuja el arbol "acostado" (la raiz a la izquierda, la derecha arriba) con [altura] */
void imprimirArbol(struct NodoArbolBinarioBusqueda * nodo, int nivel) {
    if (esNodoVacio(nodo)) return;
    imprimirArbol(nodo->derecha, nivel + 1);
    cout << setw(6 * nivel) << "" << nodo->elemento.numero << "[" << nodo->altura << "]" << endl;
    imprimirArbol(nodo->izquierda, nivel + 1);
}

void destruirRecursivo(struct NodoArbolBinarioBusqueda * nodo) {
    if (esNodoVacio(nodo)) return;
    destruirRecursivo(nodo->izquierda);
    destruirRecursivo(nodo->derecha);
    delete nodo;
}

/* ======================= MAIN ======================= */

int main() {
    struct ArbolBinarioBusqueda arbol;
    construir(arbol);

    // Si fuera un ABB normal, insertar 10,20,30,40,50 en orden haria una "lista" de altura 5.
    int valores[] = {10, 20, 30, 40, 50, 25};
    for (int v : valores) {
        cout << "Insertando " << v << endl;
        insertar(arbol, {v});
    }
    cout << endl << "Arbol (acostado, [altura]):" << endl;
    imprimirArbol(arbol.raiz, 0);
    cout << "PreOrden: ";  recorrerPreOrdenRecursivo(arbol.raiz); cout << endl;   // 30 20 10 25 40 50
    cout << "EnOrden:  ";  recorrerEnOrdenRecursivo(arbol.raiz);  cout << endl;

    cout << endl << "3er menor: " << kEsimoMenor(arbol, 3) << endl;          // 25
    cout << "Mediana: " << mediana(arbol) << endl;                         // (25+30)/2 = 27.5

    cout << endl << "Eliminando 10" << endl;
    eliminar(arbol, 10);
    cout << "Eliminando 20" << endl;
    eliminar(arbol, 20);
    cout << endl << "Arbol (acostado, [altura]):" << endl;
    imprimirArbol(arbol.raiz, 0);
    cout << "PreOrden: ";  recorrerPreOrdenRecursivo(arbol.raiz); cout << endl;

    destruirRecursivo(arbol.raiz);
    return 0;
}
