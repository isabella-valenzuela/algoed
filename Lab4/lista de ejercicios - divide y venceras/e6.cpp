/* EJERCICIO 6
   Tenemos: un arreglo de enteros.
   Hallar:  el numero de inversiones, es decir, pares (i,j)
            con i < j y A[i] > A[j].
   Ejemplo propio: {2,4,1,3,5} -> 3 : (2,1), (4,1), (4,3) */
#include <iostream>
using namespace std;

// Une dos mitades ordenadas y cuenta las inversiones cruzadas
long long mezclar(int a[], int ini, int med, int fin) {
    int *aux = new int[fin - ini + 1];
    int i = ini, j = med + 1, k = 0;
    long long inv = 0;
    while (i <= med && j <= fin) {
        if (a[i] <= a[j]) aux[k++] = a[i++];
        else {
            // a[j] es menor que todo lo que queda en la izquierda
            inv += med - i + 1;
            aux[k++] = a[j++];
        }
    }
    while (i <= med) aux[k++] = a[i++];
    while (j <= fin) aux[k++] = a[j++];
    for (int p = 0; p < k; p++) a[ini + p] = aux[p];
    delete[] aux;
    return inv;
}

// Divide y venceras (mergesort), O(n log n). Ordena el arreglo
long long contar(int a[], int ini, int fin) {
    // Paso 1: caso base
    if (ini >= fin) return 0;
    // Paso 2: dividir
    int med = (ini + fin) / 2;
    // Paso 3: contar en cada mitad
    long long total = contar(a, ini, med);
    total += contar(a, med + 1, fin);
    // Paso 4: sumar las inversiones entre mitades
    return total + mezclar(a, ini, med, fin);
}

int main() {
    int a[] = {2,4,1,3,5};
    cout << "Inversiones: " << contar(a, 0, 4) << endl;
    return 0;
}
