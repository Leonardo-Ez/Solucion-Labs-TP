#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_INFRAC 160
#define MAX_PLACAS 200
int main() {
    //variables principales:
    //variables del archivo de tabla de infracciones:
    int numCodInfrac[MAX_INFRAC],numInfrac;
    char letraCodInfrac[MAX_INFRAC];
    double multaInfra[MAX_INFRAC];
    //Variables del archivo Infracciones Cometidas:
    int numCodPlaca[MAX_PLACAS],cantidadPagadas[MAX_PLACAS]{},
    numPlacas,cantidadPendientes[MAX_PLACAS]{},masAntigua[MAX_PLACAS]{},
        totalCantidad[MAX_PLACAS]{};
    char letraPlaca[MAX_PLACAS];
    double totalPagadas[MAX_PLACAS]{},totalPendientes[MAX_PLACAS]{},
        multasTotales[MAX_PLACAS]{};
    LeerDatosArchivoTablaInfrac(numCodInfrac,letraCodInfrac,multaInfra,
        numInfrac);
    VerificarLecturaVariables(numCodInfrac,letraCodInfrac,multaInfra,
        numInfrac);
    LeerDatosInfraccionesCometidas(numCodInfrac,letraCodInfrac,multaInfra,
        numInfrac,numCodPlaca,letraPlaca,numPlacas,cantidadPagadas,totalPagadas,
        cantidadPendientes,totalPendientes, masAntigua,totalCantidad,multasTotales);
    OrdenarArreglos(numCodPlaca,letraPlaca,numPlacas,cantidadPagadas,totalPagadas,
        cantidadPendientes,totalPendientes, masAntigua,totalCantidad,multasTotales);
    ImprimirReporte(numCodPlaca,letraPlaca,numPlacas,cantidadPagadas,totalPagadas,
        cantidadPendientes,totalPendientes, masAntigua,totalCantidad,multasTotales);
    return 0;
}
