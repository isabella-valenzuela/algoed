#include <iostream>
using namespace std;

int main() {
    int arreglo[8][2]= {{50, 4}, {60, -1}, {70, 3}, {80, -2},
                        {10, -4}, {20, 5}, {30, 1}, {40, -2}};

    int posBuscar = 999;
    int sumaMax = 0;
    int n = 8;

    void calcularSumaMax(arreglo, posBuscar, sumaMax,n);

    return 0;
}
