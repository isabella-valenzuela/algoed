#include <iostream>
using namespace std;

int comparar(int a[], int b[], int ini, int fin) {
    //a es el que tiene n+1 elementos y b es el que tiene n elementos asi que se analiza b
    if (ini>fin) return -1;
    if (ini == fin) return a[fin];
    int med = ((ini + fin) / 2 );
    bool cond1 = (b[med] == a[med]);
    cout << a[med] << " " << b[med] << endl;
    cout << a[med-1] << " " << b[med-1] << endl;
    bool cond2 = (b[med-1] == a[med-1]);
    cout << cond1 << " " << cond2 << endl;
    cout << "-----" << endl;

    if (cond1 and cond2) return comparar(a,b,med+1,fin);
    else {
        if ((not cond1) and cond2) return a[med];
        else return comparar(a,b,ini,med-1);
    }

}

void encontrarAbandono(int arr1[], int n1, int arr2[], int n2, int arr3[], int n3) {
    int abandono;
    if (n1>n2) {
        abandono = comparar(arr1, arr2, 0,n2);
        cout << "Paciente: " << abandono << endl;
        cout << "Abandono despues de Triaje" << endl;
    }else {
        abandono = comparar(arr2,arr3, 0 ,n3);
        cout << "Paciente: " << abandono << endl;
        cout << "Abandono despues de Consulta General" << endl;
    }
}

int main() {

    int atencionesTriaje[6]={101, 102, 103, 104, 105, 106};
    int atencionesGeneral[6]={101, 102, 103, 104, 105, 106};
    int atencionesEspecialista[5]={101, 102, 103, 105, 106};
    int n1 = sizeof(atencionesTriaje) / sizeof(atencionesTriaje[0]);
    int n2 = sizeof(atencionesGeneral) / sizeof(atencionesGeneral[0]);
    int n3 = sizeof(atencionesEspecialista) / sizeof(atencionesEspecialista[0]);
    encontrarAbandono(atencionesTriaje, n1, atencionesGeneral,n2,atencionesEspecialista,n3);

    return 0;
}
