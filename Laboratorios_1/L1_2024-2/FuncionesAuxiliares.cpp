//
// Created by CompuCraft Lenovo i5 on 20/08/2025.
//
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
#include  "FuncionesAuxiliares.h"
#define MAX_CAR 188
int leerfecha(ifstream &Arch) {
    int dd,mm,aa,fecha;
    char car;
    Arch>>dd>>car>>mm>>car>>aa>>car;
    fecha=dd*1000000+mm*10000+aa;
    return fecha;
}

void descomprimirfecha(ofstream &Arch,int fecha) {
    int dd,mm,aa;
    dd=fecha/1000000;
    fecha=fecha%1000000;
    mm=fecha/10000;
    fecha=fecha%10000;
    aa=fecha;
    Arch<<dd<<'/'<<mm<<'/'<<aa;
}

void ImprimirEncabezado(ofstream &ArchReporte,int fecha) {
    ArchReporte<<setw((MAX_CAR+38)/2)<<"EMPRESA DE REPARTOS A DOMICILIO TP S.A."<<endl;
    ArchReporte<<setw((MAX_CAR+19)/2)<<"FECHA DE LOS REPARTOS: ";
    descomprimirfecha(ArchReporte,fecha);

}

void ImprimirCaracterNVeces(ofstream &ArchReporte,int size,char car,
    bool salto) {
    for (int i=0;i<size;i++) {
        ArchReporte<<car;
    }
    if (salto) {
        ArchReporte<<endl;
    }
}

void leerImprimirTexto(ofstream &ArchReporte,ifstream &Arch,int size,
    char delimitador) {
    char car;
    int espaciosBlanco;
    Arch>>ws;
    while (true) {
        Arch.get(car);
        if (car==delimitador) break;
        ArchReporte.put(car);
        espaciosBlanco++;
    }
    for (int i=0;i<espaciosBlanco;i++) {
        ArchReporte.put(' ');
    }
}

void imprimirEncabezadoRuta(ofstream &ArchReporte) {
    ArchReporte<<setw(30)<<"HORA INI"<<setw(20)<<"HORA FIN"
    <<setw(20)<<"VELOCIDAD"<<setw(20)<<"DISTANCIA"<<setw(40)<<"PUNTO DE PARTIDA (X,Y)"<<
        setw(20)<<"PUNTO DE LLEGADA (X,Y)"<<setw(30)<<"DISTANCIA ACUMULADA"<<setw(30)<<"PAGO POR ENVIO"<<endl;

}

void leerHora(int &hh,int &mm,int &ss,ifstream &Arch) {
    char car;
    Arch>>hh>>car>>mm>>car>>ss;
}

void leerDireccion(int &gg,int &min,int &seg,ifstream &Arch) {
    char car;
    Arch>>gg>>car>>min>>car>>seg;
}

void imprimir_Hora(int hh_in,int mm_in,int ss_in,ofstream &ArchReporte) {
    char car=':';
    ArchReporte<<hh_in<<car<<mm_in<<car<<ss_in<<"   ";
}

double CalcularTiempo(int hh,int mm,int ss) {
    return hh*3600+mm*60+ss;
}

double comprimirDireccion(int gg,int min,int seg) {
    return gg+(double)min/60+(double)seg/36000;
}

double calcularPago(double distancia) {
    if (distancia<10.5) {
        return distancia*8.5;
    }
    else {
        if (distancia<20.5) {
            return distancia*17.75;
        }
        else {
            if (distancia<35.5) {
                return distancia*29.85;
            }
            else {
                return distancia*45.69;
            }
        }
    }
}