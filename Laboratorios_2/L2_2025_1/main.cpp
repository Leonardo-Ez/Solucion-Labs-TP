#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Biblioteca/FuncionesAuxiliares.h"
int main() {
 //apertura de alos archivos de entrada y el reporte
    ifstream archCometidas("ArchivosDeDatos/InfraccionesCometidas.txt",ios::in);
    if (not archCometidas.is_open()) {
        cout<<"OCURRIO UN ERROR CON LA APERTURA DEL ARCHIVO: "<<"InfraccionesCometidas.txt";
    }
    ifstream archInfrac("ArchivosDeDatos/InfraccionesDeTransito.txt",ios::in);
    if (not archInfrac.is_open()) {
        cout<<"OCURRIO UN ERROR CON LA APERTURA DEL ARCHIVO: "<<"InfraccionesDeTransito.txt";
    }
    ofstream reporte("ArchivosDeReportes/Reporte.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"OCURRIO UN ERROR EN LA APERTURA DEL ARCHIVO: "<<"Reporte.txt";
    }
    //variables principales(las que se usarán para el resumen final)
    int n_faltasLeves=0,n_faltasGraves=0,n_faltasMuyGraves=0;
    double montoLeves=0,montoGraves=0,montoMuyGraves=0,montoTotal;
    int dni_Mayor=0,dni_Menor=999999999;
    double pago_mayor=0,pago_menor=9999999999;
    //formato de decimales
    reporte << fixed << setprecision(2);
    //funciones principales:
    ImprimirEncabezado(reporte);
    ProcesarCompanias(reporte,archCometidas,archInfrac,n_faltasLeves,
                n_faltasGraves,n_faltasMuyGraves,montoLeves,montoGraves,
                montoMuyGraves,dni_Mayor,dni_Menor,pago_mayor,pago_menor);
    montoTotal=montoGraves+montoLeves+montoMuyGraves;
    ImprimirResumen(reporte,n_faltasLeves,n_faltasGraves,n_faltasMuyGraves,montoLeves,montoGraves,
                montoMuyGraves,dni_Mayor,dni_Menor,pago_mayor,pago_menor,montoTotal);

    return 0;
}
/*
* void ImprimirResumen(ofstream &reporte,int n_faltasLeves,int n_faltasGraves,int n_faltasMuyGraves,double montoLeves,double montoGraves,
                double montoMuyGraves,int dni_Mayor,int dni_Menor,double pago_mayor,
                double pago_menor,double montoTotal);
 */