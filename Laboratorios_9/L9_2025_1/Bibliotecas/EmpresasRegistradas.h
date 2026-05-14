//
// Created by CompuCraft Lenovo i5 on 15/11/2025.
//

#ifndef EMPRESASREGISTRADAS_H
#define EMPRESASREGISTRADAS_H
#include "InfraccionCometida.h"
struct EmpresasRegistradas {
    int dni;
    char *nombre;
    char *distrito;
    char *placas;
    int numPlacas;
    struct InfracionCometida *infraccion;
    int cantidadDeInfracciones;
    double totalPagado;
    double totalAdeudado;
};
#endif //EMPRESASREGISTRADAS_H
