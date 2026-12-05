/* EJERCICIO 2
   Tenemos: un arreglo de 0 y 1, con todos los 1 primero y luego los 0.
   Hallar:  la cantidad de ceros.
   Ejemplos: {1,1,1,0,0,0,0} -> 4    {1,1,1,1,1} -> 0 */
#include <iostream>
using namespace std;

// Divide y venceras: posicion del primer 0, O(log n)
int primerCero(int a[], int ini, int fin) {
    // Paso 1: rango vacio, el primer 0 va en ini (n si no hay ceros)
    if (ini > fin) return ini;
    // Paso 2: dividir
    int med = (ini + fin) / 2;
    // Paso 3: si hay un 1, el primer 0 esta a la derecha
    if (a[med] == 1) return primerCero(a, med + 1, fin);
    // Paso 4: si hay un 0, buscar a la izquierda
    return primerCero(a, ini, med - 1);
}

int main() {
    int a[] = {1,1,1,0,0,0,0};
    int b[] = {1,1,1,1,1};
    cout << "Cantidad de ceros: " << 7 - primerCero(a, 0, 6) << endl;
    cout << "Cantidad de ceros: " << 5 - primerCero(b, 0, 4) << endl;
    return 0;
}
