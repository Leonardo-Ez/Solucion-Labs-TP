//
// Created by CompuCraft Lenovo i5 on 21/10/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define INTERLINEADO 20
#define NO_ENCONTRADO -1
#define MAX_CAR 160
#define MAX_NOMBRE 60

//funciones principales
int SolicitarCodigo() {
    int codigoFacultad;
    cout<<"INGRESE EL CODIGO DE FACULTAD: "<<endl;
    cin>>codigoFacultad;
    return codigoFacultad;
}
void leerDatosArchivos(const char *NombArch,
        int *arrCodigoAlumnos,double *arrNumCreditos,double *arrSumaPonderada,
        int *arrNumCursos,int &numAlumnos) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if(!arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares:
    double creditosCurso;
    char car;
    numAlumnos=0;
    while(true) {
        arch>>car;
        if (arch.eof()) break;
        DescarteDeTexto(arch,' ');
        arch>>creditosCurso;

        int codAlumno,nota,posAlumno;
        while(true) {
            arch>>codAlumno>>nota;
            posAlumno=BusquedaBinariaInt(arrCodigoAlumnos,numAlumnos,codAlumno);
            if (posAlumno==NO_ENCONTRADO) {
                InsertarOrdenado(arrCodigoAlumnos,arrNumCreditos,arrNumCursos,
                    arrSumaPonderada,numAlumnos,codAlumno,creditosCurso,nota);
            }
            else {
                arrNumCreditos[posAlumno]+=creditosCurso;
                arrNumCursos[posAlumno]++;
                arrSumaPonderada[posAlumno]+=(nota*creditosCurso);
            }
            if (arch.get()=='\n')break;
        }
    }
}

void ImprimirReporte(const char *NombArch,const char *NombReporte,const char *NombArchFacultd,int codigoFacultad,
    int *arrCodigoAlumnos,double *arrNumCreditos,double *arrSumaPonderada,
    int *arrNumCursos,int numAlumnos) {
    //apertura archivos:
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if(!arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    //apertura de archivos:
    ofstream reporte(NombReporte,ios::out);
    if(!reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombReporte<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    reporte<<setw((MAX_CAR+24)/2)<<"INSTITUCION EDUCATIVA_TP"<<endl;
    reporte<<setw((MAX_CAR+46)/2)<<"PROMEDIO PONDERADO DE LOS ALUMNOS MATRICULADOS"<<endl;
    reporte<<setw((MAX_CAR+14)/2)<<"CLICLO: 2024-1"<<endl;
    ImprimirFacultad(reporte,codigoFacultad,NombArchFacultd);
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    ImprimirEncabezado(reporte);
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    int codAlumno,posAlumno,codFacultad;
    double promedio;
    char NombreAlumno[MAX_NOMBRE];
    while (true) {
        arch>>codAlumno;
        if (arch.eof())break;
        LeerNombreAlumno(arch,NombreAlumno);
        arch>>codFacultad;
        if (codigoFacultad==codFacultad) {
            posAlumno=BusquedaBinariaInt(arrCodigoAlumnos,numAlumnos,codAlumno);
           if (posAlumno!=NO_ENCONTRADO) {
                reporte<<arrCodigoAlumnos[posAlumno]<<" - ";
                reporte<<setw(INTERLINEADO*3)<<left<<NombreAlumno<<right;
                reporte<<setw(INTERLINEADO+3)<<arrNumCursos[posAlumno];
                reporte<<setw(INTERLINEADO)<<arrSumaPonderada[posAlumno];
                reporte<<setw(INTERLINEADO)<<arrNumCreditos[posAlumno];
                promedio=arrSumaPonderada[posAlumno]/arrNumCreditos[posAlumno];
                reporte<<setw(INTERLINEADO)<<promedio<<endl;
           }
        }
    }
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

//funciones secundarias
void ImprimirEncabezado(ofstream &reporte) {
    reporte<<setw(INTERLINEADO)<<"ALUMNO"<<
        setw(INTERLINEADO+60)<<"No. de cursos"<<
        setw(INTERLINEADO)<<"Suma Ponderada"<<
        setw(INTERLINEADO)<<"No. de Creditos"<<
        setw(INTERLINEADO)<<"Prom Ponderado"<<endl;
}
void LeerNombreAlumno(ifstream &arch,char *NombreAlumno) {
    char apellido1[MAX_NOMBRE],apellido2[MAX_NOMBRE];
    arch>>ws;
    LeerNombre(arch,apellido1,'/');
    LeerNombre(arch,apellido2,'/');
    LeerNombre(arch,NombreAlumno,' ');
    Concatenar(NombreAlumno,apellido1);
    Concatenar(NombreAlumno,apellido2);
}

void Concatenar(char *NombreAlumno,char *apellido1) {
    int i,k;
    for (i=0;NombreAlumno[i]!='\0';i++) {
        if (NombreAlumno[i]=='-')NombreAlumno[i]=' ';
        if (NombreAlumno[i]=='/')NombreAlumno[i]=' ';
    }
    NombreAlumno[i]=' ';
    i++;
    for (k=0;apellido1[k]!=0;k++) {
        NombreAlumno[i]=apellido1[k];
        i++;
    }
    NombreAlumno[i]='\0';

}

void LeerNombre(ifstream &arch,char *nombre,char delimitador) {
    int i=0;
    char car;
    while (true) {
        arch.get(car);
        if (car==delimitador) break;
        nombre[i]=car;
        i++;
    }
    nombre[i]=0;
}

void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto) {
    for(int i=0;i<size;i++) {
        reporte<<car;
    }
    if(salto) reporte<<endl;
}

void ImprimirFacultad(ofstream &reporte,int codigoFacultad,
    const char *NombArch) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if(!arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    char NombreFacultad[60];
    int size,codComp;

    while (true) {
        arch>>NombreFacultad;
        if (arch.eof())break;
        arch>>codComp;
        if (codComp==codigoFacultad) {
            size=MedirCaracteres(NombreFacultad);
            reporte<<setw((MAX_CAR+size)/2)<<NombreFacultad<<endl;
            break;
        }
    }

}

int MedirCaracteres(char *NombreFacultad) {
    int i;
    for (i=0;NombreFacultad[i]!=0;i++) {
        if (NombreFacultad[i]=='_') NombreFacultad[i]=' ';
    }
    return i;
}

void InsertarOrdenado(int *arrCodigoAlumnos,double *arrNumCreditos,int *arrNumCursos,
                    double *arrSumaPonderada,int &numAlumnos,int codAlumno,double creditosCurso,
                    int nota) {
    int i=numAlumnos-1;
    while (i>=0 and codAlumno<arrCodigoAlumnos[i]) {
        arrCodigoAlumnos[i+1]=arrCodigoAlumnos[i];
        arrNumCreditos[i+1]=arrNumCreditos[i];
        arrNumCursos[i+1]=arrNumCursos[i];
        arrSumaPonderada[i+1]=arrSumaPonderada[i];
        i--;
    }
    arrCodigoAlumnos[i+1]=codAlumno;
    arrNumCreditos[i+1]+=creditosCurso;
    arrNumCursos[i+1]++;
    arrSumaPonderada[i+1]+=(nota*creditosCurso);
    numAlumnos++;
}

int BusquedaBinariaInt(int *arr,int numDatos,int aBuscar) {
    int limiteInf=0,limiteSup=numDatos-1,puntoMedio;
    while (true) {
        if (limiteInf>limiteSup)return NO_ENCONTRADO;
        puntoMedio=(limiteInf+limiteSup)/2;
        if (arr[puntoMedio]==aBuscar)return puntoMedio;
        if (aBuscar<arr[puntoMedio])limiteSup=puntoMedio-1;
        else limiteInf=puntoMedio+1;
    }
}

void DescarteDeTexto(ifstream &arch,char delimitador) {
    arch>>ws;
    while (arch.get()!=delimitador);
}
