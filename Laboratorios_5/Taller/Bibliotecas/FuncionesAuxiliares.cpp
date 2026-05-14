//
// Created by CompuCraft Lenovo i5 on 13/10/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"

//funciones principales
void LeerDatosArchivoCanales(const char *NombArch,
    int *numCod,char *letraCod,double *ratingCalidad,int &numCanales) {
    //apertura del archivo:
    ifstream arch(NombArch,ios::in);
    if (not arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ACRHIVO: "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares;
    int Ncod,dd;
    char Lcod;
    double rating;
    numCanales=0;
    while (true) {
        //lectura de variables auxiliares
        arch>>dd;
        if (arch.eof())break;
        LeerFechaIncompleta(arch);
        arch>>Lcod>>Ncod;
        DescarteDeTexto(arch,' ');
        arch>>rating;
        //asignar a los arreglos:
        numCod[numCanales]=Ncod;
        letraCod[numCanales]=Lcod;
        ratingCalidad[numCanales]=rating;
        numCanales++;
    }
}

void LecturaDeArchivoEtiquetas(const char *NombArch,
    int *codEtiqueta,int *duracion,int &numEtiquetas) {
    //apertura del archivo:
    ifstream arch(NombArch,ios::in);
    if (not arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ACRHIVO: "<<NombArch<<endl;
        exit(1);
    }
    int codigo,tiempo;
    numEtiquetas=0;
    while (true) {
        arch>>codigo;
        if (arch.eof())break;
        DescarteDeTexto(arch,' ');
        tiempo=LeerDuracion(arch);
        //asignar a arreglos
        codEtiqueta[numEtiquetas]=codigo;
        duracion[numEtiquetas]=tiempo;
        numEtiquetas++;
    }

}

void LecuraDeArchivoEtiqEnCanales(const char *NombArch,int *numCanalEtiqueta,
    char *letraCanalEtiqueta,int *codEtiquetasCanales,int &numEtiquetasEnCanales) {
    //apertura del archivo:
    ifstream arch(NombArch,ios::in);
    if (not arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ACRHIVO: "<<NombArch<<endl;
        exit(1);
    }
    int cod1,cod2;
    char lcod;
    numEtiquetasEnCanales=0;
    while (true) {
        arch>>lcod;
        if (arch.eof())break;
        arch>>cod1>>cod2;
        numCanalEtiqueta[numEtiquetasEnCanales]=cod1;
        letraCanalEtiqueta[numEtiquetasEnCanales]=lcod;
        codEtiquetasCanales[numEtiquetasEnCanales]=cod2;
        numEtiquetasEnCanales++;
    }
}


//funciones principales

int LeerDuracion(ifstream &arch) {
    int mm,ss;
    char car;
    arch>>mm>>car>>ss;
    return mm*60+ss;
}

void DescarteDeTexto(ifstream &arch,char delimitador) {
    arch>>ws;
    while (arch.get()!=delimitador);
}

void LeerFechaIncompleta(ifstream &arch) {
    int mm,aa;
    char car;
    arch>>car>>mm>>car>>aa;
}
