//
// Created by CompuCraft Lenovo i5 on 09/11/2025.
//

#ifndef ALUMNO_H
#define ALUMNO_H
#include "Facultad.h"

struct Alumno {
    int codigo;
    char Nombre[60];
    int numeroDeCursos;
    double sumaPonderada;
    double numeroDeCreditos;
    double promedioPonderado;
    struct Facultad facultad;
};
#endif //ALUMNO_H
