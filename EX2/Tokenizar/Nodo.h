//
// Created by CompuCraft Lenovo i5 on 01/12/2025.
//

#ifndef NODO_H
#define NODO_H
#include "Palabra.h"
struct Nodo {
    struct Palabra palabra;
    struct Nodo *siguiente;
};
#endif //NODO_H
