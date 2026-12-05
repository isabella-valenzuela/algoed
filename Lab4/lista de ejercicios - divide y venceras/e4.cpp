/* EJERCICIO 4
   Tenemos: un arreglo con numeros positivos y negativos.
   Hallar:  la suma maxima de elementos contiguos.
   Ejemplo: {-2,-5,6,-2,-3,1,5,-6} -> 7 */
#include <iostream>
#include <climits>
using namespace std;

int mayor(int a, int b) {
    if (a > b) return a;
    return b;
}

// Mejor suma que cruza el centro
int cruzada(int a[], int ini, int med, int fin) {
    int suma = 0, izq = INT_MIN, der = INT_MIN;
    for (int i = med; i >= ini; i--) {
        suma += a[i];
        izq = mayor(izq, suma);
    }
    suma = 0;
    for (int i = med + 1; i <= fin; i++) {
        suma += a[i];
        der = mayor(der, suma);
    }
    return izq + der;
}

// Divide y venceras, O(n log n)
int maxSuma(int a[], int ini, int fin) {
    // Paso 1: caso base
    if (ini == fin) return a[ini];
    // Paso 2: dividir
    int med = (ini + fin) / 2;
    // Paso 3: resolver izquierda y derecha
    int i = maxSuma(a, ini, med);
    int d = maxSuma(a, med + 1, fin);
    // Paso 4: combinar con la suma cruzada
    return mayor(mayor(i, d), cruzada(a, ini, med, fin));
}

int main() {
    int a[] = {-2,-5,6,-2,-3,1,5,-6};
    cout << "Suma maxima: " << maxSuma(a, 0, 7) << endl;
    return 0;
}
