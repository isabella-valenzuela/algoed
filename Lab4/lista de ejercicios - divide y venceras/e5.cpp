/* EJERCICIO 5
   Tenemos: un arreglo que primero crece y luego decrece.
   Hallar:  el valor maximo.
   Ejemplo: {8,10,20,80,100,200,400,500,3,2,1} -> 500 */
#include <iostream>
using namespace std;

// Divide y venceras (busqueda binaria), O(log n)
// Se asume crecimiento y decrecimiento estrictos
int maximo(int a[], int ini, int fin) {
    // Paso 1: caso base
    if (ini == fin) return a[ini];
    // Paso 2: dividir
    int med = (ini + fin) / 2;
    // Paso 3: si todavia sube, el maximo esta a la derecha
    if (a[med] < a[med + 1]) return maximo(a, med + 1, fin);
    // Paso 4: si ya baja, esta a la izquierda (incluyendo med)
    return maximo(a, ini, med);
}

int main() {
    int a[] = {8,10,20,80,100,200,400,500,3,2,1};
    cout << "Maximo: " << maximo(a, 0, 10) << endl;
    return 0;
}
