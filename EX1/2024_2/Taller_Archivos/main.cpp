/*
 *Nombres:Bonifacio Espinoza Hector Leonardo
 *Codigo: 20232259
 *Descripcion:
 *
 *
 */
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"

int main() {
    //apertura de archivos:

    ifstream archClientes("ArchivosDeDatos/Clientes.txt",ios::in);
    if (not archClientes.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/Clientes.txt"<<endl;
        exit(1);
    }
    ifstream archLibros("ArchivosDeDatos/libros.txt",ios::in);
    if (not archLibros.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/libros.txt"<<endl;
        exit(1);
    }
    ifstream archVentas("ArchivosDeDatos/Ventas.txt",ios::in);
    if (not archVentas.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/Ventas.txt"<<endl;
        exit(1);
    }
    ofstream reporte("ArchivosDeReporte/Reporte.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeReporte/Reporte.txt"<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);

    //variables principales
    int fecha1,fecha2,totalDeLibrosVendidos=0;
    double TotalVentas=0;
    //funciones Principales:

    //fecha1=SolicitarFecha(1);
    //fecha2=SolicitarFecha(2);

    fecha1=ComprimirFecha(1,1,2005);
    fecha2=ComprimirFecha(31,12,2025);
    ImprimirEncabezado(reporte,fecha1,fecha2);
    ProcesarDatos(reporte,archClientes,archLibros,archVentas,
        totalDeLibrosVendidos,TotalVentas);
    ImprimirResumen(reporte,totalDeLibrosVendidos,TotalVentas);
}