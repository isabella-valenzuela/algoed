/* EJERCICIO 1
   Tenemos: un arreglo ordenado donde todos los elementos aparecen dos veces,
            menos uno que aparece una sola vez.
   Hallar:  ese elemento, en O(log n).
   Ejemplo: {1,1,3,3,4,5,5,7,7,8,8} -> 4 */
#include <iostream>
using namespace std;

// Divide y venceras (busqueda binaria)
int unico(int a[], int ini, int fin) {
    // Paso 1: caso base, queda un solo elemento
    if (ini == fin) return a[ini];
    // Paso 2: tomar el medio en una posicion par
    int med = (ini + fin) / 2;
    if (med % 2 == 1) med--;
    // Paso 3: si la pareja esta completa, el unico esta a la derecha
    if (a[med] == a[med + 1]) return unico(a, med + 2, fin);
    // Paso 4: si no, esta a la izquierda (incluyendo med)
    return unico(a, ini, med);
}

int main() {
    int a[] = {1,1,3,3,4,5,5,7,7,8,8};
    int n = sizeof(a) / sizeof(a[0]);
    cout << "Elemento unico: " << unico(a, 0, n - 1) << endl;
    return 0;
}
