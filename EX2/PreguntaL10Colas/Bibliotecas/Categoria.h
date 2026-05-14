//
// Created by CompuCraft Lenovo i5 on 01/12/2025.
//

#ifndef CATEGORIA_H
#define CATEGORIA_H
struct Categoria {
    char *codigo;
    char *nombre;
    char *descripcion;
    char *canalConDuracionMaxima;
    int duracionMaxima;
    int duracionTotal;
    double arrDropOff[20];
    int cantidadDeReproducciones;
    double promedioDropOff;
};
#endif //CATEGORIA_H
