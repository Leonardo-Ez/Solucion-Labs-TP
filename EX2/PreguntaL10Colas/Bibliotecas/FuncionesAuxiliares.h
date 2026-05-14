//
// Created by CompuCraft Lenovo i5 on 01/12/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H
//funciones principales:
void InicializarPila(struct Pila &pila);
void LeerDatosArchivoCategorias(const char *NombArch,
        struct Pila &pila);
void VerificarLectua(const char *NombArch,
        struct Pila pila,int numReporte);
void LeerDatosArchivoReproducciones(const char *NombArch,
        struct Pila &pila);
//funciones secundarias:
void ImprimirNvecesCar(ofstream &reporte,char car,int size);
void InsertarPila(struct Pila &pila,struct Categoria nuevaCategoria);
char *LeerCadenaExacta(ifstream &arch,char delimitador);
#endif //FUNCIONESAUXILIARES_H
