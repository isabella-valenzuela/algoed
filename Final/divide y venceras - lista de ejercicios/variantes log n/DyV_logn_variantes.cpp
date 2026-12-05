/*
 * VARIANTES DE DIVIDE Y VENCERAS O(log n) QUE YA SALIERON EN FINALES
 *   1. Buscar un valor en un arreglo ROTADO               (Examen 2025-1 P2)
 *   2. Primera y ultima ocurrencia de un valor             (Examen 2024-2 P1a)
 *   3. Primera posicion con D[i] < T SIN condiciones compuestas (Examen 2025-2 P1)
 * Todas: una sola llamada recursiva por nivel => T(n) = T(n/2) + O(1) => O(log n)
 */
#include <iostream>
using namespace std;

/* ======================= 1. BUSCAR EN ARREGLO ROTADO ======================= */
/*
 * Estrategia: en un arreglo rotado, al partir en med, AL MENOS UNA mitad esta ordenada.
 *   - Si A[ini] <= A[med], la mitad izquierda esta ordenada: si x cae en [A[ini], A[med])
 *     se busca ahi; si no, en la derecha.
 *   - Si no, la mitad derecha esta ordenada: si x cae en (A[med], A[fin]] se busca ahi;
 *     si no, en la izquierda.
 * Caso base: ini > fin (no esta) o A[med] == x (encontrado).
 */
int buscarRotado(int A[], int ini, int fin, int x) {
    if (ini > fin) return -1;
    int med = (ini + fin) / 2;
    if (A[med] == x) return med;
    if (A[ini] <= A[med]) {                                // izquierda ordenada
        if (A[ini] <= x and x < A[med]) return buscarRotado(A, ini, med - 1, x);
        return buscarRotado(A, med + 1, fin, x);
    } else {                                               // derecha ordenada
        if (A[med] < x and x <= A[fin]) return buscarRotado(A, med + 1, fin, x);
        return buscarRotado(A, ini, med - 1, x);
    }
}

/* ======================= 2. PRIMERA Y ULTIMA OCURRENCIA ======================= */
/*
 * Estrategia: busqueda binaria que NO se detiene al encontrar x.
 *   Primera: si A[med] >= x, la primera ocurrencia esta en med o a la izquierda -> (ini, med)
 *            si no, esta a la derecha -> (med+1, fin). Al final se verifica que A[ini] == x.
 *   Ultima:  si A[med] <= x, esta en med o a la derecha. Se usa med "redondeado hacia arriba"
 *            (ini + fin + 1) / 2 para no quedar en bucle infinito cuando ini + 1 == fin.
 */
int primeraOcurrencia(int A[], int ini, int fin, int x) {
    if (ini == fin) return (A[ini] == x) ? ini : -1;
    int med = (ini + fin) / 2;
    if (A[med] >= x) return primeraOcurrencia(A, ini, med, x);
    return primeraOcurrencia(A, med + 1, fin, x);
}

int ultimaOcurrencia(int A[], int ini, int fin, int x) {
    if (ini == fin) return (A[ini] == x) ? ini : -1;
    int med = (ini + fin + 1) / 2;                         // redondeo hacia arriba
    if (A[med] <= x) return ultimaOcurrencia(A, med, fin, x);
    return ultimaOcurrencia(A, ini, med - 1, x);
}

/* ======================= 3. PRIMERA POSICION CON D[i] < T (sin and/or) ======================= */
/*
 * D esta ordenado de forma DECRECIENTE. Se busca la primera posicion con D[i] < T.
 * Solo se usan proposiciones simples (D[i] < T), sin and ni or: los casos se anidan.
 *   Si D[med] < T, la primera esta en med o a la izquierda -> (ini, med)
 *   Si no, esta a la derecha -> (med+1, fin)
 * Caso base: un solo elemento; si cumple, es la respuesta; si no, no hay caries (-1).
 */
int primeraBajoUmbral(int D[], int ini, int fin, int T) {
    if (ini == fin) {
        if (D[ini] < T) return ini;
        return -1;
    }
    int med = (ini + fin) / 2;
    if (D[med] < T) return primeraBajoUmbral(D, ini, med, T);
    return primeraBajoUmbral(D, med + 1, fin, T);
}

int main() {
    // 1. Rotado (examen 2025-1, posicion contada desde 1)
    int R[] = {300, 350, 400, 450, 500, 550, 600, 650, 100, 145, 190, 235, 280};
    int buscados[] = {100, 150, 300};
    for (int x : buscados) {
        int p = buscarRotado(R, 0, 12, x);
        if (p == -1) cout << "Codigo de alerta " << x << " no encontrado." << endl;
        else cout << "Codigo de alerta " << x << " encontrado en la posicion " << p + 1 << endl;
    }

    // 2. Primera y ultima ocurrencia
    int C[] = {1, 2, 2, 3, 6, 6, 6, 6, 8};
    cout << endl << "Cantidad 6: primera=" << primeraOcurrencia(C, 0, 8, 6)
         << " ultima=" << ultimaOcurrencia(C, 0, 8, 6) << endl;          // 4 y 7
    cout << "Cantidad 3: primera=" << primeraOcurrencia(C, 0, 8, 3)
         << " ultima=" << ultimaOcurrencia(C, 0, 8, 3) << endl;          // 3 y 3
    cout << "Cantidad 5: primera=" << primeraOcurrencia(C, 0, 8, 5) << endl;   // -1

    // 3. Caries (examen 2025-2)
    int D[] = {98, 95, 93, 90, 72, 60, 55, 50};
    int umbrales[] = {80, 40};
    for (int T : umbrales) {
        int p = primeraBajoUmbral(D, 0, 7, T);
        cout << endl;
        if (p == -1) cout << "No se detecta caries clinica." << endl;
        else cout << "Primera zona con caries clinica detectada en la posicion " << p << endl
                  << "Densidad Registrada: " << D[p] << endl;
    }
    return 0;
}
