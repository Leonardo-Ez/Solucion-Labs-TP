//
// Created by CompuCraft Lenovo i5 on 12/11/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H

//funciones Principales
void LeerDatosArchivoCuentas(const char *NombArch,
        struct Nodo *&pt);
void LeerDatosArchivoMovimiento(const char *NombArch,
        struct Nodo *&pt);
void LeerCuentas(ifstream &arch,struct Nodo *pt,int fecha);
void EmitirReporte(const char *NombArch,
       struct Nodo *cabeza);
void EliminarSaldosFinalesPositivos(struct Nodo *&cabeza);
//funciones Secundarias
void ImprimirNVecesCar(ofstream &reporte,char car,int size);
void ImprimirFecha(ofstream &reporte,int fecha);
struct Nodo *BusquedaCuenta(struct Nodo *pt,
        int cuentaComp,double movimiento);

int LeerFechaIncompleta(ifstream &arch,int dd);
void InsertarOrdenado(struct Nodo *&lista,struct Nodo *nuevo);
char *LeerCadenaExacta(ifstream &arch,char delimitador);
//funciones leer imorimir


#endif //FUNCIONESAUXILIARES_H
