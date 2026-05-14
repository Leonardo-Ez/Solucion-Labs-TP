#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"

int main() {
    //apertura de archivos:
    ifstream archEmpresas("ArchivosDeDatos/EmpresasRegistradas.txt",ios::in);
    if (not archEmpresas.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/EmpresasRegistradas.txt"<<endl;
        exit(1);
    }
    ifstream archCometidas("ArchivosDeDatos/InfraccionesCometidas.txt",ios::in);
    if (not archCometidas.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/InfraccionesCometidas.txt"<<endl;
        exit(1);
    }
    ifstream archPlacas("ArchivosDeDatos/PlacasRegistradas.txt",ios::in);
    if (not archPlacas.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/PlacasRegistradas.txt"<<endl;
        exit(1);
    }
    ifstream archTabla("ArchivosDeDatos/TablaDeInfracciones.txt",ios::in);
    if (not archTabla.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/TablaDeInfracciones.txt"<<endl;
        exit(1);
    }
    ofstream reporte("ArchivosDeReporte/Reporte.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeReporte/Reporte.txt"<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    //funciones principales:
    ImprimirEncabezado(reporte);
    ProcesarDatos(reporte,archCometidas,archEmpresas,archPlacas,archTabla);


}