#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
#define MAX_MEDICOS 80
#define MAX_MEDICINAS 250

int main() {

    ifstream archMedicos("ArchivosDeDatos/Medicos.txt",ios::in);
    if (not archMedicos.is_open()) {
        cerr << "ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/Medicos.txt"<< endl;
        exit(1);
    }
    ifstream archMedicinas("ArchivosDeDatos/Medicinas.txt",ios::in);
    if (not archMedicinas.is_open()) {
        cerr << "ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/Medicinas.txt"<< endl;
        exit(1);
    }
    ifstream archCitas("ArchivosDeDatos/CitasMedicas.txt",ios::in);
    if (not archCitas.is_open()) {
        cerr << "ERROR EN LA APERTURA DEL ARCHIVO: "<<" ArchivosDeDatos/CitasMedicas.txt"<< endl;
        exit(1);
    }
    ofstream reporteIng("ArchivosDeReporte/ReporteDeIngresos.txt",ios::out);
    if (not reporteIng.is_open()) {
        cerr << "ERROR EN LA APERTURA DEL ARCHIVO: "<<" ArchivosDeReporte/ReporteDeIngresos.txt"<< endl;
        exit(1);
    }
    ofstream reporteMD("ArchivosDeReporte/ReporteDeMejoresMedicos.txt",ios::out);
    if (not reporteMD.is_open()) {
        cerr << "ERROR EN LA APERTURA DEL ARCHIVO: "<<" ArchivosDeReporte/ReporteDeMejoresMedicos.txt"<< endl;
        exit(1);
    }
    //variables principales
    //variables de Medicos:
    //del archivo:
    int codMedicos[MAX_MEDICOS],numMedicos;
    double tarifaMedicos[MAX_MEDICOS];
     //a completar:
    int pacientesConMedic[MAX_MEDICINAS]{},pacientesSinMedic[MAX_MEDICOS]{},
        totalPacientes[MAX_MEDICOS]{};
    double ingresosCitas[MAX_MEDICOS]{},ingresosPorMedicamentos[MAX_MEDICOS]{},
        totalIngresado[MAX_MEDICOS]{};
    bool eliminado[MAX_MEDICOS]{};
    //variables de Medicinas
    //del archivo:
    int codMedicinas[MAX_MEDICINAS],numMedicinas;
    double precioMedicinas[MAX_MEDICINAS];
    //a completar:
    int cantidadVendidas[MAX_MEDICINAS]{};
    double ingresossinDcto[MAX_MEDICINAS]{},descuentosSeg[MAX_MEDICINAS]{},
        totalIngresadoMedici[MAX_MEDICINAS]{};
    //funciones principales
    LecturaMedicos(archMedicos,codMedicos,tarifaMedicos,numMedicos);
    LecturaMedicinas(archMedicinas,codMedicinas,precioMedicinas,numMedicinas);
    TestMedicos(codMedicos,tarifaMedicos,numMedicos);
    TestMedicinas(codMedicinas,precioMedicinas,numMedicinas);
    CompletarDatos(archCitas,codMedicos,tarifaMedicos,numMedicos,pacientesConMedic,pacientesSinMedic,
        totalPacientes,ingresosCitas,ingresosPorMedicamentos,totalIngresado,
        codMedicinas,precioMedicinas,numMedicinas,cantidadVendidas,ingresossinDcto,descuentosSeg,
        totalIngresadoMedici);
    EmitiReporteIngresos(reporteIng,codMedicos,tarifaMedicos,numMedicos,pacientesConMedic,pacientesSinMedic,
        totalPacientes,ingresosCitas,ingresosPorMedicamentos,totalIngresado,
        codMedicinas,precioMedicinas,numMedicinas,cantidadVendidas,ingresossinDcto,descuentosSeg,
        totalIngresadoMedici,eliminado);
    EliminarMedicos(numMedicos,totalIngresado,eliminado);
    ImprimirMedicos(reporteMD,codMedicos,tarifaMedicos,numMedicos,pacientesConMedic,pacientesSinMedic,
        totalPacientes,ingresosCitas,ingresosPorMedicamentos,totalIngresado,eliminado);
    return 0;
}
