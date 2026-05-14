//
// Created by CompuCraft Lenovo i5 on 01/10/2025.
//

#ifndef SOLUCION_2025_1_FUNCIONESAUXILIARES_H
#define SOLUCION_2025_1_FUNCIONESAUXILIARES_H
//funciones principales
void ImprimirEncabezado(ofstream &reporte);
void ProcesarDatos(ofstream &reporte,ifstream &archCometidas,
    ifstream &archEmpresas,ifstream &archPlacas,ifstream &archTabla);
//funciones secundarias:
void LeerImprimirNombre(ofstream &reporte,ifstream &arch,char delimitador,
    int EspaciosBlanco,bool mayuscula);
void ProcesarPlaca(ofstream &reporte, ifstream &archCometidas,ifstream &archTabla,
    ifstream &archPlacas, int DNI,double &totalCompania,
    double &totalSinPago);
void ProcesarInfracciones(ofstream &reporte,ifstream &archCometidas,
    ifstream &archTabla,char letraPlaca,int numPlaca,bool pagado,
    double &totalCompania,double &totalSinPago);
void ImprimirResumenCompania(ofstream &reporte,double totalCompania,
    double totalSinPago);
void ImprimirEncabezadoPagado(ofstream &reporte,bool pagado);
int LeerFechaIncompleta(ifstream &archCometidas,int dd);
int ComprimirFecha(int dd,int mm,int aa);
int LeerFecha(ifstream &archCometidas);
int ProcesarPagado(ifstream &archCometidas);
void ImprimirDatos(ofstream &reporte,ifstream &archTabla,
    int fechaPago,int fecha,int numInfrac,char letrInfrac,
    double &sumaMultas,bool pagado,int i,bool imprimir);
void ImprimirFecha(ofstream &reporte,int fecha);
void ImprirmiGravedas(ofstream &reporte,char letrInfrac);
void BuscarImprimirInfraccion(ofstream &reporte,ifstream &archTabla,
    int numInfrac,char letraInfrac,double &Multa) ;
void ImprimirTipo(ofstream &reporte,char letraPlaca);
void ImprimirEncabezadoPlaca(ofstream &reporte, int j, int numPlaca, char letraPlaca);
void ImprimirEncabezadoCompania(ofstream &reporte,
    ifstream &archEmpresas, int i, int DNI);
int LeerPlaca(ifstream &archPlacas);
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto);
#endif //SOLUCION_2025_1_FUNCIONESAUXILIARES_H