//
// Created by CompuCraft Lenovo i5 on 11/10/2025.
//

#ifndef PREGUNTA_2_FUNCIONESAUXILIARES_H
#define PREGUNTA_2_FUNCIONESAUXILIARES_H

//funciones Principales
void LeerDatosArchivoPlatos(const char *NombArch,
                int *codPlato,int *cantidadPlatos,double *precioPlato,
                double *descuentoPlatos,int &numPlatos);
void LeerDatosArchivoClientes(const char *NombArch,
        int *codClientes,int *codDistritos,char *tipoVehiculo,
        double *descuentoClientes,int &numClientes);
void VerificarLecturaPlatos(const char *NomArch,
    const int *codPlato,const int *cantidadPlatos,const double *precioPlato,
    const double *descuentoPlatos,int numPlatos);
void VerificarLecturaClientes(const char *NomArch,
        const int *codClientes,const int *codDistritos,
        const char *tipoVehiculo,const double *descuentoClientes,
        int numClientes);
void ActualizarDatos(const char *NomArch,
    const int *codPlato,const int *cantidadPlatos,const double *precioPlato,
    const double *descuentoPlatos,int numPlatos,
    const int *codClientes,const int *codDistritos,
    const char *tipoVehiculo,const double *descuentoClientes,
    int numClientes,
    int *atendidos,int *noAtendidos,double *montoEsperado,
    double *montoBruto,double *montoRecibido);
void OrdenarArreglos(int *codPlato, int *cantidadPlatos, double *precioPlato,
                      double *descuentoPlatos,int numPlatos,
                     int *atendidos,int *noAtendidos,double *montoEsperado,
                                  double *montoBruto,double *montoRecibido);
void ImprimirReporte(const char *NomArch,
    int *codPlato, int *cantidadPlatos, double *precioPlato,
                  double *descuentoPlatos,int numPlatos,
                 int *atendidos,int *noAtendidos,double *montoEsperado,
                 double *montoBruto,double *montoRecibido);

void EliminarNoAtendidos0(int *codPlato, int *cantidadPlatos, double *precioPlato,
                      double *descuentoPlatos,int &numPlatos,
                     int *atendidos,int *noAtendidos,double *montoEsperado,
                     double *montoBruto,double *montoRecibido);
//funciones Secundarias
void EliminarPlato(int *codPlato, int *cantidadPlatos, double *precioPlato,
                      double *descuentoPlatos,int &numPlatos,
                     int *atendidos,int *noAtendidos,double *montoEsperado,
                     double *montoBruto,double *montoRecibido,int pos);
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto);
void cambiarDouble(double &dato1,double &dato2);
void cambiarInt(int &dato1,int &dato2);
void PorcesarPlatos(const int *codPlato, const int *cantidadPlatos,
    const double *precioPlato, const double *descuentoPlatos,
    int numPlatos, int *atendidos, int *noAtendidos, double *montoBruto,
    double *montoRecibido, ifstream &arch,double descuentoCliente);
void actualizarmontoEsperado(const int*cantidadPlatos,
    const double *precioPlato,double *montoEsperado,int numPlatos);
void DescarteDeTexto(ifstream &arch,char delimitador);
int BusquedaInt(const int *arreglo,int size,int aBuscar);

#endif //PREGUNTA_2_FUNCIONESAUXILIARES_H