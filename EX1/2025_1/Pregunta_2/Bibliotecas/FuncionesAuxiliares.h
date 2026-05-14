//
// Created by CompuCraft Lenovo i5 on 02/10/2025.
//

#ifndef PREGUNTA_2_FUNCIONESAUXILIARES_H
#define PREGUNTA_2_FUNCIONESAUXILIARES_H
//funciones principales:

void LeerDatosArchivoTablaInfrac(int *numCodInfrac,char *letraCodInfrac,
    double *multaInfra,int &numInfrac);
void VerificarLecturaVariables(int *numCodInfrac,char *letraCodInfrac,
    double *multaInfra,int numInfrac);
void LeerDatosInfraccionesCometidas(int *numCodInfrac,char *letraCodInfrac,
    double *multaInfra,int numInfrac,int *numCodPlaca,char *letraPlaca,int &numPlacas,
    int *cantidadPagadas,double *totalPagadas,int *cantidadPendientes,
    double *totalPendientes,int *masAntigua,int *totalCantidad,
    double *multasTotales);
void OrdenarArreglos(int *numCodPlaca,char *letraPlaca,int numPlacas,
    int *cantidadPagadas,double *totalPagadas,int *cantidadPendientes,
    double *totalPendientes,int *masAntigua,int *totalCantidad,
    double *multasTotales);
void CambiarInt(int &cambio2,int &cambio1);
void CambiarChar(char &cambio2,char &cambio1);
void CambiarDouble(double &cambio2,double &cambio1);
void ImprimirReporte(int *numCodPlaca,char *letraPlaca,int numPlacas,
    int *cantidadPagadas,double *totalPagadas,int *cantidadPendientes,
    double *totalPendientes,int *masAntigua,int *totalCantidad,
    double *multasTotales);
//funciones secundarias:
void ImprimirFecha(ofstream &reporte,int fecha);
void ImprimirEncabezado(ofstream &reporte);
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto);
int leerFechaIncompleta(ifstream &arch,int dd);
int BusquedaInt(int *numCodPlaca,int numPlacas,int placa);
int ProcesarFechaAntigua(int masAntigua,int fecha);
int ComprimirFecha(int dd,int mm,int aa);
int LeerPlaca(ifstream &archTabla);
bool VerficarPagado(ifstream &archTabla);
void ImprimirEncabezadoTest(ofstream &reporte);
void DescarteDeTexto(ifstream &archTabla,char delimitador);
#endif //PREGUNTA_2_FUNCIONESAUXILIARES_H