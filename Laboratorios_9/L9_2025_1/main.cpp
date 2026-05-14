#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "Bibliotecas/FuncionesAuxiliares.h"
#include "Bibliotecas/TablaDeInfracciones.h"
#include "Bibliotecas/EmpresasRegistradas.h"
#define MAX_INFRACCIONES 150
#define MAX_EMPRESAS 70
int main() {
    //definir arreglos dinamicos:
    struct TablaDeInfracciones *arrTablaDeInfracciones;
    struct EmpresasRegistradas *arrEmpresasRegistradas;
    //asignar espacio a los arreglos:
    arrTablaDeInfracciones=new struct TablaDeInfracciones[MAX_INFRACCIONES]{};
    arrEmpresasRegistradas=new struct EmpresasRegistradas[MAX_EMPRESAS]{};
    //variables contadores de los arreglos:
    int numEmpresas;
    int numInfracciones;
    LeerDatosDelArchivoInfracciones("ArchivosDeDatos/TablaDeInfracciones.csv",
        arrTablaDeInfracciones,numInfracciones);
    LeerDatosArchivoEmpresasRegistradas("ArchivosDeDatos/EmpresasRegistradas.csv",
        arrEmpresasRegistradas,numEmpresas);
    LeerDatosArchivoPlacas("ArchivosDeDatos/PlacasRegistradas.csv",
        arrEmpresasRegistradas,numEmpresas);
    LeerDatosArchivoInfracciones("ArchivosDeDatos/InfraccionesCometidas.csv",
        arrTablaDeInfracciones,numInfracciones,
        arrEmpresasRegistradas,numEmpresas);
    CalcularTotales(arrEmpresasRegistradas,numEmpresas);
    OrdenarArregloDeEmpresas(arrEmpresasRegistradas,numEmpresas);
    ImprimirReporte("ArchivosDeReporte/Reporte.txt",
        arrEmpresasRegistradas,numEmpresas);
    return 0;
}