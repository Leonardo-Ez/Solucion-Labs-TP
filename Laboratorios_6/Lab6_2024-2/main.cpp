#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_PLATOS 150
int main() {

    //variables de codigos platos
    int arrCodigoPlatos[MAX_PLATOS],
        arrNumPlatosVendidos[MAX_PLATOS]{},numPlatos;
    //variables de completar archivos:
    double arrPrecio[MAX_PLATOS],arrIngresoBruto[MAX_PLATOS],
        arrDescuento[MAX_PLATOS],
        arrTotal[MAX_PLATOS];
    bool arrTieneDescuento[MAX_PLATOS]{};
    //funciones principales
    LeerDatosReparto("ArchivosDeDatos/RepartosARealizar.txt",
        arrCodigoPlatos,arrNumPlatosVendidos,numPlatos);
    CompletarCantidades("ArchivosDeDatos/PlatosOfrecidos.txt",
        arrPrecio,arrIngresoBruto,arrDescuento,arrTotal,
        arrTieneDescuento,arrCodigoPlatos,arrNumPlatosVendidos,
        numPlatos);
    verificarLectura("ArchivosDeReporte/ReporteDePruebaDeCargaDeDatos.txt",
        arrPrecio,arrIngresoBruto,arrDescuento,arrTotal,
        arrTieneDescuento,arrCodigoPlatos,arrNumPlatosVendidos,
        numPlatos);
    ImprimirReporteFinal("ArchivosDeDatos/PlatosOfrecidos.txt",
        "ArchivosDeReporte/ReporteDePagoPorAlumno.txt",
        arrPrecio,arrIngresoBruto,arrDescuento,arrTotal,
        arrTieneDescuento,arrCodigoPlatos,arrNumPlatosVendidos,
        numPlatos);
    return 0;
}