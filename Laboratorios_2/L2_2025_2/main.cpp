/*
 *Nombre: Hector Leonardo Bonifacio Espinoza
 *Codigo: 20232259
 * Descripción:Programa que Emite un reporte De canales en la plataforma Twitch
 * el programa extrae los datos de un archivo que contiene informacion sobre cada canal y sus streams
 */
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "Bibliotecas/FuncionesAuxiliares.h"

int main() {
    //apertura de archivos
    ifstream Archivo("ArchivosDeEntrada/twitchdataTP.txt",ios::in);
    if (not Archivo.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO:"<<"twitchdataTP.txt";
        exit(1);
    }
    ofstream Reporte("ArchivosDeReporte/Reporte.txt",ios::out);
    if (not Reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"Reporte.txt"<<endl;
        exit(1);
    }
    Reporte<<fixed<<setprecision(2);
    //ejecucion del programa:
    int cantidadStreams=0,duracionTotal=0,numCod;
    double IngresosTotales=0,ingresosMayores=0;
    char letraCod;
    ImprimirEncabezado(Reporte);
    ProcesarDatos(Archivo,Reporte,cantidadStreams,duracionTotal,IngresosTotales,
        letraCod,numCod,ingresosMayores);
    ImprimirResumenFinal(Reporte,cantidadStreams,duracionTotal,IngresosTotales,
        letraCod,numCod,ingresosMayores);





}