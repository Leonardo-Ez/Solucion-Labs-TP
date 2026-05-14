#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_REPARTIDORES 100
#define MAX_PLATOS 150
int main() {
    //variables reporte 1: "TotalesPorRepartidor.txt"
    int arrDni[MAX_REPARTIDORES]{},numRepartidores,
        arrTotalPlatos[MAX_REPARTIDORES]{},arrCodigoDistritos[MAX_REPARTIDORES]{};
    char *arrNombresRepartidores[MAX_REPARTIDORES]{},
        arrVehiculos[MAX_REPARTIDORES]{},*arrDistrito[MAX_REPARTIDORES]{};
    double arrMontoTotalPlatos[MAX_REPARTIDORES]{},
        arrDescuentoClientes[MAX_REPARTIDORES]{},arrDescuentoPorPlatos[MAX_REPARTIDORES]{},
        arrPagoAlRepartidor[MAX_REPARTIDORES]{},arrTotalIngresado[MAX_REPARTIDORES]{};
    //variables del reporte 2: "TotalesPorPlato.txt"
    int arrCodigoPlatos[MAX_PLATOS]{},numPlatos,arrCantidad[MAX_PLATOS]{};
    char *arrDescripciones[MAX_PLATOS]{},*arrCategorias[MAX_PLATOS]{};
    double arrPrecios[MAX_PLATOS]{},arrDescuentos[MAX_PLATOS]{},
        arrMontoVendido[MAX_PLATOS]{},arrDescuentoAlPlato[MAX_PLATOS]{},
        arrDescuentoAlCliente[MAX_PLATOS]{},arrTotalIngresadoPlatos[MAX_PLATOS]{};
    LeerDatosArchivoRepartidores("ArchivosDeDatos/Repartidores.txt",
        arrDni,arrNombresRepartidores,arrVehiculos,arrDistrito,arrCodigoDistritos,numRepartidores);
    LeerDatosArchivoPlatosOfrecidos("ArchivosDeDatos/PlatosOfrecidos.txt",
        arrCodigoPlatos,arrDescripciones,arrCategorias,arrPrecios,arrDescuentos,numPlatos);
    VerificarLectura("ArchivosDeReporte/ReporteDePrueba.txt",
        arrDni,arrNombresRepartidores,arrVehiculos,arrDistrito,numRepartidores,
        arrCodigoPlatos,arrDescripciones,arrCategorias,arrPrecios,arrDescuentos,numPlatos);
    OrdenarRepartidores(arrDni,arrNombresRepartidores,arrVehiculos,arrDistrito,
        arrCodigoDistritos,numRepartidores);
    VerificarLectura("ArchivosDeReporte/ReporteOrdenadoDePrueba.txt",
        arrDni,arrNombresRepartidores,arrVehiculos,arrDistrito,numRepartidores,
        arrCodigoPlatos,arrDescripciones,arrCategorias,arrPrecios,arrDescuentos,numPlatos);
    LeerArchivosARealizar("ArchivosDeDatos/RepartosARealizar.txt",
        arrDni,arrVehiculos,arrCodigoDistritos,numRepartidores,
        arrTotalPlatos,arrMontoTotalPlatos,
        arrDescuentoClientes,arrDescuentoPorPlatos,arrPagoAlRepartidor,arrTotalIngresado,
        arrCodigoPlatos,arrPrecios,arrDescuentos,numPlatos,
        arrMontoVendido,arrDescuentoAlPlato,arrDescuentoAlCliente,arrTotalIngresadoPlatos,
        arrCantidad);
    OrdenarPlatos(arrCodigoPlatos,arrDescripciones,arrCategorias,arrPrecios,arrDescuentos,numPlatos,
        arrMontoVendido,arrDescuentoAlPlato,arrDescuentoAlCliente,arrTotalIngresadoPlatos,
        arrCantidad);
    ImprimirReporte1("ArchivosDeReporte/TotalesPorRepartidor.txt",
        arrDni,arrNombresRepartidores,arrVehiculos,arrDistrito,numRepartidores,arrTotalPlatos,arrMontoTotalPlatos,
        arrDescuentoClientes,arrDescuentoPorPlatos,arrPagoAlRepartidor,arrTotalIngresado);
    ImprimirReporte2("ArchivosDeReporte/TotalesPorPlato.txt",
        arrCodigoPlatos,arrDescripciones,arrCategorias,arrPrecios,arrDescuentos,numPlatos,
        arrMontoVendido,arrDescuentoAlPlato,arrDescuentoAlCliente,arrTotalIngresadoPlatos,
        arrCantidad);
    return 0;
}
