//Fecha:  sábado 06 Setiembre 2025 
//Autor: Ana Roncal 
//Modificado: el elemento guarda un puntero a un nodo del ABB (para los recorridos iterativos)

#ifndef PILA_ELEMENTOPILA_H
#define PILA_ELEMENTOPILA_H
struct NodoArbolBinarioBusqueda;   // declaracion adelantada: basta para tener un puntero
struct ElementoPila {
    struct NodoArbolBinarioBusqueda * nodo;
};
#endif //PILA_ELEMENTOPILA_H
