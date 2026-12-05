//Fecha:  sábado 06 Setiembre 2025 
//Autor: Ana Roncal 
//Modificado: el elemento guarda un puntero a un nodo del ABB (para el recorrido por amplitud)

#ifndef COLA_ELEMENTOCOLA_H
#define COLA_ELEMENTOCOLA_H
struct NodoArbolBinarioBusqueda;   // declaracion adelantada: basta para tener un puntero
struct ElementoCola {
    struct NodoArbolBinarioBusqueda * nodo;
};
#endif //COLA_ELEMENTOCOLA_H
