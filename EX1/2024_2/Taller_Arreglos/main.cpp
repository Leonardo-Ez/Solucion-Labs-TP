#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_LIBROS 300
int main() {

    //variables principales:
    //variables de los libros:
    int codLibros[MAX_LIBROS],numLibros;
    double precioLibros[MAX_LIBROS]{};
    //variables completar con el archivo de Ventas:
    int unidadesVendidas[MAX_LIBROS]{},fechaPrimeraVenta[MAX_LIBROS]{},
        dniPrimeraVenta[MAX_LIBROS]{},fechaUltimaVenta[MAX_LIBROS]{},
        dniUltimaVenta[MAX_LIBROS]{};
    double promCalificacion[MAX_LIBROS]{},totVnetas[MAX_LIBROS]{};
    //funciones principales:
    LeerDatosArchivoLibros("ArchivoDeDatos/libros.txt",
        codLibros,precioLibros,numLibros);
    VerificarLecturaDatosLibros("ArchivoDeReporte/TestLibros.txt",
        codLibros,precioLibros,numLibros);
    LeerDatosArchivoVentas("ArchivoDeDatos/Ventas.txt",
         codLibros,precioLibros,numLibros,
         unidadesVendidas,promCalificacion,totVnetas,
         fechaPrimeraVenta,dniPrimeraVenta,
         fechaUltimaVenta,dniUltimaVenta);
    ImprimirReporte("ArchivoDeReporte/ReporteVentasPorLibro.txt",
        codLibros,precioLibros,numLibros,
         unidadesVendidas,promCalificacion,totVnetas,
         fechaPrimeraVenta,dniPrimeraVenta,
         fechaUltimaVenta,dniUltimaVenta);
    OrdenarArreglos(codLibros,precioLibros,numLibros,
         unidadesVendidas,promCalificacion,totVnetas,
         fechaPrimeraVenta,dniPrimeraVenta,
         fechaUltimaVenta,dniUltimaVenta);
    ImprimirReporte("ArchivoDeReporte/ReporteVentasOrdenado.txt",
        codLibros,precioLibros,numLibros,
         unidadesVendidas,promCalificacion,totVnetas,
         fechaPrimeraVenta,dniPrimeraVenta,
         fechaUltimaVenta,dniUltimaVenta);
    return 0;
}