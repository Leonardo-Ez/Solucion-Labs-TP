//
// Created by CompuCraft Lenovo i5 on 28/11/2025.
//

#ifndef ATENCION_H
#define ATENCION_H
#include "Comentario.h"
#include "Plato.h"
struct Atencion {
    int codigo;
    struct Plato platos_atendidos[20];
    int cantidad_platos;
    double total_venta;
    int hora;
    struct Comentario comentarios[20];
    int cantidad_comentarios;
};
#endif //ATENCION_H
