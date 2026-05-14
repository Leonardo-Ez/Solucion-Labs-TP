//
// Created by CompuCraft Lenovo i5 on 02/10/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 170
#define INTERLINEADO 20
#define NO_ENCONTRADO -1
//funciones principales:

void LeerDatosArchivoTablaInfrac(int *numCodInfrac,char *letraCodInfrac,
    double *multaInfra,int &numInfrac) {
    //apertura de archivo:
    ifstream archTabla("ArchivosDeDatos/TablaDeInfracciones.txt",ios::in);
    if (not archTabla.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO"<<"ArchivosDeDatos/TablaDeInfracciones.txt"<<endl;
        exit(1);
    }
    //variables auxiliares para la lectura de arreglos:
    int numCod;
    char letraCod;
    double multa;
    numInfrac=0;
    while (true) {
        //lectura de variables auxiliares:
        archTabla>>letraCod;
        if (archTabla.eof()) break;
        archTabla>>numCod>>multa;
        DescarteDeTexto(archTabla,'\n');
        //asignacion al arreglo:
        letraCodInfrac[numInfrac]=letraCod;
        multaInfra[numInfrac]=multa;
        numCodInfrac[numInfrac]=numCod;
        numInfrac++;
    }
}

void VerificarLecturaVariables(int *numCodInfrac,char *letraCodInfrac,
    double *multaInfra,int numInfrac) {
    //apertura del archivo:
    ofstream reporte("ArchivosDeReporte/TestArreglosTablaInfrac.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO"<<"ArchivosDeReporte/TestArreglosTablaInfrac.txt"<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    ImprimirEncabezadoTest(reporte);
    for (int i=0; i<numInfrac; i++) {
        reporte<<setw(INTERLINEADO)<<letraCodInfrac[i]<<numCodInfrac[i]<<
        setw(INTERLINEADO)<<multaInfra[i]<<endl;
    }

}

void LeerDatosInfraccionesCometidas(int *numCodInfrac,char *letraCodInfrac,
    double *multaInfra,int numInfrac,int *numCodPlaca,char *letraPlaca,int &numPlacas,
    int *cantidadPagadas,double *totalPagadas,int *cantidadPendientes,
    double *totalPendientes,int *masAntigua,int *totalCantidad,
    double *multasTotales) {
    //apertura de archivo:
    ifstream archTabla("ArchivosDeDatos/InfraccionesCometidas.txt",ios::in);
    if (not archTabla.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO"<<"ArchivosDeDatos/InfraccionesCometidas.txt"<<endl;
        exit(1);
    }
    //variables auxiliares
    int dd,fecha,placa,codInfrac,pos,asignar=0,pos2;
    char letraPla,letraInfrac;
    bool Pagado;
    numPlacas=0;
    while (true) {
        //lectura de variables auxiliares
        archTabla>>dd;
        if (archTabla.eof())break;
        fecha=leerFechaIncompleta(archTabla,dd);
        archTabla>>letraPla;
        placa=LeerPlaca(archTabla);
        pos=BusquedaInt(numCodPlaca,numPlacas,placa);
        if (pos==NO_ENCONTRADO) {
            numCodPlaca[numPlacas]=placa;
            letraPlaca[numPlacas]=letraPla;
            asignar=numPlacas;
            numPlacas++;
        }
        else {
            asignar=pos;
        }
        archTabla>>letraInfrac>>codInfrac;
        Pagado=VerficarPagado(archTabla);
        pos2=BusquedaInt(numCodInfrac,numInfrac,codInfrac);
        if (pos2!=NO_ENCONTRADO and letraInfrac==letraCodInfrac[pos]) {
            //asignacion a arreglos
            if (Pagado) {
                //acutalizar datos por pagado
                cantidadPagadas[asignar]++;
                totalPagadas[asignar]+=multaInfra[pos2];
            }
            else {
                //actualizar datos por no pagado
                cantidadPendientes[asignar]++;
                totalPendientes[asignar]+=multaInfra[pos2];
                masAntigua[asignar]=ProcesarFechaAntigua(masAntigua[asignar],fecha);
            }
            totalCantidad[asignar]++;
            multasTotales[asignar]+=multaInfra[pos2];
        }
    }
}

void OrdenarArreglos(int *numCodPlaca,char *letraPlaca,int numPlacas,
    int *cantidadPagadas,double *totalPagadas,int *cantidadPendientes,
    double *totalPendientes,int *masAntigua,int *totalCantidad,
    double *multasTotales) {
    for (int i = 0; i < numPlacas-1; i++) {
        for (int j = i+1; j < numPlacas; j++) {
            if ( letraPlaca[i]<letraPlaca[j]
                or (letraPlaca[i]==letraPlaca[j] and numCodPlaca[i]<numCodPlaca[j])) {
                CambiarInt(numCodPlaca[i],numCodPlaca[j]);
                CambiarChar(letraPlaca[i],letraPlaca[j]);
                CambiarInt(cantidadPagadas[i],cantidadPagadas[j]);
                CambiarDouble(totalPagadas[i],totalPagadas[j]);
                CambiarInt(cantidadPendientes[i],cantidadPendientes[j]);
                CambiarDouble(totalPendientes[i],totalPendientes[j]);
                CambiarInt(masAntigua[i],masAntigua[j]);
                CambiarInt(totalCantidad[i],totalCantidad[j]);
                CambiarDouble(multasTotales[i],multasTotales[j]);
            }
        }
    }
}

void ImprimirReporte(int *numCodPlaca,char *letraPlaca,int numPlacas,
    int *cantidadPagadas,double *totalPagadas,int *cantidadPendientes,
    double *totalPendientes,int *masAntigua,int *totalCantidad,
    double *multasTotales) {
    //apertura de archivo:
    ofstream reporte("ArchivosDeReporte/Reporte.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO"<<"ArchivosDeReporte/Reporte.txt"<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    int totalPagado=0,totalSinPago=0;
    double totalPagoMonto=0,totalSinPagoMonto=0;
    int cantidadTotal=0;
    double totalMonto=0;
    ImprimirEncabezado(reporte);
    for (int i=0;i<numPlacas;i++) {
        reporte<<setw(3)<<setfill('0')<<i+1<<')'<<setfill(' ');
        reporte<<setw(INTERLINEADO-7)<<letraPlaca[i]<<numCodPlaca[i]/1000
        <<'-'<<numCodPlaca[i]%1000;
        reporte<<setw(INTERLINEADO-7)<<cantidadPagadas[i];
        totalPagado+=cantidadPagadas[i];
        reporte<<setw(INTERLINEADO)<<totalPagadas[i];
        totalPagoMonto+=totalPagadas[i];
        reporte<<setw(INTERLINEADO)<<cantidadPendientes[i];
        totalSinPago+=cantidadPendientes[i];
        reporte<<setw(INTERLINEADO)<<totalPendientes[i];
        totalSinPagoMonto+=totalPendientes[i];
        reporte<<setw(INTERLINEADO/2)<<' ';
        ImprimirFecha(reporte,masAntigua[i]);
        reporte<<setw(INTERLINEADO)<<totalCantidad[i];
        cantidadTotal+=totalCantidad[i];
        reporte<<setw(INTERLINEADO)<<multasTotales[i]<<endl;
        totalMonto+=multasTotales[i];
    }
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<"TOTALES";
    reporte<<setw(INTERLINEADO+12)<<totalPagado;
    reporte<<setw(INTERLINEADO-2)<<totalPagoMonto;
    reporte<<setw(INTERLINEADO)<<totalSinPago;
    reporte<<setw(INTERLINEADO)<<totalSinPagoMonto;
    reporte<<setw(INTERLINEADO)<<' ';
    reporte<<setw(INTERLINEADO)<<cantidadTotal;
    reporte<<setw(INTERLINEADO)<<totalMonto<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

//funciones secundarias:
void CambiarDouble(double &cambio2,double &cambio1) {
    double aux;
    aux=cambio1;
    cambio1=cambio2;
    cambio2=aux;
}

void CambiarChar(char &cambio2,char &cambio1) {
    char aux;
    aux=cambio1;
    cambio1=cambio2;
    cambio2=aux;
}

void CambiarInt(int &cambio2,int &cambio1) {
    int aux;
    aux=cambio1;
    cambio1=cambio2;
    cambio2=aux;
}
void ImprimirFecha(ofstream &reporte,int fecha) {
    int dd,mm,aa;
    if (fecha==0) {
        reporte<<setw(10)<<setfill('-')<<'-'<<setfill(' ');
    }
    else {
        aa=fecha/10000;
        fecha=fecha%10000;
        mm=fecha/100;
        fecha=fecha%100;
        dd=fecha;
        reporte<<setw(2)<<setfill('0')<<dd<<'/';
        reporte<<setw(2)<<setfill('0')<<mm<<'/';
        reporte<<setw(4)<<setfill('0')<<aa<<setfill(' ');
    }
}
void ImprimirEncabezado(ofstream &reporte) {
    reporte<<setw((MAX_CAR+25)/2)<<"MINISTERIO DE TRANSPORTES"<<endl;
    reporte<<setw((MAX_CAR+45)/2)<<"LISTADO DE INFRACCIONES TOTALIZADAS POR PLACA"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw(INTERLINEADO*2 + 12)<<"MULTAS PAGADAS"<<
        setw(INTERLINEADO*2 +13)<<"MULTAS PENDIENTES"<<
        setw(INTERLINEADO*2 + 10)<<"MULTAS TOTALES"<<endl;
    reporte<<setw(INTERLINEADO)<<"PLACA";
    reporte<<setw(INTERLINEADO)<<"CANTIDAD";
    reporte<<setw(INTERLINEADO-5)<<"TOTAL";
    reporte<<setw(INTERLINEADO+6)<<"CANTIDAD";
    reporte<<setw(INTERLINEADO-5)<<"TOTAL";
    reporte<<setw(INTERLINEADO)<<"MAS ANTIGUA";
    reporte<<setw(INTERLINEADO)<<"CANTIDAD";
    reporte<<setw(INTERLINEADO)<<"TOTAL"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto) {
    for (int i=0;i<size;i++) {
        reporte<<car;
    }
    if (salto) reporte<<endl;
}

int ProcesarFechaAntigua(int masAntigua,int fecha) {
    if (masAntigua==0) {
        return fecha;
    }
    else {
        if (masAntigua>fecha) {
            return fecha;
        }
    }
    return masAntigua;
}

int BusquedaInt(int *numCodPlaca,int numPlacas,int placa) {
    for (int i=0;i<numPlacas;i++) {
        if (placa==numCodPlaca[i]) return i;
    }
    return NO_ENCONTRADO;
}

bool VerficarPagado(ifstream &archTabla) {

    if (archTabla.get()=='\n') {
        return false;
    }
    else {
        DescarteDeTexto(archTabla,'\n');
        return true;
    }
}

int LeerPlaca(ifstream &archTabla) {
    int placa1,placa2;
    char car;
    archTabla>>placa1>>car>>placa2;
    return placa1*1000+placa2;
}

int leerFechaIncompleta(ifstream &arch,int dd) {
    int mm,aa;
    char car;
    arch>>car>>mm>>car>>aa;
    return ComprimirFecha(dd,mm,aa);
}

int ComprimirFecha(int dd,int mm,int aa) {
    return aa*10000+mm*100+dd;
}

void DescarteDeTexto(ifstream &archTabla,char delimitador) {
    archTabla>>ws;
    while (archTabla.get()!=delimitador);
}

void ImprimirEncabezadoTest(ofstream &reporte) {
    reporte<<setw(INTERLINEADO+4)<<"CODIGO"<<
        setw(INTERLINEADO)<<"MULTA"<<endl;
}