#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "Bibliotecas/FuncionesAuxiliares.h"
#include "Bibliotecas/EmpresasRegistradas.h"
#include "Bibliotecas/TablaDeInfracciones.h"
#define MAX_INFRACCIONES 150
#define MAX_EMPRESAS 60

int main() {
    struct TablaDeInfracciones arrTablaDeInfracciones[MAX_INFRACCIONES]{};
    struct EmpresasRegistradas arrEmpresasRegistradas[MAX_EMPRESAS]{};
    int numInfracciones,numEmpresas;

    LeerDatosArchivoInfracciones("ArchivosDeDatos/TablaDeInfracciones.csv",
        arrTablaDeInfracciones,numInfracciones);
    LeerDatosArchivoEmpresas("ArchivosDeDatos/EmpresasRegistradas.csv",
        arrEmpresasRegistradas,numEmpresas);
    LeerDatosArchivoPlacas("ArchivosDeDatos/PlacasRegistradas.txt",
        arrEmpresasRegistradas,numEmpresas);
    LeerDatosArchivoInfraccionesCometidas("ArchivosDeDatos/InfraccionesCometidas.csv",
        arrTablaDeInfracciones,numInfracciones,arrEmpresasRegistradas,numEmpresas);
    OrdenarEmpresasRegistradas(arrEmpresasRegistradas,numEmpresas);
    OrdenarTablaInfracciones(arrTablaDeInfracciones,numInfracciones);
    ImprimirReporte("ArchivosDeReporte/Reporte.txt",
        arrEmpresasRegistradas,numEmpresas,arrTablaDeInfracciones,numInfracciones);
    return 0;
}