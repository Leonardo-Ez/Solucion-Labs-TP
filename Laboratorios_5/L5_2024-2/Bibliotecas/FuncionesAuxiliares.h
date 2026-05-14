//
// Created by CompuCraft Lenovo i5 on 03/10/2025.
//

#ifndef L5_2024_2_FUNCIONESAUXILIARES_H
#define L5_2024_2_FUNCIONESAUXILIARES_H
//funciones principales:
void LeerDatosArchivoRepartidores(int *DniRepartidores,
        int *codDistritos,char *tipoVehiculos,int &numRepartidores);

void LeerDatosArchivoPlatos(int *codigosPlatos,double *precioPlatos,
        double *descuentosPlatos,int &numPlatos);

void TestLecturaRepartidores(int *DniRepartidores,
        int *codDistritos,char *tipoVehiculos,int size);

void TestLecturaPlatos(int *codigosPlatos,double *precioPlatos,
        double *descuentosPlatos,int numPlatos);

void CompletarArreglos(int *DniRepartidores,int *codDistritos,char *tipoVehiculos,
        int numRepartidores,int *TotalDePlatos,double *montosTotalPorPlatos,
        double *descuentosPorPlatos,double *descuentosPorClientes,double *pagoRepartidores,double *totalIngresos,
        int *codigosPlatos,double *precioPlatos,double *descuentosPlatos,int numPlatos,
        int *cantidadPlatos,double *montoVendido,double *descuentoAlPlato,
        double *descuentoAlClientes,double *TotalIngresado);
void ImprimirReporte(const char *nomArchRep,const char *nomArchReporte,
        int *DniRepartidores,int *codDistritos,char *tipoVehiculos,
        int numRepartidores,int *TotalDePlatos,double *montosTotalPorPlatos,
        double *descuentosPorPlatos,double *descuentosPorClientes,
        double *pagoRepartidores,double *totalIngresos);
void ImprimirReporte2(const char *nomArchRep,const char *nomArchReporte,
int *codigosPlatos,double *precioPlatos,double *descuentosPlatos,int numPlatos,
               int *cantidadPlatos,double *montoVendido,double *descuentoAlPlato,
               double *descuentoAlClientes,double *TotalIngresado);

//funciones secundarias:
void ImprimirEncabezadoPlatosReporte(ofstream &reporte);
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto);
void ImprimirEncabezadosRepartidores(ofstream &reporte);
void BuscarImprimirNombre(int Codigo,const char *nomArchRep,ofstream &reporte,int size);
void LeerImprimirNombre(ofstream &reporte,ifstream &archNombres,char delimitador,
    int size);
void ProcesarPlatos(char *tipoVehiculos, int *TotalDePlatos,
    double *montosTotalPorPlatos, double *descuentosPorPlatos,
    double *descuentosPorClientes, double *pagoRepartidores,
    double *totalIngresos, int *codigosPlatos, double *precioPlatos,
    double *descuentosPlatos, int numPlatos, int *cantidadPlatos,
    double *montoVendido, double *descuentoAlPlato, double *descuentoAlClientes,
    double *TotalIngresado, ifstream &archrRepartos, int posRepartidor,
    double ValDescuento);
int BusquedaRepartidor(int *codDistritos,int numRepartidores,
    int codDist,char tipoVehic,char *tipoVehiculos);
int BusquedaInt(int *Busqueda,int abuscar,int size);
double ProcesarPagoRepartidor(char tipoVehiculos);
void ImprimirEncabezadoPlatos(ofstream &reporte);
void ImprimirTipo(ofstream &reporte,char tipo);
void ImprimirEncabezadoRepartidores(ofstream &reporte);
double LeerDescuento(ifstream &archPlatos,int entero);
void DescartarTexto(ifstream &arch,char delimitador);

#endif //L5_2024_2_FUNCIONESAUXILIARES_H