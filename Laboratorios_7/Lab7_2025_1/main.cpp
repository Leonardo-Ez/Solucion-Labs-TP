#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_EMPRESAS 50
#define MAX_INFRACC 150
int main() {
    int dni[MAX_EMPRESAS]{},numEmpresas,fechaAntigua[MAX_EMPRESAS]{},
        fechaPagoReciente[MAX_EMPRESAS]{},cantidadFaltas[MAX_EMPRESAS]{};
    char *nombreEmpresas[MAX_EMPRESAS]{},*distritoEmpresas[MAX_EMPRESAS]{},
        *placasEmpresas[MAX_EMPRESAS]{};
    double totalPagoLeve[MAX_EMPRESAS]{},totalPagadoGraves[MAX_EMPRESAS]{},
        totalPagadoMuyGraves[MAX_EMPRESAS]{};
    //variables del archivo de tabla de infracciones:
    int codNumInfracc[MAX_INFRACC],numInfracc;
    char codLetInfracc[MAX_INFRACC];
    double multasInfracc[MAX_INFRACC];
    InicializarCadenaPlacas(placasEmpresas);
    LeerDatosArchivoEmpresas("ArchivosDeDatos/EmpresasRegistradas.csv",
        dni,nombreEmpresas,distritoEmpresas,numEmpresas);
    LeerDatosPlacasRegistradas("ArchivosDeDatos/PlacasRegistradas.txt",
        dni,placasEmpresas,numEmpresas);
    ReportePruebaImpresion("ArchivosDeReporte/ReporteDePrueba01.txt",
        dni,nombreEmpresas,distritoEmpresas,placasEmpresas,numEmpresas);
    LeerDatosArchivoInfrac("ArchivosDeDatos/TablaDeInfracciones.csv",
        codLetInfracc,codNumInfracc,multasInfracc,numInfracc);
    VerificarLecturaInfracc("ArchivosDeReporte/ReporteDePrueba02.txt",
        codLetInfracc,codNumInfracc,multasInfracc,numInfracc);
    LeerDatosArchivoInfraccionesCometidas("ArchivosDeDatos/InfraccionesCometidas.csv",
        placasEmpresas,numEmpresas,fechaAntigua,fechaPagoReciente,
        cantidadFaltas,totalPagoLeve,totalPagadoGraves,totalPagadoMuyGraves,
        codLetInfracc,codNumInfracc,multasInfracc,numInfracc);
    OrdenarArreglos(dni,nombreEmpresas,distritoEmpresas,placasEmpresas,
        fechaAntigua,fechaPagoReciente,cantidadFaltas,
        totalPagoLeve,totalPagadoGraves,totalPagadoMuyGraves,numEmpresas);
    ImprimirReporte("ArchivosDeReporte/Reporte.txt",
        dni,nombreEmpresas,distritoEmpresas,placasEmpresas,
        fechaAntigua,fechaPagoReciente,cantidadFaltas,
        totalPagoLeve,totalPagadoGraves,totalPagadoMuyGraves,numEmpresas);
    return 0;
}