//
// Created by CompuCraft Lenovo i5 on 10/11/2025.
//

#ifndef EMPRESASREGISTRADAS_H
#define EMPRESASREGISTRADAS_H
#include "Fecha.h"
struct EmpresasRegistradas {
    int dni;
    char *nombre;
    char *distrito;
    char *placas[10];
    int numPlacas;
    struct Fecha fechaDeInfraccion;
    struct Fecha fechaDePago;
    double totalDeMultas;
    double totalPagado;
    double totalAdeudado;
    int cantidadFaltas;
};

#endif //EMPRESASREGISTRADAS_H
