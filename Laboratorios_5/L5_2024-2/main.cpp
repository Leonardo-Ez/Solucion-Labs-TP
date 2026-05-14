#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_REPARTIDORES 60
#define MAX_PLATOS 150
int main() {
    //variables principales:
    //Variables repartidor:
        //las que se pueden leer del archivo Repartidores.txt
    int DniRepartidores[MAX_REPARTIDORES],codDistritos[MAX_REPARTIDORES],
        numRepartidores;
    char tipoVehiculos[MAX_REPARTIDORES];
        //variables a completar:
    int TotalDePlatos[MAX_REPARTIDORES]{};
    double montosTotalPorPlatos[MAX_REPARTIDORES]{},descuentosPorPlatos[MAX_REPARTIDORES]{},
        descuentosPorClientes[MAX_REPARTIDORES]{},pagoRepartidores[MAX_REPARTIDORES]{},
        totalIngresos[MAX_REPARTIDORES]{};
    //Variables Platos:
        //las que se pueden leer del archivo PlatosOfrecidos.txt
    int codigosPlatos[MAX_PLATOS],numPlatos;
    double precioPlatos[MAX_PLATOS],descuentosPlatos[MAX_PLATOS];
        //variables a completar:
    int cantidadPlatos[MAX_PLATOS]{};
        double montoVendido[MAX_PLATOS]{},descuentoAlPlato[MAX_PLATOS]{},
            descuentoAlClientes[MAX_PLATOS]{},TotalIngresado[MAX_PLATOS]{};

    //funciones principales:
    LeerDatosArchivoRepartidores(DniRepartidores,codDistritos,tipoVehiculos,numRepartidores);
    LeerDatosArchivoPlatos(codigosPlatos,precioPlatos,descuentosPlatos,numPlatos);
    TestLecturaRepartidores(DniRepartidores,codDistritos,tipoVehiculos,numRepartidores);
    TestLecturaPlatos(codigosPlatos,precioPlatos,descuentosPlatos,numPlatos);
    CompletarArreglos(DniRepartidores,codDistritos,tipoVehiculos,numRepartidores,
        TotalDePlatos,montosTotalPorPlatos,descuentosPorPlatos,descuentosPorClientes,pagoRepartidores,totalIngresos,
        codigosPlatos,precioPlatos,descuentosPlatos,numPlatos,
        cantidadPlatos,montoVendido,descuentoAlPlato,
        descuentoAlClientes,TotalIngresado);
    ImprimirReporte("ArchivosDeDatos/NombresRepartidores.txt","ArchivosDeReporte/TotalesPorRepartidor.txt",
        DniRepartidores,codDistritos,tipoVehiculos,numRepartidores,
        TotalDePlatos,montosTotalPorPlatos,descuentosPorPlatos,descuentosPorClientes,pagoRepartidores,totalIngresos);
    ImprimirReporte2("ArchivosDeDatos/NombresPlatos.txt","ArchivosDeReporte/TotalesPorPlato.txt",
        codigosPlatos,precioPlatos,descuentosPlatos,numPlatos,
        cantidadPlatos,montoVendido,descuentoAlPlato,
        descuentoAlClientes,TotalIngresado);
    return 0;
}

/*



 */