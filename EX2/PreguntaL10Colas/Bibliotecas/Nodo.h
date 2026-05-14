//
// Created by CompuCraft Lenovo i5 on 01/12/2025.
//

#ifndef NODO_H
#define NODO_H
#include "Categoria.h"
struct Nodo {
    struct Categoria categoria;
    struct Nodo *siguiente;
};
#endif //NODO_H
