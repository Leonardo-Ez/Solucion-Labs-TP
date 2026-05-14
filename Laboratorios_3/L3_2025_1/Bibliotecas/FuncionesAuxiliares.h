//
// Created by CompuCraft Lenovo i5 on 21/09/2025.
//

#ifndef L3_2025_1_FUNCIONESAUXILIARES_H
#define L3_2025_1_FUNCIONESAUXILIARES_H

//funciones Principales
void ImprimirEncabezadoReporte(ofstream &reporte);
void ProcesarImprimir(ofstream &reporte,ifstream &archEmpresas,
    ifstream &archTabla,ifstream &archInfrac);

//funciones Secundarias
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto);
void ImprimirEncabezadoCompania(ofstream &reporte,ifstream &archEmpresas,
    int DNI,int i);
void LeerImprimirTexto(ofstream &reporte,ifstream &archEmpresas,
    char delimitador,bool Mayuscula,int EspaciosBlanco);
void ProcesarImprimirInfracciones(ofstream &reporte,ifstream &archEmpresas,ifstream &archTabla,
    ifstream &archInfrac);
void LeerPlaca(ifstream &archEmpresas,int &placa,char &tipo);
void ProcesarVehiculo(ofstream &reporte,ifstream &archInfrac,ifstream &archTabla,int i,
    char tipo,int placa);
int LeerFechaIncompleta(ifstream &archInfrac,int dd);
int ComprimirFecha(int dd,int mm,int aa);
void LeerCodInfracc(ifstream &archInfrac,char &tipoInfrac,int &codInfrac);
void ImprimirEncabezadoInfracciones(ofstream &reporte,char tipo, int placa);
void ImprimirInfraccion(ofstream &reporte,ifstream &archTabla,int fechaInfraccion,
               char tipoInfrac,int codInfrac);
void ImprimirFecha(ofstream &reporte,int fechaInfraccion);
void ImprimirGravedad(ofstream &reporte,char tipoInfrac);
void buscarInfraccion(ofstream &reporte,ifstream &archTabla,
    int codInfrac,char tipoInfrac);

#endif //L3_2025_1_FUNCIONESAUXILIARES_H