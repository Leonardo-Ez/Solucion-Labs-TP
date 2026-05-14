//
// Created by CompuCraft Lenovo i5 on 26/11/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "FuncionesAuxiliares.h"
#include "Infraccion.h"
#include "Nodo.h"
#include "Lista.h"
//funciones principales:
void SolicitarIdentificacionDrones(char *&Dron1,char *&Dron2) {
    Dron1 =SolicitarCodigo(1);
    Dron2 =SolicitarCodigo(2);
}
void LeerDatosArchivoInfracciones(const char *NombArch,
    const char *Dron1,const char *Dron2,
    struct Lista &listaDron1,struct Lista &listaDron2) {
    //apertura de archivo:
    ifstream arch(NombArch,ios::in);
    if (!arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares de la lectura;
    struct Infraccion nuevaInfraccion;
    int codigoCli;
    char *ptrCodDronComp,*ptrGravedad,*ptrDescripcion;
    while (true) {
        ptrCodDronComp=LeerCadenaExacta(arch,',');
        if (arch.eof()) break;
        ptrGravedad=LeerCadenaExacta(arch,',');
        arch>>codigoCli;
        arch.get();//lectura de la coma
        ptrDescripcion=LeerCadenaExacta(arch,'\n');
        nuevaInfraccion.codigo=codigoCli;
        nuevaInfraccion.gravedad=ptrGravedad;
        nuevaInfraccion.descripcion=ptrDescripcion;
        nuevaInfraccion.gravedad=ptrGravedad;
        if (strcmp(Dron1,ptrCodDronComp)==0) {
            //caso en el que es el dron 1
            InsertarEnLista(nuevaInfraccion,listaDron1);
        }
        else {
            if (strcmp(Dron2,ptrCodDronComp)==0) {
                //caso en el que es el dron 2
                InsertarEnLista(nuevaInfraccion,listaDron2);
            }
        }
    }
}
void ImprimirDatos(const char *NombArch,
        struct Lista listaDron1,
        struct Lista listaDron2,
        const char *Dron1,
        const char *Dron2) {
    //apertura de archivo:
    ofstream reporte(NombArch,ios::out);
    if (!reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares:
    struct Nodo *pt=listaDron1.inicio;
    reporte<<"==="<<"Dron "<<Dron1<<"==="<<endl;
    while (pt) {
        reporte<<'['<<pt->infraccion.gravedad<<']';
        reporte<<" Codigo: "<<pt->infraccion.codigo;
        reporte<<" - "<<pt->infraccion.descripcion<<endl;
        pt=pt->siguiente;
    }
}
//funciones secundarias:
void InsertarEnLista(struct Infraccion nuevaInfraccion,
    struct Lista &listaDron) {
    struct Nodo *nuevoNodo,*aux=listaDron.inicio,*anterior=nullptr;
    bool vacio;
    nuevoNodo=new struct Nodo;
    nuevoNodo->infraccion=nuevaInfraccion;
    vacio=ValidarSiestaVacio(listaDron);
    if (vacio) {
        listaDron.inicio=nuevoNodo;
        listaDron.fin=nuevoNodo;
        nuevoNodo->siguiente=nullptr;
    }
    else {
        if (strcmp(nuevaInfraccion.gravedad,aux->infraccion.gravedad)==0) {
            nuevoNodo->siguiente=listaDron.inicio;
            listaDron.inicio=nuevoNodo;
        }
        else {
            nuevoNodo->siguiente=listaDron.fin;
            listaDron.fin=nuevoNodo;
        }
    }
}
bool ValidarSiestaVacio(struct Lista listaDron) {
    if (listaDron.inicio==nullptr && listaDron.fin==nullptr) return true;
    else return false;
}
char *LeerCadenaExacta(ifstream &arch,char delimitador) {
    char *ptr,aux[200];
    arch.getline(aux,200,delimitador);
    if (arch.eof()) return nullptr;
    ptr=new char[strlen(aux)+1];
    strcpy(ptr,aux);
    return ptr;
}
char *SolicitarCodigo(int numDron) {
    char aux[200],*pt;
    cout<<"INGRESE EL CODIGO DEL DRON: "<<numDron<<endl;
    cin>>aux;
    pt=new char[strlen(aux)+1];
    strcpy(pt,aux);
    return pt;
}