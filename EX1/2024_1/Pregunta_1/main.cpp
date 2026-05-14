/*
 *  Nombres:Bonifacio Espinoza Hector Leonardo
 * Codigo:20232259
 * Descripcion: Programa que imprime el detalle de las citas por cada
 * paciente, usa como datos 4 archivos en formato .txt, el programa emite
 * el reporte: "ArchivoDeReportes/DetalleCitas.txt"
 *
 */

#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"
int main() {
    //apertura de archivos:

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

    ifstream archPacientes("ArchivosDeDatos/Pacientes.txt",ios::in);
    if (not archPacientes.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/Pacientes.txt"<<endl;
        exit(1);
    }

    ofstream reporte("ArchivoDeReportes/DetalleCitas.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivoDeReportes/DetalleCitas.txt"<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);

    //funciones principales:
    ImprimirEncabezado(reporte);
    ProcesarDatos(reporte,archPacientes,archMedicos,archMedicinas,archCitas);
}
