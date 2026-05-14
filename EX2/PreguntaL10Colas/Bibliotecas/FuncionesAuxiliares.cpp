//
// Created by CompuCraft Lenovo i5 on 01/12/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "FuncionesAuxiliares.h"
#include "Pila.h"
#define MAX_TEXTO 200
#define INTERLINEADO 20
#define NO_ENCONTRADO -1
#define MAX_CAR 150
//funciones principales:
void InicializarPila(struct Pila &pila) {
    pila.cima=nullptr;
}
void LeerDatosArchivoCategorias(const char *NombArch,
        struct Pila &pila) {
    //apertura de archivo:
    ifstream arch(NombArch,ios::in);
    if (!arch.is_open()) {
        cout<<"ERORR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares:
    char *ptrCodigo,*ptrNombre,*ptrDescripcion;
    while (true) {
        //lectura de variables:
        ptrCodigo=LeerCadenaExacta(arch,',');
        if (arch.eof())break;
        ptrNombre=LeerCadenaExacta(arch,',');
        ptrDescripcion=LeerCadenaExacta(arch,'\n');
        struct Categoria nuevaCategoria{};
        nuevaCategoria.codigo=ptrCodigo;
        nuevaCategoria.nombre=ptrNombre;
        nuevaCategoria.descripcion=ptrDescripcion;
        InsertarPila(pila,nuevaCategoria);
    }

}

void VerificarLectua(const char *NombArch,
        struct Pila pila,int numReporte) {
    //apertura de archivo:
    ofstream reporte(NombArch,ios::out);
    if (!reporte.is_open()) {
        cout<<"ERORR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    reporte<<setw((MAX_CAR+22)/2)<<"REPORTE POR CATEGORIAS"<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR);
    while (pila.cima) {
        reporte<<"Codigo: "<<pila.cima->categoria.codigo<<endl;
        reporte<<"Nombre: "<<pila.cima->categoria.nombre<<endl;
        reporte<<"Descripcion: "<<pila.cima->categoria.descripcion<<endl;
        ImprimirNvecesCar(reporte,'-',MAX_CAR);
        pila.cima=pila.cima->siguiente;
    }
}

void LeerDatosArchivoReproducciones(const char *NombArch,
        struct Pila &pila) {
    //apertura de archivo:
    ifstream arch(NombArch,ios::in);
    if (!arch.is_open()) {
        cout<<"ERORR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares

    char *ptrCodigo,*ptrNombreCanal;
}

//funciones secundarias:

void ImprimirNvecesCar(ofstream &reporte,char car,int size) {
    for (int i=0;i<size;i++) {
        reporte<<car;
    }
    reporte<<endl;
}

void InsertarPila(struct Pila &pila,struct Categoria nuevaCategoria) {
    struct Nodo *nuevoNodo;
    nuevoNodo=new Nodo;
    nuevoNodo->categoria=nuevaCategoria;
    nuevoNodo->siguiente=pila.cima;
    pila.cima=nuevoNodo;
}

char *LeerCadenaExacta(ifstream &arch,char delimitador) {
    char *ptr,aux[MAX_TEXTO];
    arch.getline(aux,MAX_TEXTO,delimitador);
    if (arch.eof())return nullptr;
    ptr=new char[strlen(aux)+1];
    strcpy(ptr,aux);
    return ptr;
}
