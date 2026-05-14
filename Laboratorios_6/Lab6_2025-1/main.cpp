#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_INFRACCIONES  150

int main() {
    //variables del archivo tabla de infracciones
    int arrCodigoInfraccion[MAX_INFRACCIONES],numInfracciones;
    double arrMultasInfraccion[MAX_INFRACCIONES];
    //variables a completar:
    int arrDni[MAX_INFRACCIONES],numDni,arrMasMultaAntigua[MAX_INFRACCIONES]{},
        arrUltimaPendiente[MAX_INFRACCIONES]{};
    double arrTotalMultas[MAX_INFRACCIONES]{},
        arrTotalPagadas[MAX_INFRACCIONES]{},arrTotalPendientes[MAX_INFRACCIONES]{};
    //funciones principales:
    LeerDatosArchivoTablaInfrac("ArchivosDeDatos/TablaDeInfracciones.txt",
        arrCodigoInfraccion,arrMultasInfraccion,numInfracciones);
    TestLecturaTablaInfracc("ArchivosDeReporte/PruebaTablaInf.txt",
        arrCodigoInfraccion,arrMultasInfraccion,numInfracciones);
    LecturaArchivoInfracCometidas("ArchivosDeDatos/InfraccionesCometidas.txt",
        "ArchivosDeReporte/PlacasRegistradas.txt",
        arrDni,arrMasMultaAntigua,arrTotalMultas,arrTotalPagadas,arrUltimaPendiente,
        arrTotalPendientes,numDni,
        arrCodigoInfraccion,arrMultasInfraccion,numInfracciones);
    ImprimirReporte("ArchivosDeReporte/ReporteDeMultas.txt",
        "ArchivosDeReporte/PlacasRegistradas.txt",
        arrDni,arrMasMultaAntigua,arrTotalMultas,arrTotalPagadas,arrUltimaPendiente,
        arrTotalPendientes,numDni);
    return 0;
}