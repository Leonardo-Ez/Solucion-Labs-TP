//
// Created by CompuCraft Lenovo i5 on 24/09/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CANT 60
#define MAX_CAR 80
//funciones principales:

void ProcesarImprimirDatos(ofstream &reporte,
    ifstream &arch,int *sumando1,int *sumando2,int *suma) {
    int limite1,limite2,limite3;
    limite1=LeerSumando(arch,sumando1);
    ImprimirSuma(reporte,sumando1,limite1);
    while (true) {

        limite2=LeerSumando(arch,sumando2);
        ImprimirSuma(reporte,sumando2,limite2);

        if (arch.eof()) break;
        sumarNumerosGrandes(suma,sumando1,sumando2,limite1,limite2,limite3);
        copiar(limite3,suma,sumando1);
    }
    ImprimirNVecesCar(reporte,MAX_CAR,'_',true);
    ImprimirSuma(reporte,suma,limite1);
}

//funciones secundarias
void ImprimirNVecesCar(ofstream &reporte,int size,char car,bool salto) {
    for (int i=0;i<size;i++) {
        reporte<<car;
    }
    if (salto) reporte<<endl;
}

void ImprimirSuma(ofstream &reporte,int *sumando1,int limite1) {
    int i=MAX_CANT;
    int num=sumando1[i];
    reporte<<setw(MAX_CAR-(MAX_CANT-limite1-1))<<num<<' ';
    i--;
    while (i>limite1-1) {
        reporte<<sumando1[i]<<' ';
        i--;
    }
    reporte<<'+'<<endl;
}
void copiar(int limite3,int *suma,int *sumando1) {
    int i=MAX_CANT;

    while(i>=limite3) {
        sumando1[i]=suma[i];
        i--;
    }
}

void sumarNumerosGrandes(int *suma,int *sumando1,int *sumando2,
    int limite1,int limite2,int &limite3) {
    int i=MAX_CANT,parar,sumadigitos,acarreo=0;
    if (limite1>=limite2) {
        parar=limite2;
    }
    else {
        parar=limite1;
    }
    while (true) {
        sumadigitos=sumando1[i]+sumando2[i]+acarreo;
        acarreo=0;
        if (sumadigitos>=10) {
            acarreo=sumadigitos/10;
            sumadigitos=sumadigitos%10;
        }
        suma[i]=sumadigitos;
        cout<<suma[i]<<' ';
        if (i==parar+1) break;
        i--;
    }
    limite3=i;
}

int LeerSumando(ifstream &arch,int *sumando1) {
    int i=MAX_CANT,num;
    while (true) {
        arch >> num;
        sumando1[i]=num;
        cout<<sumando1[i]<<' ';
        if (arch.get()=='\n') break;
        if (arch.eof())return MAX_CANT;
        i--;
    }
    return i;
}
