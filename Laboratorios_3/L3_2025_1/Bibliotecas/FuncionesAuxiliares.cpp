//
// Created by CompuCraft Lenovo i5 on 21/09/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 150
#define INTERLINEADO 20
#define NO_ENCONTRADO -1

//funciones Principales

void ImprimirEncabezadoReporte(ofstream &reporte) {
    reporte<<setw((MAX_CAR+24)/2)<<"MINISTERIO DE TRANSPORTE"<<endl;
    reporte<<setw((MAX_CAR+32)/2)<<"MULTAS IMPUESTAS A LAS COMPANIAS"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

void ProcesarImprimir(ofstream &reporte,ifstream &archEmpresas,
    ifstream &archTabla,ifstream &archInfrac) {
    int DNI,i=1;
    while (true) {
        archEmpresas>>DNI;
        if (archEmpresas.eof()) break;
        ImprimirEncabezadoCompania(reporte,archEmpresas,DNI,i);
        ProcesarImprimirInfracciones(reporte,archEmpresas,archTabla,archInfrac);
        i++;
    }
}


//funciones Secundarias

void ProcesarImprimirInfracciones(ofstream &reporte,ifstream &archEmpresas,ifstream &archTabla,
    ifstream &archInfrac) {
    char tipo;
    int placa,i=1;
    int N_Leves=0,N_Graves=0,N_MuyGraves=0;
    double monto_Leve=0,monto_Grave=0,monto_MuyGraves=0,pago_Total;
    archEmpresas>>ws;
    reporte<<"VEHICULOS INFRACCIONADOS:"<<endl;
    while (true) {
        LeerPlaca(archEmpresas,placa,tipo);
        reporte<<setw(4)<<i<<')';
        ProcesarVehiculo(reporte,archInfrac,archTabla,i,
            tipo,placa);
        i++;
        if (archEmpresas.get()=='\n')break;
    }
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    pago_Total=monto_Grave+monto_Leve+monto_MuyGraves;
    //ImprimirResumen(reporte);
}

void ProcesarVehiculo(ofstream &reporte,ifstream &archInfrac,ifstream &archTabla,int i,
    char tipo,int placa) {
    int fechaInfraccion,dd,placaComparar,codInfrac,j=1;
    char tipo_Comparar,tipoInfrac;
    archInfrac.clear();
    archInfrac.seekg(0,ios::beg);
    ImprimirEncabezadoInfracciones(reporte,tipo,placa);
    while (true) {
        archInfrac>>dd;
        if (archInfrac.eof())break;
        fechaInfraccion=LeerFechaIncompleta(archInfrac,dd);
        LeerPlaca(archInfrac,placaComparar,tipo_Comparar);
        if (placa==placaComparar and tipo==tipo_Comparar) {
            LeerCodInfracc(archInfrac,tipoInfrac,codInfrac);
            reporte<<setw(INTERLINEADO/2)<<j<<')'<<setw(4)<<' ';
            ImprimirInfraccion(reporte,archTabla,fechaInfraccion,
                tipoInfrac,codInfrac);
            j++;
        }
        else {
            //descartar linea
            while (archInfrac.get()!='\n');
        }
    }
}

void ImprimirInfraccion(ofstream &reporte,ifstream &archTabla,int fechaInfraccion,
               char tipoInfrac,int codInfrac) {
    ImprimirFecha(reporte,fechaInfraccion);
    reporte<<setw(INTERLINEADO)<<codInfrac;
    buscarInfraccion(reporte,archTabla,codInfrac,tipoInfrac);
}

void buscarInfraccion(ofstream &reporte,ifstream &archTabla,
    int codInfrac,char tipoInfrac) {
    int codComparar,validar;
    double multa;
    char tipoComparar;
    archTabla.clear();
    archTabla.seekg(0,ios::beg);
    while (true) {
        archTabla>>tipoComparar;
        if (archTabla.eof()) {
            validar=NO_ENCONTRADO;
            break;
        }
        archTabla>>codComparar;
        if (codComparar==codInfrac and tipoComparar==tipoInfrac) {
            ImprimirGravedad(reporte,tipoInfrac);
            archTabla>>multa;
            reporte<<setw(INTERLINEADO)<<multa;
            reporte<<setw(INTERLINEADO/2)<<' ';
            LeerImprimirTexto(reporte,archTabla,'\n',false,160);
            reporte<<endl;
            break;
        }
        else {
            //descarte de linea
            while (archTabla.get()!='\n');
        }
    }
    if (validar==NO_ENCONTRADO) {
        reporte<<"No se encontro esa infraccion"<<endl;
    }
}



void ImprimirGravedad(ofstream &reporte,char tipoInfrac) {
    if (tipoInfrac=='G') {
        reporte<<setw(INTERLINEADO)<<"GRAVE";
    }
    else {
        if (tipoInfrac=='L') {
            reporte<<setw(INTERLINEADO)<<"LEVE";
        }
        else {
            reporte<<setw(INTERLINEADO)<<"MUY GRAVE";
        }
    }
}

void ImprimirFecha(ofstream &reporte,int fechaInfraccion) {
    int dd,mm,aa;
    aa=fechaInfraccion/10000;
    fechaInfraccion=fechaInfraccion%10000;
    mm=fechaInfraccion/100;
    fechaInfraccion=fechaInfraccion%100;
    dd=fechaInfraccion;
    reporte<<setw(2)<<setfill('0')<<dd<<'/';
    reporte<<setw(2)<<setfill('0')<<mm<<'/';
    reporte<<aa<<setfill(' ');
}

void ImprimirEncabezadoInfracciones(ofstream &reporte,char tipo, int placa) {
    int placa1,placa2;
    placa1=placa/1000;
    placa2=placa%1000;
    reporte<<"PLACA: "<<tipo<<placa1<<'-'<<placa2;
    reporte<<setw(15)<<"TIPO: ";
    if (tipo=='P') {
        reporte<<"PEQUENO";
    }
    else {
        if (tipo=='M') {
            reporte<<"MEDIANO";
        }
        else {
            reporte<<"GRANDE";
        }
    }
    reporte<<endl;
    reporte<<setw(INTERLINEADO/2)<<"No.";
    reporte<<setw(INTERLINEADO)<<"FECHA";
    reporte<<setw(INTERLINEADO)<<"INFRACCION";
    reporte<<setw(INTERLINEADO)<<"GRAVEDAD";
    reporte<<setw(INTERLINEADO)<<"MULTA";
    reporte<<setw(INTERLINEADO)<<"DESCRIPCION"<<endl;

}

void LeerCodInfracc(ifstream &archInfrac,char &tipoInfrac,int &codInfrac) {
    archInfrac>>tipoInfrac>>codInfrac;
}

int LeerFechaIncompleta(ifstream &archInfrac,int dd) {
    int mm,aa;
    char car;
    archInfrac>>car>>mm>>car>>aa;
    return ComprimirFecha(dd,mm,aa);
}

int ComprimirFecha(int dd,int mm,int aa) {
    return aa*10000+mm*100+dd;
}

void LeerPlaca(ifstream &archEmpresas,int &placa,char &tipo) {
    int placa1,placa2;
    char car;
    archEmpresas>>tipo>>placa1>>car>>placa2;
    placa=placa1*1000+placa2;
}

void ImprimirEncabezadoCompania(ofstream &reporte,ifstream &archEmpresas,
    int DNI,int i) {
    reporte<<"COMPANIA No."<<setw(4)<<i<<endl;
    reporte<<"REPRESENTANTE LEGAL: ";
    LeerImprimirTexto(reporte,archEmpresas,' ',true,60);
    reporte<<"DNI: "<<setw(INTERLINEADO/2)<<DNI;
    reporte<<setw(INTERLINEADO)<<"DISTRITO: ";
    LeerImprimirTexto(reporte,archEmpresas,' ',false,20);
    reporte<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    //while (archEmpresas.get()!='\n');

}

void LeerImprimirTexto(ofstream &reporte,ifstream &archEmpresas,
    char delimitador,bool Mayuscula,int EspaciosBlanco) {
    char car;
    int Imprimir,j=0;
    archEmpresas>>ws;
    while (true) {
        archEmpresas.get(car);
        if (car==delimitador) break;
        if (Mayuscula) {
            if (car>='a' and car<='z') car-='a'-'A';
        }
        if ( not (car>='a' and car<='z') and not(car>='A' and car<='Z')) car=' ';
        reporte.put(car);
        j++;
    }
     Imprimir=EspaciosBlanco-j;
    ImprimirNVecesCar(reporte,' ',Imprimir,false);

}

void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto) {
    for(int i=0;i<size;i++) {
        reporte<<car;
    }
    if(salto) reporte<<endl;
}