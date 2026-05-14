//
// Created by CompuCraft Lenovo i5 on 12/11/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "Nodo.h"
#include "FuncionesAuxiliares.h"
#define MAX_TEXTO 100
#define MAX_CAR 150
#define INTERLINEADO 20
//funciones Principales
void LeerDatosArchivoCuentas(const char *NombArch,
        struct Nodo *&pt) {
        ifstream arch(NombArch,ios::in);
        if (!arch.is_open()) {
                cout<<"ERORR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        struct Nodo *nuevo;
        int dni;
        char *ptrNombre;
        double saldoInicial;
        while (true) {
                arch>>dni;
                if (arch.eof()) break;
                arch.get();
                ptrNombre=LeerCadenaExacta(arch,',');
                arch>>saldoInicial;
                //asignar a los carcteres:
                nuevo=new struct Nodo;
                nuevo->cuenta.codigo=dni;
                nuevo->cuenta.saldo=saldoInicial;
                nuevo->cuenta.nombre=ptrNombre;
                nuevo->cuenta.fechaSobregiro=0;
                nuevo->siguiente=pt;
                InsertarOrdenado(pt,nuevo);
        }
}

void LeerDatosArchivoMovimiento(const char *NombArch,
        struct Nodo *&pt) {
        ifstream arch(NombArch,ios::in);
        if (!arch.is_open()) {
                cout<<"ERORR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        //variables axiliares:
        int dd,fecha;
        while (true) {
                arch>>dd;
                if (arch.eof()) break;
                fecha=LeerFechaIncompleta(arch,dd);
                arch.get();
                LeerCuentas(arch,pt,fecha);
        }

}

void EmitirReporte(const char *NombArch,
       struct Nodo *cabeza) {
        ofstream reporte(NombArch,ios::out);
        if (!reporte.is_open()) {
                cout<<"ERORR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        struct Nodo *aux=cabeza;
        int i=0;
        reporte<<fixed<<setprecision(2);
        reporte<<setw((MAX_CAR+24)/2)<<"BANCO DE LOS CLIENTES TP"<<endl;
        reporte<<setw((MAX_CAR+54)/2)<<"LISTADO DE LAS CUENTAS DE AHORROS DE NUESTROS CLIENTES"<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        reporte<<"No.";
        reporte<<setw(INTERLINEADO/5)<<' ';
        reporte<<"CUENTA"<<
                setw(INTERLINEADO-9)<<"CLIENTE"<<
                setw(INTERLINEADO*2+10)<<"SALDO"<<
                setw(INTERLINEADO)<<"SOBREGIRADA"<<
                setw(INTERLINEADO*2)<<"FECHA DEL ULTIMO SOBREGIRO"<<endl;

        while (aux!=nullptr) {
                reporte<<setw(2)<<setfill('0')<<i+1<<')'<<setfill(' ');
                reporte<<setw(INTERLINEADO/5)<<' ';
                reporte<<left<<setw(INTERLINEADO/2)<<aux->cuenta.codigo;
                reporte<<setw(INTERLINEADO*2+10)<<aux->cuenta.nombre<<right;
                reporte<<setw(INTERLINEADO/2)<<aux->cuenta.saldo;
                if (aux->cuenta.sobregiro) {
                        reporte<<setw(INTERLINEADO/2+2)<<"SI";
                        reporte<<setw(INTERLINEADO+7)<<' ';
                        ImprimirFecha(reporte,aux->cuenta.fechaSobregiro);
                }
                else {
                        reporte<<setw(INTERLINEADO/2+2)<<"NO";
                        reporte<<setw(INTERLINEADO+7)<<' ';
                        ImprimirFecha(reporte,aux->cuenta.fechaSobregiro);
                }
                i++;
                reporte<<endl;
                aux=aux->siguiente;
        }
}

void EliminarSaldosFinalesPositivos(struct Nodo *&cabeza) {
        struct Nodo *aux=cabeza,*anterior=nullptr;
        while (aux!=nullptr) {
                if (aux->cuenta.saldo>0) {
                        Nodo*aEliminar=aux;
                        if (anterior==nullptr) {
                                cabeza=aux->siguiente;
                                aux=cabeza;
                        }
                        else {
                                anterior->siguiente=aux->siguiente;
                                aux=aux->siguiente;
                        }
                        delete aEliminar;
                }
                else {
                        anterior=aux;
                        aux=aux->siguiente;
                }

        }
}

//funciones Secundarias

void ImprimirFecha(ofstream &reporte,int fecha) {
        int dd,mm,aa;
        if (fecha==0) {
                reporte<<"--/--/----";
        }
        else {
                aa=fecha/10000;
                fecha=fecha%10000;
                mm=fecha/100;
                fecha=fecha%100;
                dd=fecha;
                reporte<<setw(2)<<setfill('0')<<dd<<'/';
                reporte<<setw(2)<<setfill('0')<<mm<<'/';
                reporte<<setw(2)<<setfill(' ')<<aa;
        }
}

void ImprimirNVecesCar(ofstream &reporte,char car,int size) {
        for (int i=0;i<size;i++) {
                reporte<<car;
        }
        reporte<<endl;
}


void LeerCuentas(ifstream &arch,struct Nodo *pt,int fecha) {
        int cuentaComp;
        char car;
        double movimiento;
        struct Nodo *posCuenta;
        while (true) {
                arch>>cuentaComp>>car>>movimiento;
                posCuenta=BusquedaCuenta(pt,cuentaComp,movimiento);
                if (posCuenta!=nullptr) {
                        if (posCuenta->cuenta.saldo>0) {
                                posCuenta->cuenta.sobregiro=false;
                        }
                        posCuenta->cuenta.saldo+=movimiento;
                        if (posCuenta->cuenta.saldo<0) {
                                posCuenta->cuenta.sobregiro=true;
                                posCuenta->cuenta.fechaSobregiro=fecha;
                        }
                }
                if (arch.get()=='\n')break;
        }
}


struct Nodo *BusquedaCuenta(struct Nodo *pt,
        int cuentaComp,double movimiento) {
        struct Nodo *aux=pt;
        while (aux) {
                if (aux->cuenta.codigo==cuentaComp) return (aux);
                aux=aux->siguiente;
        }
        return nullptr;
}

int LeerFechaIncompleta(ifstream &arch,int dd) {
        int mm,aa;
        char car;
        arch>>car>>mm>>car>>aa;
        return aa*10000+mm*100+dd;
}

void InsertarOrdenado(struct Nodo *&lista,struct Nodo *nuevo) {
        struct Nodo *aux=lista,*anterior=nullptr;
        while (aux!=nullptr) {
                if (aux->cuenta.codigo>nuevo->cuenta.codigo) break;
                anterior=aux;
                aux=aux->siguiente;

        }
        nuevo->siguiente=aux;
        if (anterior==nullptr) lista=nuevo;
        else anterior->siguiente=nuevo;
}

void insertarOrdenado(struct Nodo *lista,struct Nodo *nuevo) {
        struct Nodo *aux=lista, *anterior=nullptr;
        while (true) {
                if (aux->cuenta.saldo>0) {
                        break;
                }
                anterior=aux;
                aux=aux->siguiente;
        }
if (anterior==nullptr) {
        lista=nuevo;
}else {
        anterior->siguiente=nuevo;
}
        nuevo->siguiente=lista;
}

char *LeerCadenaExacta(ifstream &arch,char delimitador) {
        char *ptr,aux[MAX_TEXTO];
        arch.getline(aux,MAX_TEXTO,delimitador);
        if (arch.eof()) return nullptr;
        ptr=new char[strlen(aux)+1];
        strcpy(ptr,aux);
        return ptr;
}