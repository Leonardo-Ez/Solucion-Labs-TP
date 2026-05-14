//
// Created by CompuCraft Lenovo i5 on 10/11/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "EmpresasRegistradas.h"
#include "FuncionesAuxiliares.h"
#include "TablaDeInfracciones.h"
#define MAX_TEXTO 200
#define MAX_CAR 220
#define INTERLINEADO 20
#define NO_ENCONTRADO -1
#define NULL_PTR 0

//funciones Principales:
void LeerDatosArchivoInfracciones(const char *NombArch,
        struct TablaDeInfracciones *arrTablaDeInfracciones,
        int &numInfracciones) {
        //apertura de archivos:
        ifstream arch(NombArch,ios::in);
        if (!arch.is_open()) {
                cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        //variables auxiliares:
        char *ptrDescripcion,*ptrCodigo;
        double multa;
        numInfracciones=0;
        while (true) {
                ptrCodigo=LeerCadenaExacta(arch,',');
                if (arch.eof())break;
                arch>>multa;
                //lectura de la coma:
                arch.get();
                ptrDescripcion=LeerCadenaExacta(arch,'\n');
                //asignar a los areglos:
                arrTablaDeInfracciones[numInfracciones].codigo=ptrCodigo;
                arrTablaDeInfracciones[numInfracciones].multa=multa;
                arrTablaDeInfracciones[numInfracciones].descripcion=ptrDescripcion;
                numInfracciones++;
        }
        cout<<numInfracciones<<endl;
}

void LeerDatosArchivoEmpresas(const char *NombArch,
        struct EmpresasRegistradas *arrEmpresasRegistradas,
        int &numEmpresas) {
        //apertura de archivos:
        ifstream arch(NombArch,ios::in);
        if (!arch.is_open()) {
                cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        //variables auxiliares:
        int DNI;
        char *ptrNombre,*ptrDistrito;
        while (true) {
                arch>>DNI;
                if (arch.eof()) break;
                arch.get();
                ptrNombre=LeerCadenaExacta(arch,',');
                ptrDistrito=LeerCadenaExacta(arch,'\n');
                //asignar a los arreglos:
                arrEmpresasRegistradas[numEmpresas].dni=DNI;
                arrEmpresasRegistradas[numEmpresas].nombre=ptrNombre;
                arrEmpresasRegistradas[numEmpresas].distrito=ptrDistrito;
                numEmpresas++;
        }
}
void LeerDatosArchivoPlacas(const char *NombArch,
        struct EmpresasRegistradas *arrEmpresasRegistradas,
        int numEmpresas) {
        //apertura de archivos:
        ifstream arch(NombArch,ios::in);
        if (!arch.is_open()) {
                cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        //variables auxiliares:
        int dni,posDni,posPlaca;
        char *ptrPlaca;
        while (true) {
                arch>>dni;
                if (arch.eof())break;
                ptrPlaca=LeerCadenaExacta(arch,'\n');
                posDni=BusquedaInt(arrEmpresasRegistradas,numEmpresas,dni);
                if (posDni!=NO_ENCONTRADO) {
                        posPlaca=arrEmpresasRegistradas[posDni].numPlacas;
                        arrEmpresasRegistradas[posDni].placas[posPlaca]=ptrPlaca;
                        arrEmpresasRegistradas[posDni].numPlacas++;
                }
        }
}

void LeerDatosArchivoInfraccionesCometidas(const char *NombArch,
        struct TablaDeInfracciones *arrTablaDeInfracciones,
        int numInfracciones,struct EmpresasRegistradas *arrEmpresasRegistradas,
        int numEmpresas) {
        //apertura de archivos:
        ifstream arch(NombArch,ios::in);
        if (!arch.is_open()) {
                cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        //variables auxiliares:
        int dd,mm,aa,fecha;
        int ddP,mmP,aaP,fechaP,PosEmpresa,posMulta;
        char *placa,*codInfrac;
        char car,Pago;
        while (true) {
                arch>>dd;
                if (arch.eof())break;
                arch>>car>>mm>>car>>aa;
                fecha=ComprimirFecha(dd,mm,aa);
                arch.get();
                placa=LeerCadenaExacta(arch,',');
                codInfrac=LeerCadenaExacta(arch,',');
                arch>>Pago;
                arch.get();
                if (Pago!='N') {
                        arch>>ddP>>car>>mmP>>car>>aaP;
                        fechaP=ComprimirFecha(ddP,mmP,aaP);
                }
                else {
                        fechaP=0;
                }
                //asignar a los arreglos:
                PosEmpresa=BusquedaPlaca(arrEmpresasRegistradas,numEmpresas,placa);
                if (PosEmpresa!=NO_ENCONTRADO) {
                        posMulta=BusquedaInfraccion(arrTablaDeInfracciones,numInfracciones,codInfrac);
                        if (posMulta!=NO_ENCONTRADO) {
                                if (fechaP!=0) {
                                        EvaluarMasAntiguo(arrEmpresasRegistradas[PosEmpresa].
                                                fechaDeInfraccion,fecha,dd,mm,aa);
                                }
                                EvaluarReciente(arrEmpresasRegistradas[PosEmpresa].fechaDePago,
                                        fechaP,ddP,aaP,mmP);
                                arrEmpresasRegistradas[PosEmpresa].totalDeMultas+=
                                        arrTablaDeInfracciones[posMulta].multa;
                                if (Pago=='N') {
                                        arrEmpresasRegistradas[PosEmpresa].totalAdeudado+=
                                                arrTablaDeInfracciones[posMulta].multa;
                                }
                                else {
                                        arrEmpresasRegistradas[PosEmpresa].totalPagado+=
                                                arrTablaDeInfracciones[posMulta].multa;
                                }
                                arrEmpresasRegistradas[PosEmpresa].cantidadFaltas++;
                        }
                }
        }
}

void OrdenarEmpresasRegistradas(struct EmpresasRegistradas *arrEmpresasRegistradas,
        int numEmpresas) {
        for (int i = 0; i < numEmpresas-1; i++) {
                for (int j = i+1; j < numEmpresas; j++) {
                        if (strcmp(arrEmpresasRegistradas[i].distrito,arrEmpresasRegistradas[j].distrito)>0
                                or (strcmp(arrEmpresasRegistradas[i].distrito,arrEmpresasRegistradas[j].distrito)==0
                                        and (arrEmpresasRegistradas[i].fechaDeInfraccion.fecha
                                                <arrEmpresasRegistradas[j].fechaDeInfraccion.fecha))) {
                                IntercambiarEmpresa(arrEmpresasRegistradas[i],arrEmpresasRegistradas[j]);
                        }

                }
        }
}

void OrdenarTablaInfracciones(struct TablaDeInfracciones *arrTablaDeInfracciones,
        int numInfracciones) {
        for (int i = 0; i < numInfracciones-1; i++) {
                for (int j = i+1; j < numInfracciones; j++) {
                        if (strcmp(arrTablaDeInfracciones[i].codigo,arrTablaDeInfracciones[j].codigo)<0) {
                                IntercambiarInfraccion(arrTablaDeInfracciones[i],arrTablaDeInfracciones[j]);
                        }
                }
        }
}


void ImprimirReporte(const char *NombArch,
        struct EmpresasRegistradas *arrEmpresasRegistradas,
        int numEmpresas,struct TablaDeInfracciones *arrTablaDeInfracciones,
        int numInfracciones) {
        //apertura de archivos:
        ofstream reporte(NombArch,ios::out);
        if (!reporte.is_open()) {
                cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        reporte<<fixed<<setprecision(2);
        reporte<<setw((MAX_CAR+25)/2)<<"MINISTERIO DE TRANSPORTES"<<endl;
        reporte<<setw((MAX_CAR+35)/2)<<"LISTADO DE INFRACCIONES POR EMPRESA"<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        reporte<<setw(INTERLINEADO*2)<<"EMPRESA"
                <<setw(INTERLINEADO+89)<<"FECHA INF."
                <<setw(INTERLINEADO)<<"FECHA INF."
                <<setw(INTERLINEADO+29)<<"CANTIDAD"
                <<endl;
        reporte<<"No."<<setw(INTERLINEADO/4)<<"DNI"
                <<setw(INTERLINEADO-7)<<"NOMBRE"
                <<setw(INTERLINEADO+22)<<"DISTRITO"
                <<setw(INTERLINEADO+3)<<"PLACAS"
                <<setw(INTERLINEADO*3+4)<<"MAS ANTIGUA"
                <<setw(INTERLINEADO)<<"MAS RECIENTE"
                <<setw(INTERLINEADO-5)<<"TOTAL PAGADO"
                <<setw(INTERLINEADO-3)<<"TOTAL DEBIDA"
                <<setw(INTERLINEADO-3)<<"DE FALTAS"
                <<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        int j,cantidad=0;
        double totalPagado=0,totalDeuda=0;
        for (int i = 0; i < numEmpresas; i++) {
                reporte<<setw(2)<<setfill('0')<<i+1<<")  "<<setfill(' ');
                reporte<<arrEmpresasRegistradas[i].dni<<"  ";
                reporte<<setw(INTERLINEADO*2)<<left
                        <<arrEmpresasRegistradas[i].nombre<<right;
                reporte<<setw(INTERLINEADO+5)<<left
                        <<arrEmpresasRegistradas[i].distrito<<right;
                for (j = 0; j < arrEmpresasRegistradas[i].numPlacas; j++) {
                        if (j>0) {
                                reporte<<'/';
                        }
                        reporte<<arrEmpresasRegistradas[i].placas[j];
                }
                reporte<<setw(INTERLINEADO*3-8*j-j)<<' ';
                ImprimirFecha(reporte,arrEmpresasRegistradas[i].fechaDeInfraccion);
                reporte<<setw(INTERLINEADO/2)<<' ';
                ImprimirFecha(reporte,arrEmpresasRegistradas[i].fechaDePago);
                reporte<<setw(INTERLINEADO-5)<<arrEmpresasRegistradas[i].totalPagado;
                reporte<<setw(INTERLINEADO-5)<<arrEmpresasRegistradas[i].totalAdeudado;
                reporte<<setw(INTERLINEADO-5)<<arrEmpresasRegistradas[i].cantidadFaltas<<endl;
                totalPagado+=arrEmpresasRegistradas[i].totalPagado;
                totalDeuda+=arrEmpresasRegistradas[i].totalAdeudado;
                cantidad+=arrEmpresasRegistradas[i].cantidadFaltas;
        }
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        reporte<<setw(INTERLINEADO*5+69)<<"TOTALES:";
        reporte<<setw(INTERLINEADO-5)<<totalPagado;
        reporte<<setw(INTERLINEADO-5)<<totalDeuda;
        reporte<<setw(INTERLINEADO-5)<<cantidad<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        reporte<<setw((MAX_CAR+21)/2)<<"TABLA DE INFRACCIONES"<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        reporte<<setw(INTERLINEADO/2)<<' ';
        reporte<<"CODIGO"<<
                setw(INTERLINEADO-8)<<"MULTA"<<
                setw(INTERLINEADO-2)<<"DESCRIPCION"<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        for (int i = 0; i < numInfracciones; i++) {
                reporte<<setw(INTERLINEADO/2)<<' ';
                reporte<<left<<setw(INTERLINEADO/2)<<arrTablaDeInfracciones[i].codigo<<right;
                reporte<<setw(INTERLINEADO/2)<<arrTablaDeInfracciones[i].multa;
                reporte<<setw(INTERLINEADO/4)<<' ';
                reporte<<left<<setw(INTERLINEADO)<<arrTablaDeInfracciones[i].descripcion<<endl;
        }
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
}

//funciones Secundarias

void ImprimirFecha(ofstream &reporte,struct Fecha fecha) {
        int dd,mm,aa;
        dd=fecha.dd;
        mm=fecha.mm;
        aa=fecha.aa;
        reporte<<setw(2)<<setfill('0')<<dd<<'/';
        reporte<<setw(2)<<setfill('0')<<mm<<'/';
        reporte<<setw(4)<<setfill(' ')<<aa;
}

void ImprimirNVecesCar(ofstream &reporte,char car,int size) {
        for (int i = 0; i < size; i++) {
                reporte<<car;
        }
        reporte<<endl;
}

void IntercambiarInfraccion(struct TablaDeInfracciones &TablaDeInfracciones1,
        struct TablaDeInfracciones &TablaDeInfracciones2) {
        struct TablaDeInfracciones aux;
        aux=TablaDeInfracciones1;
        TablaDeInfracciones1=TablaDeInfracciones2;
        TablaDeInfracciones2=aux;
}

void IntercambiarEmpresa(struct EmpresasRegistradas &EmpresaRegistrada1,
        struct EmpresasRegistradas &EmpresaRegistrada2) {
        struct EmpresasRegistradas aux;
        aux=EmpresaRegistrada1;
        EmpresaRegistrada1=EmpresaRegistrada2;
        EmpresaRegistrada2=aux;
}

int BusquedaInfraccion(struct TablaDeInfracciones *arrTablaDeInfracciones,
        int numInfracciones,char *codInfrac) {
        for (int i=0;i<numInfracciones;i++) {
                if (strcmp(arrTablaDeInfracciones[i].codigo,codInfrac)==0) return i;
        }
        return NO_ENCONTRADO;
}

void EvaluarReciente(struct Fecha &fechaDePago,
                                int fecha,int dd,int aa,int mm) {
        if (fechaDePago.fecha<fecha or  fechaDePago.fecha==0) {
                fechaDePago.fecha=fecha;
                fechaDePago.dd=dd;
                fechaDePago.mm=mm;
                fechaDePago.aa=aa;
        }
}

void EvaluarMasAntiguo(struct Fecha &fechaDeInfraccion,int fecha,int dd,int mm,int aa) {
        if (fechaDeInfraccion.fecha==0 or fecha<fechaDeInfraccion.fecha) {
                fechaDeInfraccion.fecha=fecha;
                fechaDeInfraccion.dd=dd;
                fechaDeInfraccion.mm=mm;
                fechaDeInfraccion.aa=aa;
        }
}

int BusquedaPlaca(struct EmpresasRegistradas *arrEmpresasRegistradas,
        int numEmpresas,char *placa) {
        for (int i=0;i<numEmpresas;i++) {
                for (int j=0;j<arrEmpresasRegistradas[i].numPlacas;j++) {
                        if (strcmp(arrEmpresasRegistradas[i].placas[j],placa)==0) return i;
                }
        }
        return NO_ENCONTRADO;
}

int ComprimirFecha(int dd,int mm,int aa) {
        return aa*10000+mm*100+dd;
}

int BusquedaInt(struct EmpresasRegistradas *arrEmpresasRegistradas,
        int numEmpresas,int dni) {
        for (int i=0;i<numEmpresas;i++) {
                if (arrEmpresasRegistradas[i].dni==dni) return i;
        }
        return NO_ENCONTRADO;
}

char *LeerCadenaExacta(ifstream &arch,char delimitador) {
        char *ptr,aux[MAX_TEXTO];
        arch>>ws;
        arch.getline(aux,MAX_TEXTO,delimitador);
        if (arch.eof())return NULL_PTR;
        convertirMayusculas(aux);
        ptr=new char[strlen(aux)+1];
        strcpy(ptr,aux);
        return ptr;
}
void convertirMayusculas(char *aux) {
        for (int i=0;aux[i];i++) {
                if (aux[i]>='a' and aux[i]<='z') aux[i]-='a'-'A';
        }
}