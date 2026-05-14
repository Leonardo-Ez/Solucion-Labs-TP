//
// Created by CompuCraft Lenovo i5 on 01/12/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
#include <iomanip>
using namespace std;
#include <cstring>
#include "FuncionesAuxiliares.h"
#include "Palabra.h"
#include "Nodo.h"
void LeerPolaridades(const char *NombArch,struct Nodo *&inicio) {
    ifstream arch(NombArch,ios::in);
    if (!arch.is_open()) {
        exit(1);
    }
    char *ptrPalabra;
    double polaridad;
    struct Nodo *aux;
    while (true) {
        ptrPalabra=LeerCadenaExacta(arch,',');
        if (arch.eof())break;
        arch>>polaridad;
        arch.get();//lectura del salto de linea
        aux=new struct Nodo;
        aux->palabra.palabra=ptrPalabra;
        aux->palabra.valor=polaridad;
        aux->siguiente=inicio;
        inicio=aux;
    }

}

char *LeerCadenaExacta(ifstream &arch,char car) {
 char *ptr,aux[200];
    arch.getline(aux,200,car);
    if (arch.eof())return nullptr;
    ptr=new char[strlen(aux)+1];
    strcpy(ptr,aux);
    return ptr;
}

void LeerArchivoTextos(const char *NombArch,
        struct Nodo *inicio) {
    ifstream arch(NombArch,ios::in);
    if (!arch.is_open()) {
        exit(1);
    }
    char *ptrNombre,*ptrSinProcesar;
    int num,polaridad;
    while (true) {
        ptrNombre=LeerCadenaExacta(arch,',');
        if (arch.eof())break;
        ptrSinProcesar=LeerCadenaExacta(arch,',');
        arch>>num;
        arch.get();
        polaridad=CalcularPolaridad(inicio,ptrSinProcesar);
        cout<<polaridad<<endl;
    }
}
//funciones leerImprimir

int CalcularPolaridad(struct Nodo *inicio,
    char *ptrSinProcesar) {
    char *ptrProcesado;
    ptrProcesado=LimpiarTexto(ptrSinProcesar);
    return VerificarPolaridad(ptrProcesado,inicio);
}

char *LimpiarTexto(char *texto) {

    for (int i=0;texto[i];i++) {
        if (!(texto[i]>='a' and texto[i]<='z' or
            texto[i]>='A' and texto[i]<='Z' )) {
            texto[i]=' ';
        }
        if (texto[i]>='A' and texto[i]<='Z') {
            texto[i]-='A'-'a';
        }
    }

    return texto;
}
int VerificarPolaridad(char *ptrProcesado,struct Nodo *inicio) {
    int j,polaridadPalabra=0;
    for (int i=0;ptrProcesado[i];i++) {
        char palabra[20];
        for (j=0;ptrProcesado[i]!=' ';j++) {
            palabra[j]=ptrProcesado[i];
            palabra[j+1]=0;
            i++;
        }
        polaridadPalabra+=BuscarPalabra(palabra,inicio);
    }
    return polaridadPalabra;
}

int BuscarPalabra(char *palabra,struct Nodo *inicio) {
    struct Nodo *aux=inicio;
    while (aux) {
        if (strcmp(aux->palabra.palabra,palabra)==0)return
        aux->palabra.valor;
        aux=aux->siguiente;
    }
    return 0;
}










