#include <iostream>
using namespace std;
#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/funcionesCola.h"

void asignarPrioridad(ElementoCola &elemento) {
    elemento.prioridad = (10-elemento.gravedad)*1000000 + elemento.edad * 10000 + elemento.horallegada;
}

void encolarConPrioridad(ElementoCola elemento, Cola &cola) {
    NodoCola *nuevo = new NodoCola();
    nuevo->elemento = elemento;
    asignarPrioridad(nuevo->elemento);
    nuevo->siguiente = nullptr;
    if (esColaVacia(cola)) {
        cola.inicio = nuevo;
        cola.fin = nuevo;
    }else {
        if (cola.inicio->elemento.prioridad > nuevo->elemento.prioridad) {
            nuevo->siguiente = cola.inicio;
            cola.inicio = nuevo;
        }else {
            NodoCola *anterior = cola.inicio;
            while (anterior->siguiente != nullptr and anterior->siguiente->elemento.prioridad <= nuevo->elemento.prioridad) {
                anterior = anterior->siguiente;
            }
            if( anterior->siguiente == nullptr) {
                cola.fin->siguiente = nuevo;
                cola.fin = nuevo;
            }
            else {
                nuevo->siguiente = anterior->siguiente;
                anterior->siguiente = nuevo;
            }
        }
    }
    cola.longitud++;
}

int main () {

    ElementoCola tickets[7]={{101,5,40, 800, 0},
{102,9,25, 801, 0},
{103,9,60, 810, 0},
{104,9,8, 811, 0},
{105,6,30, 820, 0},
{106,6,30, 821, 0},
{107,6,30, 822, 0}};

    Cola cola;
    construir(cola);

    for (int i=0; i<7; i++) {
        encolarConPrioridad(tickets[i], cola);
    }

    imprimir(cola);
    return 0;
}







// #include <iostream>
// using namespace std;
// #include "BibliotecaCola/Cola.h"
// #include "BibliotecaCola/funcionesCola.h"
//
//
//
// void encolarConPrioridad(ElementoCola &elemento, Cola &cola) {
//     //asigno prioridad
//     elemento.prioridad = (10-elemento.gravedad)*10000000 + elemento.edad *10000 +elemento.horallegada;
//
//     NodoCola *nuevo = new NodoCola{};
//     nuevo->elemento = elemento;
//     if (esColaVacia(cola)) {
//         cola.inicio = cola.fin = nuevo;                     // 1. cola vacia
//     } else if ( elemento.prioridad < cola.inicio->elemento.prioridad ) {
//         nuevo->siguiente = cola.inicio;                     // 2. va primero
//         cola.inicio = nuevo;
//     } else {
//         NodoCola *ant = cola.inicio;                        // 3. buscar su lugar
//         while (ant->siguiente != nullptr and ant->siguiente->elemento.prioridad <= elemento.prioridad )
//             ant = ant->siguiente;
//         nuevo->siguiente = ant->siguiente;                  // enganchar despues de ant
//         ant->siguiente = nuevo;
//         if (nuevo->siguiente == nullptr) cola.fin = nuevo;  // si quedo ultimo, es el fin
//     }
//     cola.longitud++;
//
// }
//
//
// int main() {
//     ElementoCola tickets[7]={{101,5,40, 800, 0},
// {102,9,25, 801, 0},
// {103,9,60, 810, 0},
// {104,9,8, 811, 0},
// {105,6,30, 820, 0},
// {106,6,30, 821, 0},
// {107,6,30, 822, 0}};
// Cola cola;
//     construir(cola);
//
// for (int i=0; i<7; i++) {
//     encolarConPrioridad(tickets[i], cola);
// }
//     imprimir(cola);
//     return 0;
// }
