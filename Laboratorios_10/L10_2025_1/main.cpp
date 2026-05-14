#include <iostream>
#include <iomanip>
#include <fstream>

#include "Bibliotecas/Nodo.h"
using namespace std;
#include <cstring>
#include "Bibliotecas/FuncionesAuxiliares.h"

int main() {
    struct Nodo *cabeza=nullptr;
    LeerDatosArchivoCuentas("ArchivosDeDatos/CuentasBancarias.csv",
        cabeza);
    LeerDatosArchivoMovimiento("ArchivosDeDatos/MovimientosDeCuentas.csv",
        cabeza);
    EmitirReporte("ArchivosDeReporte/ReporteDeSaldos.txt",
                  cabeza);
    EliminarSaldosFinalesPositivos(cabeza);
    EmitirReporte("ArchivosDeReporte/ReporteDeCuentasQueSeCierran.txt",
                  cabeza);
    return 0;
}
