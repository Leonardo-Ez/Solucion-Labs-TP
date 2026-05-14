//
// Created by CompuCraft Lenovo i5 on 09/11/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "Alumno.h"
#include "FuncionesAuxiliares.h"
#define NO_ENCONTRADO -1
#define MAX_CAR 175
#define INTERLINEADO 20

//funciones Principales
void LeerDatosCalificaciones(const char*NombArch,
        struct Alumno *arrAlumnos,int &numAlumnos) {
        //apertura de archivo:
        ifstream arch(NombArch,ios::in);
        if (!arch.is_open()) {
                cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        //variables auxiliares:
        char codigo[10];
        double creditos;
        numAlumnos=0;
        while (true) {
                arch >> codigo;
                if (arch.eof()) break;
                arch >> creditos;
                int codigoAlumno,nota;
                int posAlumno,insertar;
                while (true) {
                        if (arch.get()=='\n')break;
                        arch >> codigoAlumno>>nota;
                        //asignar a los arreglos:
                        posAlumno=BusquedaInt(arrAlumnos,numAlumnos,codigoAlumno);
                        if (posAlumno==NO_ENCONTRADO) {
                                arrAlumnos[numAlumnos].codigo=codigoAlumno;
                                insertar=numAlumnos;
                                numAlumnos++;
                        }
                        else {
                                insertar=posAlumno;
                        }
                        if (numAlumnos==100) {
                                cout<<numAlumnos<<endl;
                        }
                        arrAlumnos[insertar].numeroDeCreditos+=creditos;
                        arrAlumnos[insertar].sumaPonderada+=nota*creditos;
                        arrAlumnos[insertar].numeroDeCursos++;
                }
                for (int i=0;i<numAlumnos;i++) {
                        if (arrAlumnos[i].numeroDeCreditos!=0) {
                                arrAlumnos[i].promedioPonderado=
                                        arrAlumnos[i].sumaPonderada/arrAlumnos[i].numeroDeCreditos;
                        }
                }
        }
}

void LeerDatosAlumnos(const char*NombArch,
        struct Alumno *arrAlumnos,int numAlumnos) {
        ifstream arch(NombArch,ios::in);
        if (!arch.is_open()) {
                cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        //variables auxiliares:
        char codFacultad[20],nombre[60];
        int codigo,posAlumno;
        while (true) {
                arch >> codigo;
                if (arch.eof())break;
                arch.get();
                arch.getline(nombre,60,',');
                arch.getline(codFacultad,20,'\n');
                posAlumno=BusquedaInt(arrAlumnos,numAlumnos,codigo);
                if (posAlumno!=NO_ENCONTRADO) {
                        strcpy(arrAlumnos[posAlumno].Nombre,nombre);
                        strcpy(arrAlumnos[posAlumno].facultad.codigo,codFacultad);
                }
        }

}


void LeerDatosFacultades(const char*NombArch,
                         struct Alumno *arrAlumnos,int numAlumnos) {
        ifstream arch(NombArch,ios::in);
        if (!arch.is_open()) {
                cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        //variables auxiliares:
        char codFacultad[20],nombre[60];
        while (true) {
                arch>>nombre;
                if (arch.eof())break;
                arch>>codFacultad;
                ModificarNombre(nombre);
                AgregarNombreFacultades(arrAlumnos, numAlumnos, codFacultad, nombre);
        }
}

void ImprimirReporte(const char*NombArch,
        struct Alumno *arrAlumnos,int numAlumnos) {
        ofstream reporte(NombArch,ios::out);
        if (!reporte.is_open()) {
                cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        reporte<<fixed<<setprecision(2);
        reporte<<setw((MAX_CAR+24)/2)<<"INSTITUCION EDUCATIVA_TP"<<endl;
        reporte<<setw((MAX_CAR+46)/2)<<"PROMEDIO PONDERADO DE LOS ALUMNOS MATRICULADOS"<<endl;
        reporte<<setw((MAX_CAR+13)/2)<<"CICLO: 2024-1"<<endl;
        reporte<<setw((MAX_CAR+20)/2)<<"TODAS LAS FACULTADES"<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        reporte<<"ALUMNO"<<
                setw(INTERLINEADO*3)<<"No. de CUrsos"<<
                setw(INTERLINEADO)<<"Suma Ponderada"<<
                setw(INTERLINEADO)<<"No. de Creditos"<<
                setw(INTERLINEADO)<<"Prom Ponderado"<<
                setw(INTERLINEADO)<<"Facultad"<<endl;
        ImprimirNVecesCar(reporte,'-',MAX_CAR);
        int posMayor;
        double mayorCreditos=0;
        for (int i = 0; i < numAlumnos; i++) {
                reporte<<arrAlumnos[i].codigo<<" - "<<
                        left<<setw(INTERLINEADO*2+5)<<arrAlumnos[i].Nombre<<right<<
                                setw(5)<<arrAlumnos[i].numeroDeCursos;
                reporte<<setw(INTERLINEADO)<<arrAlumnos[i].sumaPonderada;
                reporte<<setw(INTERLINEADO-2)<<arrAlumnos[i].numeroDeCreditos;
                reporte<<setw(INTERLINEADO+4)<<arrAlumnos[i].promedioPonderado<<
                        setw(INTERLINEADO/2)<<' '<<
                        left<<setw(INTERLINEADO*3)<<arrAlumnos[i].facultad.Nombre<<right<<endl;
                verificarMayor(posMayor,mayorCreditos,i,arrAlumnos);
        }
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        reporte<<"Alumno con mayot numero de creditos matriculados:"<<endl;
        reporte<<setw(INTERLINEADO/2)<<' ';
        reporte<<arrAlumnos[posMayor].Nombre<<" ["<<arrAlumnos[posMayor].codigo<<"] ";
        reporte<<"con "<<mayorCreditos<<" creditos de la "<<arrAlumnos[posMayor].facultad.Nombre<<endl;
}

//funciones Secundarias

void verificarMayor(int &posMayor,double &mayorCreditos,int i,
        struct Alumno *arrAlumnos) {
        if (mayorCreditos < arrAlumnos[i].numeroDeCreditos) {
                mayorCreditos = arrAlumnos[i].numeroDeCreditos;
                posMayor = i;
        }
}

void ImprimirNVecesCar(ofstream &reporte,char car,int size) {
        for (int i = 0; i < size; i++) {
                reporte<<car;
        }
        reporte<<endl;
}

void AgregarNombreFacultades(struct Alumno *arrAlumnos,
        int numAlumnos, char *codFacultad, char *nombre) {
        for (int i=0;i<numAlumnos;i++) {
                if (strcmp(codFacultad,arrAlumnos[i].facultad.codigo)==0) {
                        strcpy(arrAlumnos[i].facultad.Nombre,nombre);
                }
        }
}

void ModificarNombre(char *nombre) {
        for (int i=0;nombre[i];i++) {
                if (nombre[i]=='_') nombre[i]=' ';
        }
}

int BusquedaInt(struct Alumno *arrAlumnos,int numAlumnos,int codigoAlumno) {
        for (int i=0;i<numAlumnos;i++) {
                if (codigoAlumno==arrAlumnos[i].codigo) return i;
        }
        return NO_ENCONTRADO;
}