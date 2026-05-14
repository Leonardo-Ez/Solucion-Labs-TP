#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Biblioteca/FuncionesAuxiliares.h"

int main() {
    //apertura de archivos:
    ifstream archCartelera("ArchivosDeEntrada/CarteleraDeCines.txt",ios::in);
    if (not archCartelera.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeEntrada/CarteleraDeCines.txt"<<endl;
        exit(1);
    }
    ifstream archClientes("ArchivosDeEntrada/ClientesCine.txt",ios::in);
    if (not archCartelera.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeEntrada/ClientesCine.txt"<<endl;
        exit(1);
    }
    ofstream reporte("ArchivosDeReporte/ListadoPersonas.txt",ios::out);
    if (not archCartelera.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeReporte/ListadoPersonas.txt"<<endl;
        exit(1);
    }

    //funciones principales
    ImprimirEncabezado(reporte);
    ProcesarCartelera(reporte,archCartelera,archClientes);


}