/*
 * SUBARREGLO DE SUMA MAXIMA con Divide y Venceras O(n log n)
 * Parte 1: version basica (BuscaMayorSuma de Paideia).
 * Parte 2: Examen 2025-2 P2: arreglo ROTADO de {id, riesgo}. Primero se encuentra
 *          donde empieza el orden original (O(log n)) y luego la suma maxima sobre
 *          el arreglo "desrotado" (O(n log n)), sin copiarlo: se accede con indice circular.
 */
#include <iostream>
#include <climits>
using namespace std;

int maximo3(int a, int b, int c) {
    int m = a;
    if (b > m) m = b;
    if (c > m) m = c;
    return m;
}

/* ======================= PARTE 1: BASICA ======================= */

/*
 * Mejor suma que CRUZA el medio: la mejor que termina en med (yendo a la izquierda)
 * mas la mejor que empieza en med+1 (yendo a la derecha). Se inicia con INT_MIN
 * (no con 0) para que funcione si todos los valores son negativos. O(n).
 */
int sumaCruzada(int A[], int ini, int med, int fin) {
    int suma = 0, mejorIzq = INT_MIN;
    for (int i = med; i >= ini; i--) {
        suma += A[i];
        if (suma > mejorIzq) mejorIzq = suma;
    }
    suma = 0;
    int mejorDer = INT_MIN;
    for (int i = med + 1; i <= fin; i++) {
        suma += A[i];
        if (suma > mejorDer) mejorDer = suma;
    }
    return mejorIzq + mejorDer;
}

/*
 * Estrategia: Divide y venceras. La mejor suma esta toda en la izquierda, toda en la
 * derecha, o cruza el medio. Se devuelve el maximo de los tres.
 * Complejidad: T(n) = 2T(n/2) + O(n) => O(n log n).
 */
int sumaMaxima(int A[], int ini, int fin) {
    if (ini == fin) return A[ini];
    int med = (ini + fin) / 2;
    int izq = sumaMaxima(A, ini, med);
    int der = sumaMaxima(A, med + 1, fin);
    int cruzada = sumaCruzada(A, ini, med, fin);
    return maximo3(izq, der, cruzada);
}

/* ======================= PARTE 2: EXAMEN 2025-2 (ROTADO) ======================= */

/*
 * Posicion del menor id (donde empieza el orden original), DyV O(log n).
 * Si A[med] < A[fin], la parte med..fin esta ordenada y el minimo esta en ini..med.
 * Si no, la rotacion (el "salto") esta a la derecha de med.
 */
int inicioOriginal(int A[][2], int ini, int fin) {
    if (ini == fin) return ini;
    int med = (ini + fin) / 2;
    if (A[med][0] < A[fin][0]) return inicioOriginal(A, ini, med);
    else return inicioOriginal(A, med + 1, fin);
}

/* El elemento i del arreglo desrotado esta en (inicio + i) % n del arreglo rotado */
int riesgo(int A[][2], int n, int inicio, int i) {
    return A[(inicio + i) % n][1];
}

int sumaCruzadaRotado(int A[][2], int n, int inicio, int ini, int med, int fin) {
    int suma = 0, mejorIzq = INT_MIN;
    for (int i = med; i >= ini; i--) {
        suma += riesgo(A, n, inicio, i);
        if (suma > mejorIzq) mejorIzq = suma;
    }
    suma = 0;
    int mejorDer = INT_MIN;
    for (int i = med + 1; i <= fin; i++) {
        suma += riesgo(A, n, inicio, i);
        if (suma > mejorDer) mejorDer = suma;
    }
    return mejorIzq + mejorDer;
}

int sumaMaximaRotado(int A[][2], int n, int inicio, int ini, int fin) {
    if (ini == fin) return riesgo(A, n, inicio, ini);
    int med = (ini + fin) / 2;
    int izq = sumaMaximaRotado(A, n, inicio, ini, med);
    int der = sumaMaximaRotado(A, n, inicio, med + 1, fin);
    int cruzada = sumaCruzadaRotado(A, n, inicio, ini, med, fin);
    return maximo3(izq, der, cruzada);
}

void resolverRotado(int A[][2], int n) {
    int inicio = inicioOriginal(A, 0, n - 1);
    cout << "Posicion inicial original: " << inicio << endl;
    cout << "Maxima acumulacion de riesgo en un intervalo continuo: "
         << sumaMaximaRotado(A, n, inicio, 0, n - 1) << endl;
}

int main() {
    int A[] = {-2, -5, 6, -2, -3, 1, 5, -6};
    cout << "Suma maxima (basica): " << sumaMaxima(A, 0, 7) << endl << endl;   // 7

    int c1[][2] = {{50, 4}, {60, -1}, {70, 3}, {80, -2}, {10, -4}, {20, 5}, {30, 1}, {40, -2}};
    int c2[][2] = {{80, -4}, {90, -2}, {10, 1}, {20, -3}, {30, 6}, {40, -8}, {50, 5}, {60, 2}, {70, -1}};
    int c3[][2] = {{40, 6}, {50, -4}, {60, -9}, {70, 0}, {80, 7}, {90, -1}, {100, 4}, {10, -3}, {20, 1}, {30, 4}};
    resolverRotado(c1, 8);  cout << endl;    // 4 y 10
    resolverRotado(c2, 9);  cout << endl;    // 2 y 7
    resolverRotado(c3, 10);                  // 7 y 11
    return 0;
}
