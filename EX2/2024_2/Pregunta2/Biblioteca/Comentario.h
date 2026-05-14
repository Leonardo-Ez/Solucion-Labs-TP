//
// Created by CompuCraft Lenovo i5 on 28/11/2025.
//

#ifndef COMENTARIO_H
#define COMENTARIO_H
#include "Palabra.h"
struct Comentario {
    char texto[60];
    char pre_procesado[60];
    struct Palabra palabras[20];
    int cantidad_palabras;
    int polaridad_total;
};
#endif //COMENTARIO_H
