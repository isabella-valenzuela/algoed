/* EJERCICIO 3
   Tenemos: un arreglo ordenado y rotado en un punto desconocido,
            con elementos distintos.
   Hallar:  el elemento minimo.
   Ejemplo: {5,6,1,2,3,4} -> 1 */
#include <iostream>
using namespace std;

// Divide y venceras (busqueda binaria), O(log n)
int minimo(int a[], int ini, int fin) {
    // Paso 1: caso base
    if (ini == fin) return a[ini];
    // Paso 2: dividir
    int med = (ini + fin) / 2;
    // Paso 3: si el medio supera al final, el minimo esta a la derecha
    if (a[med] > a[fin]) return minimo(a, med + 1, fin);
    // Paso 4: si no, esta a la izquierda (incluyendo med)
    return minimo(a, ini, med);
}

int main() {
    int a[] = {5,6,1,2,3,4};
    cout << "Minimo: " << minimo(a, 0, 5) << endl;
    return 0;
}
