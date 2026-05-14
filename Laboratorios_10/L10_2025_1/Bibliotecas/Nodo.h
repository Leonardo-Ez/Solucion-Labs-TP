//
// Created by CompuCraft Lenovo i5 on 12/11/2025.
//

#ifndef NODO_H
#define NODO_H

#include "Cuenta.h"

struct Nodo {
    struct Cuenta cuenta;
    struct Nodo *siguiente;
};


#endif //NODO_H
