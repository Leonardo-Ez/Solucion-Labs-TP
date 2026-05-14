//
// Created by CompuCraft Lenovo i5 on 30/10/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H
//funciones Principales
void LeerDatosArchivoRepartidores(const char *NombArch,
        int *arrDni,char **arrNombresRepartidores,
        char *arrVehiculos,char **arrDistrito,int *arrCodigoDistritos,
        int &numRepartidores);
void LeerDatosArchivoPlatosOfrecidos(const char *NombArch,
        int *arrCodigoPlatos,char **arrDescripciones,
        char **arrCategorias,double *arrPrecios,
        double *arrDescuentos,int &numPlatos);
void VerificarLectura(const char *NombArch,
        int *arrDni,char **arrNombresRepartidores,
        char *arrVehiculos,char **arrDistrito,
        int numRepartidores,int *arrCodigoPlatos,char **arrDescripciones,
        char **arrCategorias,double *arrPrecios,
        double *arrDescuentos,int numPlatos);
void OrdenarRepartidores(int *arrDni,char **arrNombresRepartidores,
        char *arrVehiculos,char **arrDistrito,
        int *arrCodigoDistritos,int numRepartidores);
void LeerArchivosARealizar(const char*NombArch,
    int *arrDni,char *arrVehiculos,int *arrCodigoDistritos,int numRepartidores,
    int *arrTotalPlatos,double *arrMontoTotalPlatos,
    double *arrDescuentoClientes,double *arrDescuentoPorPlatos,
    double *arrPagoAlRepartidor,double *arrTotalIngresado,
    int *arrCodigoPlatos,
    double *arrPrecios,double *arrDescuentos,int numPlatos,
    double *arrMontoVendido,double *arrDescuentoAlPlato,
    double *arrPlatosDescuentoAlCliente,double *arrTotalIngresadoPlatos,
    int *arrCantidad);
void OrdenarPlatos(int *arrCodigoPlatos,char **arrDescripciones,
        char **arrCategorias,double *arrPrecios,double *arrDescuentos,
        int numPlatos,double *arrMontoVendido,double *arrDescuentoAlPlato,double *arrDescuentoAlCliente,
        double *arrTotalIngresadoPlatos,int *arrCantidad);
void ImprimirReporte1(const char*NombArch,
        int *arrDni,char **arrNombresRepartidores,char *arrVehiculos,
        char **arrDistritoa,int numRepartidores,int *arrTotalPlatos,
        double *arrMontoTotalPlatos,double *arrDescuentoClientes,
        double *arrDescuentoPorPlatos,double *arrPagoAlRepartidor,
        double *arrTotalIngresado);
void ImprimirReporte2(const char *NombArch,
        int *arrCodigoPlatos,char **arrDescripciones,
        char **arrCategorias,double *arrPrecios,double *arrDescuentos,
        int numPlatos,double *arrMontoVendido,double *arrDescuentoAlPlato,double *arrDescuentoAlCliente,
        double *arrTotalIngresadoPlatos,int *arrCantidad);
//funciones Secundarias
void ImprimirEncabezadoReporte2(ofstream &reporte);
void ImprimirEncabezadoReporte1(ofstream &reporte);
void IntercambiarDouble(double &dato1,double &dato2);
void PorcesarPlatos(ifstream &arch,int posRepartidor,double dcto,
        double pago,int *arrTotalPlatos,double *arrMontoTotalPlatos,
        double *arrDescuentoClientes,double *arrDescuentoPorPlatos,
        double *arrPagoAlRepartidor,double *arrTotalIngresado,
        int *arrCodigoPlatos,double *arrPrecios,double *arrDescuentos,int numPlatos,
        double *arrMontoVendido,double *arrDescuentoAlPlato,
        double *arrPlatosDescuentoAlCliente,double *arrTotalIngresadoPlatos,
        int *arrCantidad);
int BusquedaRepartidor(int *arrCodDistrito,char *arrVehiculos,
        int codDistrito,char tipoVehic,int numRepartidores);
int BusquedaInt(int *arrInt,int numDatos,int aBuscar);
void IntercambiarInt(int &dato1,int &dato2);
void IntercambiarChar(char &dato1,char &dato2);
void IntercambiarPtrChar(char *&dato1,char *&dato2);
void ImprimirNVecesCar(ofstream &reporte,char car,int size);
void ImprimirTipoVehiculo(ofstream &reporte,char Vehiculo);
char * LeerCategoria(ifstream &arch);
void DescarteDetexto(ifstream &arch,char delimitador);
void modificarTexto(char *texto);
char *LeerCadenaExacta(ifstream &arch,char delimitador);
#endif //FUNCIONESAUXILIARES_H
