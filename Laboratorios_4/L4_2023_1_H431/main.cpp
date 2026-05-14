#include <iomanip>
#include <iostream>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_LIBROS 100
#define MAX_AUTORES 400


int main() {
    ifstream archAutores("ArchivosDeDatos/Autores.txt",ios::in);
    if (not archAutores.is_open()) {
        cout << "Error al abrir el archivo" <<" ArchivosDeDatos/Autores.txt"<<endl;
        exit(1);
    }
    ifstream archVentas("ArchivosDeDatos/Ventas.txt",ios::in);
    if (not archVentas.is_open()) {
        cout << "Error al abrir el archivo" <<" ArchivosDeDatos/Ventas.txt"<<endl;
        exit(1);
    }
    ifstream archLibros("ArchivosDeDatos/Libros.txt",ios::in);
    if (not archLibros.is_open()) {
        cout << "Error al abrir el archivo" <<" ArchivosDeDatos/Libros.txt"<<endl;
        exit(1);
    }
    ofstream reporte("ArchivosDeReporte/Reporte.txt",ios::out);
    if (not reporte.is_open()) {
        cout << "Error al abrir el archivo" <<" ArchivosDeReporte/Reporte.txt"<<endl;
        exit(1);
    }

    //variables principales:
    //variables archivo de libros:
    int codLibros[MAX_LIBROS],numLibros;
    double precioLibros[MAX_LIBROS];
    //a completar libros:
    int cantidadVendida[MAX_LIBROS]{};
    double montoRecaudado[MAX_LIBROS]{};
    //variables del archivo de autores:
    int codAutores[MAX_AUTORES],codLibrosAutor[MAX_AUTORES],numAutores;
    double regalias[MAX_AUTORES];
    //a completar:
    double montoARecibir[MAX_AUTORES]{};
    //fechas a solicitar:
    int fecha1,fecha2;
    //funciones Principales:
    LeerDatosArchivo(archLibros,codLibros,precioLibros,numLibros);
    LeerDatosAutores(archAutores,codAutores,codLibrosAutor,
        regalias,numAutores);
    //SolicitarFechas(fecha1,fecha2);
    fecha1=20230202;
    fecha2=20240101;
    ProcesarDatosVenta(archVentas,codLibros,precioLibros,cantidadVendida,montoRecaudado
        ,numLibros,codAutores,codLibrosAutor,regalias,montoARecibir
        ,numAutores,fecha1,fecha2);
    ImprimirReporte(reporte,codLibros,precioLibros,cantidadVendida,montoRecaudado
        ,numLibros,codAutores,codLibrosAutor,regalias,montoARecibir
        ,numAutores,fecha1,fecha2);

    return 0;
}
