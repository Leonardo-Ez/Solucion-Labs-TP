//
// Created by CompuCraft Lenovo i5 on 01/10/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define INTERLINEADO 20
#define MAX_CAR 150
#define NO_PAGO 0
//funciones principales
void ImprimirEncabezado(ofstream &reporte) {
    reporte<<setw((MAX_CAR+24)/2)<<"MINISTERIO DE TRANSPORTE"<<endl;
    reporte<<setw((MAX_CAR+39)/2)<<"LISTADO DE ESTADO DE MULTAS DE COMPANIA"<<endl;

}



void ProcesarDatos(ofstream &reporte,ifstream &archCometidas,
                   ifstream &archEmpresas,ifstream &archPlacas,ifstream &archTabla) {
    int i=1,DNI;
    double totalCompania=0,totalSinPago=0;
    while (true) {
        archEmpresas>>DNI;
        if (archEmpresas.eof()) break;
        ImprimirEncabezadoCompania(reporte, archEmpresas, i, DNI);
        ProcesarPlaca(reporte, archCometidas,
            archTabla,archPlacas, DNI,totalCompania,totalSinPago);
        ImprimirResumenCompania(reporte,totalCompania,totalSinPago);
        totalCompania=0;
        totalSinPago=0;
        i++;
    }
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}


//funciones secundarias:
void ImprimirResumenCompania(ofstream &reporte,double totalCompania,
    double totalSinPago) {
    reporte<<"TOTAL MULTAS PAGADAS POR LA COMPANIA: "<<totalCompania<<endl;
    reporte<<"TOTAL MULTAS PENDIENTES DE PAGO POR LA COMPANIA:"<<totalSinPago<<endl;
}
void ProcesarPlaca(ofstream &reporte, ifstream &archCometidas,ifstream &archTabla,
    ifstream &archPlacas, int DNI,double &totalCompania,
    double &totalSinPago) {
    int j=1,numPlaca,DNIcomp;
    char letraPlaca;
    archPlacas.clear();
    archPlacas.seekg(0,ios::beg);
    while (true) {
        archPlacas>>DNIcomp;
        if (archPlacas.eof())break;
        if (DNIcomp==DNI) {
            archPlacas>>letraPlaca;
            numPlaca=LeerPlaca(archPlacas);
            ImprimirEncabezadoPlaca(reporte, j, numPlaca, letraPlaca);
            //para los pagados:

            ProcesarInfracciones(reporte,archCometidas,archTabla,letraPlaca,
                numPlaca,true,totalCompania,totalSinPago);
            //para los no pagados
            ProcesarInfracciones(reporte,archCometidas,archTabla,letraPlaca,
                numPlaca,false,totalCompania,totalSinPago);
            j++;
        }
        else {
            //descarte de linea
            while (archPlacas.get()!='\n');
        }
    }

}

void ImprimirEncabezadoPagado(ofstream &reporte,bool pagado) {
    int n=7;
    reporte<<"No.";
    reporte<<setw(INTERLINEADO)<<"FECHA";
    if (pagado) {
        reporte<<setw(INTERLINEADO+7)<<"FECHA DE PAGO";
        n=0;
    }
    reporte<<setw(INTERLINEADO+4+n)<<"INFRACCION";
    reporte<<setw(INTERLINEADO-6)<<"GRAVEDAD";
    reporte<<setw(INTERLINEADO)<<"MULTA";
    reporte<<setw(INTERLINEADO)<<"DESCRIPTION"<<endl;


}

void ProcesarInfracciones(ofstream &reporte,ifstream &archCometidas,
    ifstream &archTabla,char letraPlaca,int numPlaca,bool pagado,
    double &totalCompania,double &totalSinPago) {

    int dd,fecha,numComp,numInfrac,fechaPago=0,i=0;
    char letraComp,letrInfrac;
    double sumaMultas=0;
    bool imprimir;
    archCometidas.clear();
    archCometidas.seekg(0,ios::beg);
    ImprimirEncabezadoPagado(reporte,pagado);
    while (true) {
        archCometidas>>dd;
        if (archCometidas.eof())break;
        fecha=LeerFechaIncompleta(archCometidas,dd);
        archCometidas>>letraComp;
        numComp=LeerPlaca(archCometidas);
        if (letraComp==letraPlaca and numPlaca==numComp) {
            archCometidas>>letrInfrac>>numInfrac;

            fechaPago=ProcesarPagado(archCometidas);
            imprimir=false;
            if (pagado) {
                if (fechaPago!=0) {
                    imprimir=true;
                    i++;
                }
            }
            else {
                if (fechaPago==0) {
                    imprimir=true;
                    i++;
                }
            }
            ImprimirDatos(reporte,archTabla,fechaPago,fecha,
                        numInfrac,letrInfrac,sumaMultas,pagado,i,imprimir);
        }
        else {
            //descarte de linea;
            while (archCometidas.get()!='\n');
        }
    }
    reporte<<"TOTAL DE MULTAS";
    if (pagado) {
        reporte<<"PAGADAS: ";
    }
    else {
        reporte<<"PENDIENTES DE PAGO: ";
        totalSinPago+=sumaMultas;
    }
    totalCompania+=sumaMultas;
    reporte<<sumaMultas<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
}

void ImprimirDatos(ofstream &reporte,ifstream &archTabla,
    int fechaPago,int fecha,int numInfrac,char letrInfrac,
    double &sumaMultas,bool pagado,int i,bool imprimir) {
    double Multa;
    if (imprimir) {
        reporte<<setw(7)<<" "<<setw(2)<<setfill('0')
            <<i<<setfill(' ')<<')';
        reporte<<setw(INTERLINEADO/2)<<' ';
        ImprimirFecha(reporte,fecha);
        if (pagado) {
            reporte<<setw(INTERLINEADO/2)<<' ';
            ImprimirFecha(reporte,fechaPago);
        }
        reporte<<setw(INTERLINEADO)<<numInfrac;
        ImprirmiGravedas(reporte,letrInfrac);
        BuscarImprimirInfraccion(reporte,archTabla,
            numInfrac,letrInfrac,Multa);
        sumaMultas+=Multa;
    }

}

void BuscarImprimirInfraccion(ofstream &reporte,ifstream &archTabla,
    int numInfrac,char letraInfrac,double &Multa) {
    char letraComp;
    int numComp;
    archTabla.clear();
    archTabla.seekg(0,ios::beg);
    while (true) {
        archTabla>>letraComp;
        if (archTabla.eof()) {
            reporte<<setw(INTERLINEADO/2)<<' ';
            reporte<<"No se encontro esta infraccion"<<endl;
            Multa=0;
            break;
        }
        archTabla>>numComp;
        if (numComp==numInfrac and letraInfrac==letraComp) {
            archTabla>>Multa;
            reporte<<setw(INTERLINEADO)<<Multa;
            reporte<<setw(INTERLINEADO/2)<<' ';
            LeerImprimirNombre(reporte,archTabla,'\n',160,false);
            reporte<<endl;
            break;
        }
        else {
            //descarte de linea
            while (archTabla.get()!='\n');
        }
    }
}

void ImprirmiGravedas(ofstream &reporte,char letrInfrac) {
    if (letrInfrac=='G') {
        reporte<<setw(INTERLINEADO)<<"  GRAVE  ";
    }
    if (letrInfrac=='L') {
        reporte<<setw(INTERLINEADO)<<"   LEVE   ";
    }
    if (letrInfrac=='M') {
        reporte<<setw(INTERLINEADO)<<"MUY GRAVE";
    }
}

void ImprimirFecha(ofstream &reporte,int fecha) {
    int dd,mm,aa;
    aa=fecha/10000;
    fecha=fecha%10000;
    mm=fecha/100;
    fecha=fecha%100;
    dd=fecha;
    reporte<<setw(2)<<setfill('0')<<dd<<'/';
    reporte<<setw(2)<<setfill('0')<<mm<<'/';
    reporte<<setfill(' ')<<aa;
}

int ProcesarPagado(ifstream &archCometidas) {
    char car;
    while (true) {
        archCometidas.get(car);
        if (car=='\n') {
            return NO_PAGO;
            break;
        }
        if (car=='P') {
            return LeerFecha(archCometidas);
        }
    }
}

int LeerFecha(ifstream &archCometidas) {
    char car;
    int dd,mm,aa;
    archCometidas>>dd>>car>>mm>>car>>aa;
    return ComprimirFecha(dd,mm,aa);
}
int LeerFechaIncompleta(ifstream &archCometidas,int dd) {
    int mm,aa;
    char car;
    archCometidas>>car>>mm>>car>>aa;
    return ComprimirFecha(dd,mm,aa);
}

int ComprimirFecha(int dd,int mm,int aa) {
    return aa*10000+100*mm+dd;
}

void ImprimirEncabezadoPlaca(ofstream &reporte, int j,
    int numPlaca, char letraPlaca) {
    reporte<<setw(3)<<" "<<setw(2)<<setfill('0')
            <<j<<setfill(' ')<<')';
    reporte<<setw(INTERLINEADO/2)<<"PLACA: "<<setw(3)<<letraPlaca<<numPlaca/1000<<'-'
            <<numPlaca%1000<<setw(INTERLINEADO)<<"TIPO: ";
    ImprimirTipo(reporte,letraPlaca);
}

void ImprimirTipo(ofstream &reporte,char letraPlaca) {
    if (letraPlaca=='P') {
        reporte<<setw(INTERLINEADO/2)<<"PEQUENO"<<endl;
    }
    if (letraPlaca=='G') {
        reporte<<setw(INTERLINEADO/2)<<"GRANDE"<<endl;
    }
    if (letraPlaca=='M') {
        reporte<<setw(INTERLINEADO/2)<<"MEDIANO"<<endl;
    }
}

int LeerPlaca(ifstream &archPlacas) {
    int placa1,placa2;
    char car;
    archPlacas>>placa1>>car>>placa2;
    return placa1*1000+placa2;
}
void ImprimirEncabezadoCompania(ofstream &reporte,
    ifstream &archEmpresas, int i, int DNI) {
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<"COMPANIA No. "<<i<<endl;
    reporte<<"REPRESENTANDE LEGAL: ";
    LeerImprimirNombre(reporte,archEmpresas,' ',60,true);
    reporte<<"DNI: "<<setw(INTERLINEADO/2)<<DNI;
    reporte<<"   DISTRITO: ";
    reporte<<setw(INTERLINEADO/2)<<' ';
    LeerImprimirNombre(reporte,archEmpresas,'\n',20,true);
    reporte<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}
void LeerImprimirNombre(ofstream &reporte,ifstream &arch,char delimitador,
    int EspaciosBlanco,bool mayuscula) {
    char car;
    int j=0,Imprimir;
    arch>>ws;
    while (true) {
        arch.get(car);
        if (car==delimitador) break;
        if ( not(car>='a' and car<='z') and not (car>='A' and car<='Z') )car=' ';
        if (mayuscula) {
            if (car>='a' and car<='z') car-='a'-'A';
        }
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