/*
 * INVERTIR LOS PRIMEROS K ELEMENTOS DE UNA COLA (Examen 2025-2, P5)
 * Sin estructuras auxiliares (ni pila, ni otra cola, ni arreglos). Complejidad O(n).
 *
 * Ejemplo: cola [1, 2, 3, 4, 5], k = 3  ->  [3, 2, 1, 4, 5]
 */
#include <iostream>
using namespace std;

/* ======================= TAD COLA (estilo biblioteca del curso) ======================= */
struct ElementoCola { int codigo; };
struct NodoCola { struct ElementoCola elemento; struct NodoCola * siguiente; };
struct Cola { struct NodoCola * inicio; struct NodoCola * fin; int longitud; };

void construir(struct Cola & cola) { cola.inicio = nullptr; cola.fin = nullptr; cola.longitud = 0; }
bool esColaVacia(const struct Cola & cola) { return cola.inicio == nullptr; }
int longitud(const struct Cola & cola) { return cola.longitud; }

void encolar(struct Cola & cola, const struct ElementoCola & elemento) {
    struct NodoCola * nuevo = new NodoCola{};
    nuevo->elemento = elemento;
    if (esColaVacia(cola)) cola.inicio = cola.fin = nuevo;
    else { cola.fin->siguiente = nuevo; cola.fin = nuevo; }
    cola.longitud++;
}

struct ElementoCola desencolar(struct Cola & cola) {
    struct NodoCola * sale = cola.inicio;
    struct ElementoCola elemento = sale->elemento;
    cola.inicio = sale->siguiente;
    if (cola.inicio == nullptr) cola.fin = nullptr;
    cola.longitud--;
    delete sale;
    return elemento;
}

void imprimir(const struct Cola & cola) {
    cout << "[";
    for (struct NodoCola * p = cola.inicio; p != nullptr; p = p->siguiente) {
        cout << p->elemento.codigo;
        if (p->siguiente != nullptr) cout << ", ";
    }
    cout << "]" << endl;
}

/* ======================= SOLUCION ======================= */

/*
 * Paso 1 (recursivo): saca los primeros k y los vuelve a encolar al reves.
 * Cada llamada desencola UNO, deja que la recursion se encargue de los k-1 siguientes
 * y recien al volver lo encola. Asi el primero que salio es el ultimo que vuelve a entrar.
 * La pila de llamadas de la recursion hace de "pila" (no se usa ningun TAD extra).
 *   [1,2,3,4,5], k=3  ->  [4,5,3,2,1]
 */
void invertirRecursivo(struct Cola & cola, int k) {
    if (k == 0) return;                          // caso base: nada que invertir
    struct ElementoCola elemento = desencolar(cola);
    invertirRecursivo(cola, k - 1);              // invierte los k-1 siguientes
    encolar(cola, elemento);                     // el primero entra al final
}

/*
 * Estrategia:
 *   1. invertirRecursivo deja los k invertidos al FINAL de la cola: [4,5,3,2,1]
 *   2. Se rotan los n-k elementos que quedaron adelante (desencolar y encolar):
 *      [4,5,3,2,1] -> [5,3,2,1,4] -> [3,2,1,4,5]
 * Complejidad: k operaciones en el paso 1 + (n-k) en el paso 2 = O(n).
 */
void invertirPrimerosK(struct Cola & cola, int k) {
    int n = longitud(cola);
    if (k < 0 or k > n) {
        cout << "k fuera de rango" << endl;
        return;
    }
    invertirRecursivo(cola, k);
    for (int i = 0; i < n - k; i++)
        encolar(cola, desencolar(cola));
}

/* Bonus: invertir TODA la cola es el caso k = n (no hace falta rotar) */
void invertirCola(struct Cola & cola) {
    invertirRecursivo(cola, longitud(cola));
}

int main() {
    struct Cola cola;
    construir(cola);
    for (int i = 1; i <= 5; i++) encolar(cola, {i});

    cout << "Cola original:          "; imprimir(cola);
    invertirPrimerosK(cola, 3);
    cout << "Invertir primeros k=3:  "; imprimir(cola);     // [3, 2, 1, 4, 5]

    invertirCola(cola);
    cout << "Invertir toda la cola:  "; imprimir(cola);     // [5, 4, 1, 2, 3]
    return 0;
}
