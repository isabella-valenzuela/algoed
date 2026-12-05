/*
 * CONTEO DE INVERSIONES con Divide y Venceras O(n log n)
 * (Examen 2025-1 P4 "pares anomalos" y Examen 2026-1 P3 "alertas")
 * Inversion: par (i, j) con i < j y A[i] > A[j].
 */
#include <iostream>
using namespace std;

/*
 * Mezcla A[ini..med] y A[med+1..fin] (ya ordenadas) y cuenta las inversiones CRUZADAS.
 * Cuando sale Q[q] (mitad derecha) porque es menor que P[p], Q[q] es menor que todos
 * los que quedan en P (P esta ordenada): forma inversion con los longitud1 - p restantes.
 * Con "<=" en la comparacion, los iguales salen de P y NO cuentan como inversion.
 */
int mezclarYContar(int A[], int ini, int med, int fin) {
    int longitud1 = med - ini + 1;
    int longitud2 = fin - med;
    int P[longitud1 + 1], Q[longitud2 + 1];
    P[longitud1] = 999999;                 // centinelas
    Q[longitud2] = 999999;
    for (int i = 0; i < longitud1; i++) P[i] = A[ini + i];
    for (int i = 0; i < longitud2; i++) Q[i] = A[med + 1 + i];

    int p = 0, q = 0, inversiones = 0;
    for (int i = ini; i <= fin; i++) {
        if (P[p] <= Q[q])
            A[i] = P[p++];
        else {
            inversiones += longitud1 - p;  // Q[q] invierte con todos los que quedan en P
            A[i] = Q[q++];
        }
    }
    return inversiones;
}

/*
 * Estrategia: Divide y venceras (MergeSort).
 * inversiones(A) = inversiones(izq) + inversiones(der) + inversiones cruzadas (al mezclar).
 * Complejidad: T(n) = 2T(n/2) + O(n) => O(n log n).
 */
int contarInversiones(int A[], int ini, int fin) {
    if (ini >= fin) return 0;              // 0 o 1 elemento: no hay inversiones
    int med = (ini + fin) / 2;
    int izq = contarInversiones(A, ini, med);
    int der = contarInversiones(A, med + 1, fin);
    return izq + der + mezclarYContar(A, ini, med, fin);
}

int main() {
    int A1[] = {3, 1, 4, 2, 3, 1, 4, 2};     // 12
    int A2[] = {1, 2, 3, 4, 2, 1};           // 6
    int A3[] = {1, 2, 3, 4, 4};              // 0
    int A4[] = {4, 4, 3, 2, 1, 1};           // 13
    // Examen 2025-1: el enunciado dice 3, pero son 4 inversiones: (14,13) (14,11) (13,11) (12,11).
    // El enunciado olvido el par (12,11), dias 2 y 5. Ver explicacion en el chat.
    int P[]  = {10, 12, 14, 13, 11, 15};     // 4

    cout << "Cantidad de inversiones: " << contarInversiones(A1, 0, 7) << endl;
    cout << "Cantidad de inversiones: " << contarInversiones(A2, 0, 5) << endl;
    cout << "Cantidad de inversiones: " << contarInversiones(A3, 0, 4) << endl;
    cout << "Cantidad de inversiones: " << contarInversiones(A4, 0, 5) << endl;
    cout << "Existen " << contarInversiones(P, 0, 5) << " pares anomalos." << endl;
    return 0;
}
