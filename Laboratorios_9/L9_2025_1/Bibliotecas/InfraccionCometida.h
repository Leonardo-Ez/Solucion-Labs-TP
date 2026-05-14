//
// Created by CompuCraft Lenovo i5 on 15/11/2025.
//

#ifndef INFRACCIONCOMETIDA_H
#define INFRACCIONCOMETIDA_H
#include "Fecha.h"
struct InfracionCometida {
    struct Fecha fechaDeInfraccion;
    char *placa;
    char *codigoDeLaInfraccion;
    double multa;
    char *descripcion;
    bool multaPagada;
    struct Fecha fechaDePago;
};
#endif //INFRACCIONCOMETIDA_H
