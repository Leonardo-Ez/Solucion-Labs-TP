#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_EMPRESAS 80
#define MAX_INFRACCIONES 700
#define MAX_PLACAS 200

int main() {

    //apertura de archivos:

    ifstream archEmpresas("ArchivosDeDatos/EmpresasRegistradas.txt",ios::in);
    if (not archEmpresas.is_open()) {
        cout<<"ERROR EN LA APERTURA DE ARCHIVOS: "<<" ArchivosDeDatos/EmpresasRegistradas.txt"<<endl;
        exit(1);
    }
    ifstream archInfrac("ArchivosDeDatos/InfraccionesCometidas.txt",ios::in);
    if (not archInfrac.is_open()) {
        cout<<"ERROR EN LA APERTURA DE ARCHIVOS: "<<" ArchivosDeDatos/InfraccionesCometidas.txt"<<endl;
        exit(1);
    }
    ifstream archPlacas("ArchivosDeDatos/PlacasRegistradas.txt",ios::in);
    if (not archPlacas.is_open()) {
        cout<<"ERROR EN LA APERTURA DE ARCHIVOS: "<<"ArchivosDeDatos/PlacasRegistradas.txt "<<endl;
        exit(1);
    }
    ifstream archTablaInfrac("ArchivosDeDatos/TablaDeInfracciones.txt",ios::in);
    if (not archTablaInfrac.is_open()) {
        cout<<"ERROR EN LA APERTURA DE ARCHIVOS: "<<"ArchivosDeDatos/TablaDeInfracciones.txt"<<endl;
        exit(1);
    }
    ofstream reporte("ArchivosDeReporte/Reporte.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DE ARCHIVOS: "<<"ArchivosDeReporte/Reporte.txt "<<endl;
        exit(1);
    }

    //variables principales:
    int arrDNI[MAX_EMPRESAS],cantidadLeves[MAX_EMPRESAS]{},cantidadGraves[MAX_EMPRESAS]{},
        cantidadMuyGraves[MAX_EMPRESAS]{},cantidadInfrac[MAX_INFRACCIONES]{},
        numCodInfrac[MAX_INFRACCIONES],numInfracc,numEmpresas;
    double totalLeves[MAX_EMPRESAS]{},totalGraves[MAX_EMPRESAS]{},
        totalMuyGraves[MAX_EMPRESAS]{},multaInfrac[MAX_INFRACCIONES],montoTotal[MAX_INFRACCIONES]{};
    char letraCodInfrac[MAX_INFRACCIONES];
    int DNIPlacas[MAX_PLACAS],Placas[MAX_PLACAS],numPlacas;
    char letraPlacas[MAX_PLACAS];
    LeerEmpresasRegistradas(archEmpresas,arrDNI,numEmpresas);
    LeerInfracciones(archTablaInfrac,letraCodInfrac,numCodInfrac,multaInfrac,
        numInfracc);
    leerPlacas(archPlacas,DNIPlacas,Placas,letraPlacas,numPlacas);
    ActualizarDatos(archInfrac,arrDNI,cantidadLeves,cantidadGraves,
        cantidadMuyGraves,numEmpresas,totalLeves,totalGraves,totalMuyGraves,
        letraCodInfrac,numCodInfrac,multaInfrac,montoTotal,cantidadInfrac,numInfracc,
        DNIPlacas,Placas,letraPlacas,numPlacas);
    ImprimirReporte(reporte,arrDNI,cantidadLeves,cantidadGraves,
        cantidadMuyGraves,numEmpresas,totalLeves,totalGraves,totalMuyGraves,
        letraCodInfrac,numCodInfrac,multaInfrac,montoTotal,cantidadInfrac,numInfracc,
        DNIPlacas,Placas,letraPlacas,numPlacas);
    return 0;
}