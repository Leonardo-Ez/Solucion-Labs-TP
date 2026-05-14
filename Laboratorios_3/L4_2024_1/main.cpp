#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
int main() {
    //apertura de Archivos:
    ifstream archCitas("ArchivosDeDatos/CitasMedicas.txt",ios::in);
    if (not archCitas.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/CitasMedicas.txt"<<endl;
        exit(1);
    }

    ifstream archMedicinas("ArchivosDeDatos/Medicinas.txt",ios::in);
    if (not archMedicinas.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/Medicinas.txt"<<endl;
        exit(1);
    }
    ifstream archMedicos("ArchivosDeDatos/Medicos.txt",ios::in);
    if (not archMedicos.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/Medicos.txt"<<endl;
        exit(1);
    }
    ofstream reporte("ArchivosDeReportes/Reporte.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeReportes/Reporte.txt"<<endl;
        exit(1);
    }
    //formato de los punto flotante en el reporte:
    int cod_Mayor;
    double totalMayor;
    reporte<<fixed<<setprecision(2);
    //funciones principales:
    ImprimirEncabezadoReporte(reporte);
    ProcesarImprimirDatos(reporte,archCitas,archMedicinas,archMedicos,
        cod_Mayor,totalMayor);
    ImprimirResumenMasAporte(reporte,cod_Mayor,archMedicos,totalMayor);

}