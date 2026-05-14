//
// Created by aml on 29/09/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H

//funciones Principales:

void LeerDatosArchivo(ifstream &archLibros, int *codLibros,
    double *precio_libros, int &num_libros);
void LeerDatosAutores(ifstream &archAutores,int *codAutores,int *codLibrosAutor,
        double *regalias,int &numAutores);
void SolicitarFechas(int &fecha1,int &fecha2);
void ProcesarDatosVenta(ifstream &archVentas,
    int *codLibros,double *precioLibros,int *cantidadVendida,double *montoRecaudado,int numLibros,
    int *codAutores,int *codLibrosAutor,double *regalias,double *montoARecibir,int numAutores,
    int fecha1,int fecha2);
void ImprimirReporte(ofstream &reporte,int *codLibros,double *precioLibros,
    int *cantidadVendida,double *montoRecaudado,int numLibros,
    int *codAutores,int *codLibrosAutor,double *regalias,
    double *montoARecibir,int numAutores,int fecha1,int fecha2);
//funciones Secundarias:
void ImprimirFecha(ofstream &reporte,int fecha2);
void ImprimirRegalias(ofstream &reporte, int codLibro,
    int numAutores,int *codLibrosAutor, int *codAutores, double *regalias,
    double *montoARecibir);
void ImprimirNVecesCaracter(ofstream &reporte,char car,int size,bool salto);
void ImprimirEncabezadoReporte(ofstream &reporte, int fecha1, int fecha2);
void ImprimirEncabezadoLibro(ofstream &reporte, int k);
void ImprimirEncabezadoRegalias(ofstream &reporte);
int busquedaInt(int *Busqueda,int aBuscar,int size);
void AsignarRegaliasAutores(int numAutor, int *codLibrosAutor, double *regalias, double *montoARecibir,
    int codigo, double recaudado);
void ProcesarLibros(ifstream &archVentas, int *codLibros,
    double *precioLibros, int *cantidadVendida, double *montoRecaudado,
    int numLibros, int *codLibrosAutor, double *regalias,
    double *montoARecibir,int numAutor);
int LeerFechaIncompleta(ifstream &archVentas,int dd);
int comprimirFecha(int dd,int mm,int aa);
void descarteDeTexto(ifstream &arch,char delimitador);

#endif //FUNCIONESAUXILIARES_H
