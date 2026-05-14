//
// Created by CompuCraft Lenovo i5 on 12/10/2025.
//

#ifndef TALLER_ARREGLOS_FUNCIONESAUXILIARES_H
#define TALLER_ARREGLOS_FUNCIONESAUXILIARES_H


//funciones principales:
void LeerDatosArchivoLibros(const char *NombArch,
    int *codLibros,double *precioLibros,int &numLibros);
void VerificarLecturaDatosLibros(const char *NombArch,
    int *codLibros,double *precioLibros,int numLibros);
void LeerDatosArchivoVentas(const char *NombArch,
    const int *codLibros,const double *precioLibros,int numLibros,
    int *unidadesVendidas,double *promCalificacion,double *totVnetas,
    int *fechaPrimeraVenta,int *dniPrimeraVenta,
    int *fechaUltimaVenta,int *dniUltimaVenta);
void ImprimirReporte(const char *NombArch,
    const int *codLibros,const double *precioLibros,int numLibros,
    const int *unidadesVendidas,const double *promCalificacion,const double *totVnetas,
    const int *fechaPrimeraVenta,const int *dniPrimeraVenta,
    const int *fechaUltimaVenta,const int *dniUltimaVenta);
void OrdenarArreglos(int *codLibros,double *precioLibros,int numLibros,
            int *unidadesVendidas,double *promCalificacion,double *totVnetas,
            int *fechaPrimeraVenta,int *dniPrimeraVenta,
            int *fechaUltimaVenta,int *dniUltimaVenta);
//funciones secundarias:
void CambiarInt(int &dato1,int &dato2);
void CambiarDouble(double &dato1,double &dato2);
void ImprimirFecha(ofstream &reporte,int fecha);
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto);
int LeerFecha(ifstream &arch);
void VerificarPrimeraVenta(int fecha,int dni,int &fechaPrimeraVenta,
                    int &dniPrimeraVenta);
void VerificarUltimaVenta(int fecha,int dni,int &fechaUltimaVenta,
                    int &dniUltimaVenta);
int ComprimirFecha(int dd,int mm,int aa);
int BusquedaInt(const int *arr,int size,int aBuscar);
void DescarteDeTexto(ifstream &arch,char delimitador);
void InsertarOrdenado(int cod,double precio,
    int *codLibros,double *precioLibros,int &numLibros);

#endif //TALLER_ARREGLOS_FUNCIONESAUXILIARES_H