//
// Created by CompuCraft Lenovo i5 on 25/09/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define NO_ENCONTRADO -1
#define MAX_CAR 170
#define INTERLINEADO 20
//funciones principales
void LeerEmpresasRegistradas(ifstream &archEmpresas,int *arrDNI,
    int &numEmpresas) {
    int DNI,i=0;
    while (true) {
        archEmpresas >> DNI;
        if (archEmpresas.eof())break;
        arrDNI[i] = DNI;
        descarteDeLinea(archEmpresas);
        i++;
    }
    numEmpresas=i;
}

void LeerInfracciones(ifstream &archInfrac,char *letraCodInfrac,
    int *numCodInfrac,double *multaInfrac,int &numInfracc) {
    char letra;
    int codigo;
    double multa;
    numInfracc=0;
    while (true) {
        archInfrac >> letra;
        if (archInfrac.eof())break;
        archInfrac >> codigo>>multa;
        descarteDeLinea(archInfrac);
        letraCodInfrac[numInfracc]=letra;
        numCodInfrac[numInfracc]=codigo;
        multaInfrac[numInfracc]=multa;
        numInfracc++;
    }
}
void leerPlacas(ifstream &archPlacas,
    int *DNIPlacas,int *Placas,char *letraPlacas,int &numPlacas) {
    int Dni,placa;
    char letra;
    numPlacas=0;
    while (true) {
        archPlacas >> Dni;
        if (archPlacas.eof())break;
        archPlacas >>letra;
        placa=leerPlaca(archPlacas);
        DNIPlacas[numPlacas]=Dni;
        Placas[numPlacas]=placa;
        letraPlacas[numPlacas]=letra;
        numPlacas++;
    }
}



void ActualizarDatos(ifstream &archInfrac,
                     int *arrDNI,int *cantidadLeves,int *cantidadGraves,
                     int *cantidadMuyGraves,int numEmpresas,double *totalLeves,double *totalGraves,
                     double *totalMuyGraves,char *letraCodInfrac,int *numCodInfrac,
                     double *multaInfrac,double *montoTotal,int *cantidadInfrac,
                     int numInfracc,int *DNIPlacas,int *Placas,char *letraPlacas,
                     int numPlacas) {
    int dd,numPlaca,numInfrac,pos,pos2,pos3;
    char letraPlaca,letraInfrac;
    while (true) {
        archInfrac >> dd;
        if (archInfrac.eof())break;
        DescarteDeFecha(archInfrac);
        archInfrac >> letraPlaca;
        numPlaca=leerPlaca(archInfrac);
        archInfrac>>letraInfrac>>numInfrac;
        pos3=BusquedaInt(numCodInfrac,numInfracc,numInfrac);
        if (pos3!=NO_ENCONTRADO) {
            CompletarDatosEmpresas(arrDNI, cantidadLeves, cantidadGraves, cantidadMuyGraves, numEmpresas, totalLeves, totalGraves,
                                   totalMuyGraves, multaInfrac, DNIPlacas, Placas, numPlacas, numPlaca, pos, pos2, pos3,
                                   letraInfrac);
            cantidadInfrac[pos3]++;
            //actualizamos en cada ronda
            montoTotal[pos3]=cantidadInfrac[pos3]*multaInfrac[pos3];
        }
    }
}



void ImprimirReporte(ofstream &reporte,int *arrDNI,int *cantidadLeves,int *cantidadGraves,
                     int *cantidadMuyGraves,int numEmpresas,double *totalLeves,double *totalGraves,
                     double *totalMuyGraves,char *letraCodInfrac,int *numCodInfrac,
                     double *multaInfrac,double *montoTotal,int *cantidadInfrac,
                     int numInfracc,int *DNIPlacas,int *Placas,char *letraPlacas,
                     int numPlacas) {
    reporte<<fixed<<setprecision(2);
    ImprimirEncabezado(reporte);
    ImprimirEmpresas(reporte, arrDNI, cantidadLeves, cantidadGraves,
                     cantidadMuyGraves, numEmpresas, totalLeves,
                     totalGraves, totalMuyGraves);
    ImprimirMultasPorInfraccion(reporte, letraCodInfrac, numCodInfrac, multaInfrac, montoTotal, cantidadInfrac, numInfracc);



}

//funciones secundarias
void ImprimirMultasPorInfraccion(ofstream &reporte,
    char *letraCodInfrac, int *numCodInfrac,
    double *multaInfrac, double *montoTotal,
    int *cantidadInfrac, int numInfracc) {
    ImprimirEncabezadoMultas(reporte);
    int totalCantidad=0;
    double total=0;
    for (int i=0;i<numInfracc;i++) {
        reporte<<setw(INTERLINEADO*3)<<numCodInfrac[i];
        ImprimirGravedad(reporte, letraCodInfrac[i]);
        reporte<<setw(INTERLINEADO)<<multaInfrac[i];
        reporte<<setw(INTERLINEADO)<<cantidadInfrac[i];
        reporte<<setw(INTERLINEADO)<<montoTotal[i]<<endl;
        totalCantidad+=cantidadInfrac[i];
        total+=montoTotal[i];
    }
    ImprimirNVecesCar(reporte,'-',MAX_CAR);
    reporte<<setw(INTERLINEADO*3)<<"TOTAL: ";
    reporte<<setw(INTERLINEADO*3)<<totalCantidad;
    reporte<<setw(INTERLINEADO)<<total<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR);
}
void ImprimirGravedad(ofstream &reporte, char letraCodInfrac) {
    if (letraCodInfrac=='L') {
        reporte<<setw(INTERLINEADO)<<"   LEVE  ";
    }
    else {
        if (letraCodInfrac=='G') {
            reporte<<setw(INTERLINEADO)<<"  GRAVE  ";
        }
        else {
            reporte<<setw(INTERLINEADO)<<"MUY GRAVE";
        }
    }
}
void ImprimirEncabezadoMultas(ofstream &reporte) {
    ImprimirNVecesCar(reporte,'/',MAX_CAR);
    reporte<<setw((MAX_CAR+31)/2)<<"MULTAS IMPUESTAS POR INFRACCION"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR);
    reporte<<setw(INTERLINEADO*3)<<"CODIGO"<<
            setw(INTERLINEADO)<<"GRAVEDAD"<<
            setw(INTERLINEADO)<<"MULTA"<<
            setw(INTERLINEADO+4)<<"CANTIDAD"<<
            setw(INTERLINEADO-1)<<"MONTO TOTAL"<<endl;
}
void ImprimirEmpresas(ofstream &reporte, int *arrDNI, int *cantidadLeves, int *cantidadGraves,
    int *cantidadMuyGraves, int numEmpresas, double *totalLeves,
    double *totalGraves, double *totalMuyGraves) {
    for (int i=0;i<numEmpresas;i++) {
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        ImprimirEncabezadoCompania(reporte, arrDNI, i);
        reporte<<setw(INTERLINEADO/2 + 7)<<cantidadLeves[i]<<
                setw(INTERLINEADO)<<totalLeves[i]<<
                setw(INTERLINEADO)<<cantidadGraves[i]<<
                setw(INTERLINEADO)<<totalGraves[i]<<
                setw(INTERLINEADO)<<cantidadMuyGraves[i]<<
                setw(INTERLINEADO)<<totalMuyGraves[i]<<
                setw(INTERLINEADO)<<cantidadMuyGraves[i]+cantidadGraves[i]+cantidadLeves[i]<<
                setw(INTERLINEADO)<<totalMuyGraves[i]+totalGraves[i]+totalLeves[i]<<endl;
    }
}
void ImprimirEncabezadoCompania(ofstream &reporte, int *arrDNI, int i) {
    reporte<<"COMPANIA No "<<i+1<<" DNI DEL REPRESENTANTE LEGAL:";
    reporte<<setw(15)<<arrDNI[i]<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR);
    reporte<<"MULTAS IMPUESTAS A LA COMPANIA: "<<endl;
    reporte<<setw(INTERLINEADO*2-14)<<"LEVES"<<
            setw(INTERLINEADO*2)<<"GRAVES"<<
            setw(INTERLINEADO*2)<<"MUY GRAVES"<<
            setw(INTERLINEADO*2)<<"TOTALES"<<endl;
    reporte<<setw(INTERLINEADO)<<"CANTIDAD"<<
            setw(INTERLINEADO)<<"TOTAL DE MULTAS"<<
            setw(INTERLINEADO)<<"CANTIDAD"<<
            setw(INTERLINEADO)<<"TOTAL DE MULTAS"<<
            setw(INTERLINEADO)<<"CANTIDAD"<<
            setw(INTERLINEADO)<<"TOTAL DE MULTAS"<<
            setw(INTERLINEADO)<<"EN CANTIDAD"<<
            setw(INTERLINEADO)<<"EN MULTAS"<<endl;
}

void ImprimirEncabezado(ofstream &reporte) {
    reporte<<setw((MAX_CAR+24)/2)<<"MINISTERIO DE TRANSPORTE"<<endl;
    reporte<<setw((MAX_CAR+32)/2)<<"MULTAS IMPUESTAS A LAS COMPANIAS"<<endl;

}

void ImprimirNVecesCar(ofstream &reporte,char car,int size) {
    for (int i=0;i<size;i++) {
        reporte<<car;
    }
    reporte<<endl;
}

void CompletarDatosEmpresas(int *arrDNI, int *cantidadLeves, int *cantidadGraves,
    int *cantidadMuyGraves, int numEmpresas, double *totalLeves,
    double *totalGraves, double *totalMuyGraves, double *multaInfrac,
    int *DNIPlacas, int *Placas, int numPlacas, int numPlaca,
    int pos, int pos2, int pos3, char letraInfrac) {
    pos=BusquedaInt(Placas,numPlacas,numPlaca);
    if (pos!=NO_ENCONTRADO) {
        pos2=BusquedaInt(arrDNI,numEmpresas,DNIPlacas[pos]);
        if (pos2!=NO_ENCONTRADO) {
            if (letraInfrac=='L') {
                cantidadLeves[pos2]++;
                totalLeves[pos2]+=multaInfrac[pos];
            }
            else {
                if (letraInfrac=='G') {
                    cantidadGraves[pos2]++;
                    totalGraves[pos2]+=multaInfrac[pos3];
                }
                else {
                    cantidadMuyGraves[pos2]++;
                    totalMuyGraves[pos2]+=multaInfrac[pos3];
                }
            }
        }
    }
}

int BusquedaInt(int *busqueda,int size,int aBuscar) {
    for (int i=0;i<size;i++) {
        if (busqueda[i]==aBuscar) return i;
    }
    return NO_ENCONTRADO;
}

int leerPlaca(ifstream &archInfrac) {
    char car;
    int placa1,placa2;
    archInfrac >> placa1>>car>>placa2;
    return placa1*1000+placa2;
}
void DescarteDeFecha(ifstream &archInfrac) {
    int mm,aa;
    char car;
    archInfrac >> car>>mm>>car>>aa;
}

void descarteDeLinea(ifstream &arch) {
    while (arch.get()!='\n');
}