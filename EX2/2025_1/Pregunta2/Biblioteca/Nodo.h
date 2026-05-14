//
// Created by CompuCraft Lenovo i5 on 26/11/2025.
//

#ifndef NODO_H
#define NODO_H
#include "Infraccion.h"
struct Nodo {
    struct Infraccion infraccion;
    struct Nodo *siguiente;
};
#endif //NODO_H
