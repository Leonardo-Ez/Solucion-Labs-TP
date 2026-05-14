#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"


int main() {
    //apertura de archivos:
    ifstream archivoReg("ArchivosDeDatos/Registro de televidentes.txt",ios::in);
    if (not archivoReg.is_open()) {
        cout<<"ERORR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/Registro de televidentes.txt"<<endl;
        exit(1);
    }
    ofstream reporte("ArchivosDeReportes/Reporte.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERORR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeReportes/Reporte.txt"<<endl;
        exit(1);
    }
    //funciones principales:
    int cantidadTelevidentes=0,TiempoPromedio=0;
    double porcentajeMujeres=0;

    reporte<<fixed<<setprecision(2);
    ImprimirEncabezado(reporte);
    ProcesarDatos(reporte,archivoReg,cantidadTelevidentes,TiempoPromedio,
        porcentajeMujeres);
    ImprimirEstadisticas(reporte,cantidadTelevidentes,TiempoPromedio,
        porcentajeMujeres);

}