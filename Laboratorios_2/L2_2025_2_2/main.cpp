#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"

int main() {

    ifstream arch("ArchivosDeDatos/twitchdataTP.txt",ios::in);
    if (not arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DE ARCHIVO: "<<"ArchivosDeDatos/twitchdataTP.txt"<<endl;
        exit(1);
    }
    ofstream reporte("ArchivosDeSalida/Reporte.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DE ARCHIVO: "<<"ArchivosDeSalida/Reporte.txt"<<endl;
        exit(1);
    }
    //variables principales (se usan para el resumen final)
    int cantidadStreams=0,duracionTotal=0,codigo;
    char letraCodigo;
    double IngresosPublicidad=0,MayoresIngresos=0;
    ImprimirEncabezado(reporte);
    ProcesarDatos(reporte,arch,cantidadStreams,duracionTotal,codigo,
        letraCodigo,IngresosPublicidad,MayoresIngresos);
    ImprimirResumenFinal(reporte,cantidadStreams,duracionTotal,codigo,
        letraCodigo,IngresosPublicidad,MayoresIngresos);

}
