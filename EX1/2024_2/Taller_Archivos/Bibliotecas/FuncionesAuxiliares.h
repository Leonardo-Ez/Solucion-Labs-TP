//
// Created by CompuCraft Lenovo i5 on 12/10/2025.
//

#ifndef TALLER_ARCHIVOS_FUNCIONESAUXILIARES_H
#define TALLER_ARCHIVOS_FUNCIONESAUXILIARES_H
//funciones Principales:
int SolicitarFecha(int num);
void ImprimirEncabezado(ofstream &reporte,int fecha1,int fecha2);
void ProcesarDatos(ofstream &reporte,ifstream &archClientes,
    ifstream &archLibros,ifstream &archVentas,
    int &totalDeLibrosVendidos,double &TotalVentas);
void ImprimirResumen(ofstream &reporte,
    int totalDeLibrosVendidos,double TotalVentas);
//funciones Secundarias:
void DescarteDeTexto(ifstream &arch,char delimitador);
void PorcesarLibros(ofstream &reporte,ifstream &archVentas,
    ifstream &archClientes,int codLibro,double precio,
    int &totalDeLibrosVendidos,double &TotalVentas);
int LeerFecha(ifstream &arch);
void ImprimirEncabezadoLibrosVendidos(ofstream &reporte);
void VerficarMejorCalificacion(int &mejorCalificacion,int &DniMejor,int dni,int calificacion);
void VerficarPeorCalificacion(int &peorCalificacion,int &DniPeor,int dni,int calificacion);
void ImprimirDatosCliente(ofstream &reporte,ifstream &archClientes,
    int fecha,int DNI,int calificacion,int codLibreria);
void BuscarImprimirNombre(ofstream &reporte,ifstream &archClientes,int DNI);
void LeerImprimirNombre(ofstream &reporte,ifstream &archLibros,char delimitador,
    int size,bool mayuscula);

void ImprimirFecha(int fecha1,ofstream &reporte);
int ComprimirFecha(int dd,int mm,int aa);
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto);
#endif //TALLER_ARCHIVOS_FUNCIONESAUXILIARES_H