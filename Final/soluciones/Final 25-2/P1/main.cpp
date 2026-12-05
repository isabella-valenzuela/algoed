#include <iostream>
using namespace std;

int encontrarDiente(int arr[], int ini, int fin, int umbral) {
    if (ini > fin) return 777;
    int medio = (ini + fin) / 2;
    if (arr[medio] > umbral) return encontrarDiente(arr, medio+1, fin, umbral);
    else {
        if (arr[medio] < umbral){
            if (arr[medio-1] < umbral) {
                 return encontrarDiente(arr, ini, medio-1, umbral);
            }else {
                return arr[medio];
            }
        }else {
            return arr[medio+1];
        }
    }

}

int main() {
    int dientes[8]={98, 95, 93, 90, 72, 60, 55, 50};
    int n = 8;
    int umbral = 40;
    int diente;

    diente = encontrarDiente(dientes, 0, n-1, umbral);

    if (diente != 777) cout <<diente;
    else cout << "no hay"<<endl;


    return 0;
}
