#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_PLATOS 200
int main() {
    //apertura de archivos:
    ifstream archPlatos("ArchivosDeDatos/PlatosOfrecidos.txt",ios::in);
    if (not archPlatos.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/PlatosOfrecidos.txt"<<endl;
        exit(1);
    }
    ifstream archRepartidores("ArchivosDeDatos/Repartidores.txt",ios::in);
    if (not archRepartidores.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/Repartidores.txt"<<endl;
        exit(1);
    }
    ifstream archRepartos("ArchivosDeDatos/RepartosARealizar.txt",ios::in);
    if (not archRepartos.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/RepartosARealizar.txt"<<endl;
        exit(1);
    }
    ofstream reporte("ArchivosDeReporte/Reporte.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeReporte/Reporte.txt"<<endl;
        exit(1);
    }
    //variables principales:

    //variables primer archivo:
    int codigoPlatos[MAX_PLATOS],numplatos;
    double precioPlatos[MAX_PLATOS];


    //funciones principales (tareas)

    LeerArchivoPlatos(archPlatos,codigoPlatos,precioPlatos,numplatos);
    ProcesarDatosImprimirReporte(reporte,archRepartidores,archRepartos,
        codigoPlatos,precioPlatos,numplatos);

}