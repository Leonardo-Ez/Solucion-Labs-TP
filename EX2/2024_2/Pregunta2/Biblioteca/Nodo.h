//
// Created by CompuCraft Lenovo i5 on 28/11/2025.
//

#ifndef NODO_H
#define NODO_H
#include "Palabra.h"
struct Nodo {
    struct Palabra dato;
    struct Nodo *siguiente;
};
#endif //NODO_H
