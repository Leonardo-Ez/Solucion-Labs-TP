//
// Created by CompuCraft Lenovo i5 on 25/09/2025.
//

#ifndef L5_2025_2_FUNCIONESAUXILIARES_H
#define L5_2025_2_FUNCIONESAUXILIARES_H
//funciones principales
void LeerEmpresasRegistradas(ifstream &archEmpresas,int *arrDNI,
    int &numEmpresas);
void LeerInfracciones(ifstream &archInfrac,char *letraCodInfrac,
    int *numCodInfrac,double *multaInfrac,int &numInfracc);
void leerPlacas(ifstream &archPlacas,
    int *DNIPlacas,int *Placas,char *letraPlacas,int &numPlacas);
void ActualizarDatos(ifstream &archInfrac,
    int *arrDNI,int *cantidadLeves,int *cantidadGraves,
        int *cantidadMuyGraves,int numEmpresas,double *totalLeves,double *totalGraves,
        double *totalMuyGraves,char *letraCodInfrac,int *numCodInfrac,
        double *multaInfrac,double *montoTotal,int *cantidadInfrac,
        int numInfracc,int *DNIPlacas,int *Placas,char *letraPlacas,
        int numPlacas);
void ImprimirReporte(ofstream &reporte,int *arrDNI,int *cantidadLeves,int *cantidadGraves,
                     int *cantidadMuyGraves,int numEmpresas,double *totalLeves,double *totalGraves,
                     double *totalMuyGraves,char *letraCodInfrac,int *numCodInfrac,
                     double *multaInfrac,double *montoTotal,int *cantidadInfrac,
                     int numInfracc,int *DNIPlacas,int *Placas,char *letraPlacas,
                     int numPlacas);

//funciones secundarias
void ImprimirEmpresas(ofstream &reporte, int *arrDNI, int *cantidadLeves, int *cantidadGraves,
    int *cantidadMuyGraves, int numEmpresas, double *totalLeves,
    double *totalGraves, double *totalMuyGraves);
void ImprimirEncabezadoMultas(ofstream &reporte);
void ImprimirGravedad(ofstream &reporte, char letraCodInfrac);
void ImprimirMultasPorInfraccion(ofstream &reporte,
    char *letraCodInfrac, int *numCodInfrac,
    double *multaInfrac, double *montoTotal,
    int *cantidadInfrac, int numInfracc);
void ImprimirEncabezado(ofstream &reporte);
void ImprimirEncabezadoCompania(ofstream &reporte, int *arrDNI, int i);
void ImprimirNVecesCar(ofstream &reporte,char car,int size);
void CompletarDatosEmpresas(int *arrDNI, int *cantidadLeves, int *cantidadGraves,
    int *cantidadMuyGraves, int numEmpresas, double *totalLeves,
    double *totalGraves, double *totalMuyGraves, double *multaInfrac,
    int *DNIPlacas, int *Placas, int numPlacas, int numPlaca,
    int pos, int pos2, int pos3, char letraInfrac);
void descarteDeLinea(ifstream &arch);
int BusquedaInt(int *busqueda,int size,int aBuscar);
void DescarteDeFecha(ifstream &archInfrac);
int leerPlaca(ifstream &archInfrac);
#endif //L5_2025_2_FUNCIONESAUXILIARES_H