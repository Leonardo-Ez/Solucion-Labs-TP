#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_PLATOS 150
#define MAX_CLIENTES 120
int main() {

    //variables principales:
    //variables del archivo de PlatosOfrecidos.txt
    int codPlato[MAX_PLATOS],cantidadPlatos[MAX_PLATOS],numPlatos;
    double precioPlato[MAX_PLATOS],descuentoPlatos[MAX_PLATOS];
    //variables a completar:
    int atendidos[MAX_PLATOS]{},noAtendidos[MAX_PLATOS]{};
    double montoEsperado[MAX_PLATOS]{},montoBruto[MAX_PLATOS]{},
        montoRecibido[MAX_PLATOS]{};
    //variables del archivo de Clientes:
    int codClientes[MAX_CLIENTES],codDistritos[MAX_CLIENTES],numClientes;
    char tipoVehiculo[MAX_CLIENTES];
    double descuentoClientes[MAX_CLIENTES];

    LeerDatosArchivoPlatos("ArchivosDeDatos/PlatosOfrecidos.txt",
                codPlato,cantidadPlatos,precioPlato,descuentoPlatos,numPlatos);
    LeerDatosArchivoClientes("ArchivosDeDatos/Clientes.txt",
        codClientes,codDistritos,tipoVehiculo,descuentoClientes,numClientes);
    VerificarLecturaPlatos("ArchivosDeReportes/TestReporte.txt",
                codPlato,cantidadPlatos,precioPlato,descuentoPlatos,numPlatos);
    VerificarLecturaClientes("ArchivosDeReportes/TestClientes.txt",
        codClientes,codDistritos,tipoVehiculo,descuentoClientes,numClientes);
    ActualizarDatos("ArchivosDeDatos/RepartosARealizar.txt",
        codPlato,cantidadPlatos,precioPlato,descuentoPlatos,numPlatos,
        codClientes,codDistritos,tipoVehiculo,descuentoClientes,numClientes,
        atendidos,noAtendidos,montoEsperado,montoBruto,montoRecibido);
    OrdenarArreglos(codPlato,cantidadPlatos,precioPlato,descuentoPlatos,numPlatos,
        atendidos,noAtendidos,montoEsperado,montoBruto,montoRecibido);
    ImprimirReporte("ArchivosDeReportes/ReporteDeRelacionDePlatos.txt",
    codPlato,cantidadPlatos,precioPlato,descuentoPlatos,numPlatos,
    atendidos,noAtendidos,montoEsperado,montoBruto,montoRecibido);
    EliminarNoAtendidos0(codPlato,cantidadPlatos,precioPlato,descuentoPlatos,numPlatos,
        atendidos,noAtendidos,montoEsperado,montoBruto,montoRecibido);
    ImprimirReporte("ArchivosDeReportes/ReporteDePlatosConDeficit.txt",
    codPlato,cantidadPlatos,precioPlato,descuentoPlatos,numPlatos,
    atendidos,noAtendidos,montoEsperado,montoBruto,montoRecibido);
}