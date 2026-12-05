#include <iostream>
using namespace std;
void Merge(int A[], int posicion_inicial, int posicion_medio, int posicion_final) {
    int i, p, q;
    int longitud1, longitud2;

    longitud1 = posicion_medio - posicion_inicial + 1;//subarreglo de la izquierda
    longitud2 = posicion_final - posicion_medio;//subarreglo de la derecha

    int P[longitud1+1];
    int Q[longitud2+1];

    //Agregamos un elemento muy grande a ambos arreglos auxiliares
    P[longitud1]=999999;
    Q[longitud2]=999999;

    //Copiamos los 2 subarreglos en P[] y Q[]
    for (i=posicion_inicial; i<=posicion_medio; i++)
        P[i-posicion_inicial] = A[i];//OJO con los índices de P[] y A[]
    for (i=posicion_medio+1; i<=posicion_final; i++)
        Q[i-(posicion_medio+1)] = A[i];//OJO con los índices de Q[] y A[]
    //Hasta aquí tenemos los 2 arreglos P[] y Q[] con los valores de los subarreglos de A[]

    //Comenzamos a hacer la mezcla,
    //CONSIDERANDO que las primeras posiciones tienen al menor de cada arreglo
    p=q=0;
    for (i=posicion_inicial;i<=posicion_final; i++)
        if (P[p]>Q[q])//Tomamos "el menor de los menores" de ambos arreglos
            //Añadimos "el menor de los menores" a A[] y aumentamos el índice del arreglo de donde viene ese "el menor de los menores"
            A[i]=Q[q++];
        else
            //Añadimos "el menor de los menores" a A[] y aumentamos el índice del arreglo de donde viene ese "el menor de los menores"
            A[i]=P[p++];
}
void MergeSort(int A[], int posicion_inicial, int posicion_final) {
    //CASO BASE
    if (posicion_inicial==posicion_final)//es un subarreglo de un sólo elemento, ya está ordenado
        return;
    //PARTE RECURSIVA
    int posicion_medio = (posicion_inicial+posicion_final)/2;
    MergeSort(A, posicion_inicial, posicion_medio);
    MergeSort(A, posicion_medio+1, posicion_final);
    //Hasta aquí los 2 subarreglos se encuentran ordenados
    //Procedemos a ordenar todo el arreglo
    Merge(A, posicion_inicial, posicion_medio, posicion_final);
}

int main() {
    int A[]={11,4,7,1,12,6,3,2,9};
    int n=9, i;
    //Mostramos el arreglo inicial
    for (i=0; i<n; i++)
        cout << A[i] << " ";
    cout << endl;

    MergeSort(A, 0, n-1);

    //Mostramos el arreglo Final
    for (i=0; i<n; i++)
        cout << A[i] << " ";
    cout << endl;
    return 0;
}