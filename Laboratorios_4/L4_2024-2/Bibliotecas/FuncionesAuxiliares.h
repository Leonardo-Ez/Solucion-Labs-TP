//
// Created by CompuCraft Lenovo i5 on 26/09/2025.
//

#ifndef L4_2024_2_FUNCIONESAUXILIARES_H
#define L4_2024_2_FUNCIONESAUXILIARES_H

//funciones Principales

void LeerArchivoPlatos(ifstream &archPlatos,int *codigoPlatos,
    double *precioPlatos,int &numPlatos);
void ProcesarDatosImprimirReporte(ofstream &reporte,ifstream &archRepartidores,
    ifstream &archRepartos,int *codigoPlatos,double *precioPlatos,int numplatos);

//funciones Secundarias
void ImprimirEncabezadoReporte(ofstream &reporte);
void ImprimirNvecesCar(ofstream &reporte,char car,int size,bool salto);
void ImprimirRepartidor(ofstream &reporte,
    ifstream &archRepartidores,int codigoDistrito,char tipoVehic,int i);
void ImprimirEncabezadoRepartidor(ofstream &reporte, int i);
void BuscarImprimirNombre(ofstream &reporte,ifstream &archRepartidores,
    int codigoDistrito,char tipoVehic);
void LeerImprimirNombre(ofstream &reporte,
    ifstream &archRepartidores,char delimitador,char reemplazar,
    int EspaciosBlanco,bool mayuscula);
void ImprimirTipoVehiculo(ofstream &reporte,char tipoVehic);
void ImprimirRepartidor(ofstream &reporte, ifstream &archRepartidores,
    int &codigoDistrito, int i, int DNI, char &tipoVehic);
void ProcesarClientesAtender(ofstream &reporte,ifstream &archRepartos,
                             char tipoVehic,int codigoDistrito,int *codigoPlatos,
                             double *precioPlatos,int numplatos,
                             double &TotalRecaudadoPedidos,double &totalRepartidores);
void ProcesarPlatos(ofstream &reporte,ifstream &archRepartos,
    int *codigoPlatos,double *precioPlatos,int numplatos,
    double reciben,double &TotalRecaudadoPedidos,double &totalRepartidores);
void ImprimirResumenFinal(ofstream &reporte,
    double TotalRecaudadoPedidos,double totalRepartidores);
int busquedaPlato(int *codigoPlatos,int numplatos,int codPlato);
void ImprimirEncabezadoCliente(ofstream &reporte, ifstream &archRepartos,int i);
void ProcesarRepartidores(ofstream &reporte,ifstream &archRepartidores,
                          ifstream &archRepartos,int *codigoPlatos,
                          double *precioPlatos,int numplatos,
                          double &TotalRecaudadoPedidos,double &totalRepartidores);
void descarteDeTexto(ifstream &arch,char delimitador);

#endif //L4_2024_2_FUNCIONESAUXILIARES_H