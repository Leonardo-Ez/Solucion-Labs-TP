#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"

int main() {

    //Apertura de Archivos
    ifstream archClientes("ArchivosDeDatos/Clientes.txt",ios::in);
    if (not archClientes.is_open()) {
        cout<<"Error al abrir archivo"<<"ArchivosDeDatos/Clientes.txt"<<endl;
        exit(1);
    }
    ifstream archPlatos("ArchivosDeDatos/PlatosOfrecidos.txt",ios::in);
    if (not archPlatos.is_open()) {
        cout<<"Error al abrir archivo"<<"ArchivosDeDatos/PlatosOfrecidos.txt"<<endl;
        exit(1);
    }
    ifstream archRepartidores("ArchivosDeDatos/Repartidores.txt",ios::in);
    if (not archRepartidores.is_open()) {
        cout<<"Error al abrir archivo"<<"ArchivosDeDatos/Repartidores.txt"<<endl;
        exit(1);
    }
    ifstream archRepartos("ArchivosDeDatos/RepartosARealizar.txt",ios::in);
    if (not archRepartos.is_open()) {
        cout<<"Error al abrir archivo"<<"ArchivosDeDatos/RepartosARealizar.txt"<<endl;
        exit(1);
    }
    ofstream reporte("ArchivosDeReporte/Reporte.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"Error al abrir archivo"<<"ArchivosDeReporte/Reporte.txt"<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    //Funciones Principales:
    ImprimirEncabezadoReporte(reporte);
    ProcesarDatos(reporte,archClientes,archPlatos,archRepartidores,archRepartos);


}