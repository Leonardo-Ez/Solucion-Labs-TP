#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
int main() {
    //apertura de archivos:
    ifstream archivoCitas("ArchivosDeEntrada/CitasMedicas.txt",ios::in);
    if (not archivoCitas.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeEntrada/CitasMedicas.txt"<<endl;
        exit(1);
    }
    ifstream archivoMedicos("ArchivosDeEntrada/Medicos.txt",ios::in);
    if (not archivoMedicos.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeEntrada/Medicos.txt"<<endl;
        exit(1);
    }
    ofstream reporte("ArchivosDeReporte/Reporte.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeReporte/Reporte.txt"<<endl;
        exit(1);
    }
    //fin de apertura de archivos

    //funciones Principales:
    reporte<<fixed<<setprecision(2);
    imprimirEncabezado(reporte);
    procesarImprimirPacientes(reporte,archivoCitas,archivoMedicos);

}