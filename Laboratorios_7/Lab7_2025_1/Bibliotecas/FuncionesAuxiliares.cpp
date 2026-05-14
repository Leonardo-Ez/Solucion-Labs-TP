//
// Created by CompuCraft Lenovo i5 on 29/10/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "FuncionesAuxiliares.h"
#define MAX_EMPRESAS 50
#define NO_ENCONTRADO -1
#define INTERLINEADO 20
#define MAX_CAR 230
//funciones Principales
void InicializarCadenaPlacas(char **placasEmpresas) {
    char *placasPlacas;
    for (int i=0;i<MAX_EMPRESAS;i++) {
        placasPlacas=new char[60];
        for (int k=0;k<60;k++) {
            placasPlacas[k]=0;
        }
        placasEmpresas[i]=placasPlacas;
    }
}

void LeerDatosArchivoEmpresas(const char *NombArch,
        int *dni,char **nombreEmpresas,char **distritoEmpresas,
        int &numEmpresas) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if (!arch.is_open()) {
        cout<<"Error al abrir el archivo: "<<NombArch<<endl;
        exit(1);
    }
    int dni1;
    char *ptrNombre,*ptrDistrito;
    numEmpresas=0;
    while (true) {
        arch >> dni1;
        if (arch.eof()) break;
        //lectura de las comas
        arch.get();
        ptrNombre=LeerCadenaExacta(arch,',',true);
        ptrDistrito=LeerCadenaExacta(arch,'\n',true);
        //asignar a arreglos:
        dni[numEmpresas]=dni1;
        nombreEmpresas[numEmpresas]=ptrNombre;
        distritoEmpresas[numEmpresas]=ptrDistrito;
        numEmpresas++;
    }
}
void LeerDatosPlacasRegistradas(const char *NombArch,
        int *dni,char **placasEmpresas,int numEmpresas) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if (!arch.is_open()) {
        cout<<"Error al abrir el archivo: "<<NombArch<<endl;
        exit(1);
    }
    int dniComp,posDNI;
    char placa[10];
    bool Igual;
    while (true) {
        arch >> dniComp;
        if (arch.eof()) break;
        arch>>placa;
        posDNI=BuscarInt(dni,numEmpresas,dniComp);
        if (posDNI!=NO_ENCONTRADO) {
            Igual=VerificarSiEstaLaPlaca(placasEmpresas[posDNI],placa);
            if (!Igual) {
                Concatenar(placasEmpresas[posDNI],placa);
            }
        }
    }
}

void ReportePruebaImpresion(const char*NombArch,
        int *dni,char **nombreEmpresas,char **distritoEmpresas,
        char **placasEmpresas,int numEmpresas) {
    //apertura de archivo:
    ofstream reporte(NombArch,ios::out);
    if (!reporte.is_open()) {
        cout<<"Error al abrir el archivo: "<<NombArch<<endl;
        exit(1);
    }
    reporte<<left<<setw(INTERLINEADO)<<"DNI"
        <<setw(INTERLINEADO*3)<<"NOMBRE"<<
            setw(INTERLINEADO*2)<<"DISTRITO"<<
            setw(INTERLINEADO*2)<<"PLACAS REG."<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
    for (int i=0;i<numEmpresas;i++) {
        reporte<<left<<setw(INTERLINEADO)<<dni[i]
       <<setw(INTERLINEADO*3)<<nombreEmpresas[i]<<
           setw(INTERLINEADO*2)<<distritoEmpresas[i]<<
           setw(INTERLINEADO*2)<<placasEmpresas[i]<<endl;
    }

}

void LeerDatosArchivoInfrac(const char*NombArch,
        char *codLetInfracc,int *codNumInfracc,
        double *multasInfracc,int &numInfracc) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if (!arch.is_open()) {
        cout<<"Error al abrir el archivo: "<<NombArch<<endl;
        exit(1);
    }
    int cod;
    char lCod;
    double multa;
    numInfracc=0;
    while (true) {
        arch >> lCod;
        if (arch.eof()) break;
        arch>>cod;
        arch.get();
        arch>>multa;
        while (arch.get()!='\n');
        //asignar a los arreglos:
        codNumInfracc[numInfracc]=cod;
        multasInfracc[numInfracc]=multa;
        codLetInfracc[numInfracc]=lCod;
        numInfracc++;
    }
}

void VerificarLecturaInfracc(const char*NombArch,
        char *codLetInfracc,int *codNumInfracc,
        double *multasInfracc,int numInfracc) {
    //apertura de archivo:
    ofstream reporte(NombArch,ios::out);
    if (!reporte.is_open()) {
        cout<<"Error al abrir el archivo: "<<NombArch<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    reporte<<"CODIGO"<<
        setw(INTERLINEADO)<<"MULTA"<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
    for (int i=0;i<numInfracc;i++) {
        reporte<<codLetInfracc[i]<<codNumInfracc[i]<<
            setw(INTERLINEADO)<<multasInfracc[i]<<endl;
    }
}


void LeerDatosArchivoInfraccionesCometidas(const char*NombArch,
    char **placasEmpresas,int numEmpresas,int *fechaAntigua,int *fechaPagoReciente,
    int *cantidadFaltas,double *totalPagoLeve,double *totalPagadoGraves,
    double *totalPagadoMuyGraves,char *codLetInfracc,
    int *codNumInfracc,double *multasInfracc,int numInfracc) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if (!arch.is_open()) {
        cout<<"Error al abrir el archivo: "<<NombArch<<endl;
        exit(1);
    }
    int dd,fecha,codInfrac,posInfracc,fechaPago,posEmpresa;
    char lInfrac,pagado,car;
    char placa[10];
    while (true) {
        arch >> dd;
        if (arch.eof()) break;
        fecha=LeerFechaIncompleta(arch,dd);
        arch.get();
        arch.getline(placa,10,',');
        arch>>lInfrac>>codInfrac>>car>>pagado;
        if (pagado=='P') {
            arch>>car>>dd;
            fechaPago=LeerFechaIncompleta(arch,dd);
        }
        posInfracc=BuscarInt(codNumInfracc,numInfracc,codInfrac);
        if (posInfracc!=NO_ENCONTRADO and codLetInfracc[posInfracc]==lInfrac) {
            posEmpresa=BuscarPlacas(placasEmpresas,numEmpresas,placa);
            if (posEmpresa!=NO_ENCONTRADO) {
                cantidadFaltas[posEmpresa]++;
                ProcesarTotales(totalPagoLeve, totalPagadoGraves,
                    totalPagadoMuyGraves, multasInfracc, posInfracc,
                    posEmpresa, lInfrac);
                ProcesarMasAntigua(fechaAntigua[posEmpresa],fecha);
                if (pagado=='P') {
                    ProcesarPagoReciente(fechaPagoReciente[posEmpresa],fechaPago);
                }
            }
        }
    }
}
void OrdenarArreglos(int *dni,char **nombreEmpresas,char **distritoEmpresas,
        char **placasEmpresas,int *fechaAntigua,int *fechaPagoReciente,
        int *cantidadFaltas,double *totalPagoLeve,double *totalPagadoGraves,
        double *totalPagadoMuyGraves,int numEmpresas) {
    for(int i=0;i<numEmpresas-1;i++) {
        for(int j=i+1;j<numEmpresas;j++) {
            if (fechaAntigua[i]>fechaAntigua[j] or
                (fechaAntigua[i]==fechaAntigua[j] and 0<strcmp(nombreEmpresas[i],nombreEmpresas[j]))) {
                Intercambiar_int(dni[i],dni[j]);
                Intercambiar_ptr_char(nombreEmpresas[i],nombreEmpresas[j]);
                Intercambiar_ptr_char(distritoEmpresas[i],distritoEmpresas[j]);
                Intercambiar_ptr_char(placasEmpresas[i],placasEmpresas[j]);
                Intercambiar_int(fechaAntigua[i],fechaAntigua[j]);
                Intercambiar_int(fechaPagoReciente[i],fechaPagoReciente[j]);
                Intercambiar_int(cantidadFaltas[i],cantidadFaltas[j]);
                Intercambiar_double(totalPagoLeve[i],totalPagoLeve[j]);
                Intercambiar_double(totalPagadoGraves[i],totalPagadoGraves[j]);
                Intercambiar_double(totalPagadoMuyGraves[i],totalPagadoMuyGraves[j]);
            }
        }
    }
}

void ImprimirReporte(const char *NombArch,
    int *dni,char **nombreEmpresas,char **distritoEmpresas,
    char **placasEmpresas,int *fechaAntigua,int *fechaPagoReciente,
    int *cantidadFaltas,double *totalPagoLeve,double *totalPagadoGraves,
    double *totalPagadoMuyGraves,int numEmpresas) {
    //apertura de archivo:
    ofstream reporte(NombArch,ios::out);
    if (!reporte.is_open()) {
        cout<<"Error al abrir el archivo: "<<NombArch<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    ImprimirEncabezado(reporte);
    for (int i=0;i<numEmpresas;i++) {
        reporte<<setw(2)<<setfill('0')<<i+1<<setfill(' ')<<')'
        <<setw(INTERLINEADO/2)<<dni[i]<<"  ";
        reporte<<setw(INTERLINEADO*2+5)<<left<<nombreEmpresas[i];
        reporte<<setw(INTERLINEADO+10)<<distritoEmpresas[i];
        reporte<<setw(INTERLINEADO*2+10)<<placasEmpresas[i]<<right;
        reporte<<setw(2)<<' ';
        ImprimirFecha(reporte,fechaAntigua[i]);
        reporte<<setw(2)<<' ';
        ImprimirFecha(reporte,fechaPagoReciente[i]);
        reporte<<setw(INTERLINEADO)<<totalPagoLeve[i];
        reporte<<setw(INTERLINEADO-7)<<totalPagadoGraves[i];
        reporte<<setw(INTERLINEADO-6)<<totalPagadoMuyGraves[i];
        reporte<<setw(INTERLINEADO-10)<<cantidadFaltas[i]<<endl;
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
    reporte<<setw(4)<<setfill(' ')<<aa;
}

//funciones Secundarias

void ImprimirEncabezado(ofstream &reporte) {
    reporte<<setw((MAX_CAR+25)/2)<<"MINISTERIO DE TRANSPORTES"<<endl;
    reporte<<setw((MAX_CAR+35)/2)<<"LISTADO DE INFRACCIONES POR EMPRESA"<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw(INTERLINEADO*2)<<"EMPRESA";
    reporte<<setw(INTERLINEADO*2+71)<<"FECHA INF.";
    reporte<<setw(INTERLINEADO-7)<<"FECHA PAGO";
    reporte<<setw(INTERLINEADO*2-3)<<"TOTAL PAGO";
    reporte<<setw(INTERLINEADO+3)<<"CANTIDAD"<<endl;
    reporte<<"No."<<setw(INTERLINEADO/2-5)<<"DNI";
    reporte<<setw(INTERLINEADO-7)<<"NOMBRE";
    reporte<<setw(INTERLINEADO+27)<<"DISTRITO";
    reporte<<setw(INTERLINEADO+8)<<"PLACAS";
    reporte<<setw(INTERLINEADO+35)<<"MAS ANTIGUA";
    reporte<<setw(INTERLINEADO-6)<<"MAS RECIENTE";
    reporte<<setw(INTERLINEADO)<<"LEVES";
    reporte<<setw(INTERLINEADO-7)<<"GRAVES";
    reporte<<setw(INTERLINEADO-6)<<"MUY GRAVES";
    reporte<<setw(INTERLINEADO-7)<<"DE FALTAS"<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
}

void ImprimirNvecesCar(ofstream &reporte,char car,int size,bool salto) {
    for (int i=0;i<size;i++) {
        reporte<<car;
    }
    if (salto) reporte<<endl;
}

void Intercambiar_int(int &dato1,int &dato2) {
    int aux;
    aux=dato1;
    dato1=dato2;
    dato2=aux;
}
void Intercambiar_double(double &dato1,double &dato2 ) {
    double aux;
    aux=dato1;
    dato1=dato2;
    dato2=aux;
}
void Intercambiar_ptr_char(char *&dato1,char *&dato2 ) {
    char *aux;
    aux=dato1;
    dato1=dato2;
    dato2=aux;
}

void ProcesarPagoReciente(int &fechaPagoReciente,int fechaPago) {
    if (fechaPago>fechaPagoReciente) {
        fechaPagoReciente=fechaPago;
    }
}

void ProcesarMasAntigua(int &fechaAntigua,int fecha) {
    if (fechaAntigua==0 or fecha<fechaAntigua) {
        fechaAntigua=fecha;
    }
}
void ProcesarTotales(double *totalPagoLeve, double *totalPagadoGraves,
    double *totalPagadoMuyGraves, double *multasInfracc,
    int posInfracc, int posEmpresa, char lInfrac) {
    if (lInfrac=='M') {
        totalPagadoMuyGraves[posEmpresa]+=multasInfracc[posInfracc];
    }
    else {
        if (lInfrac=='L') {
            totalPagoLeve[posEmpresa]+=multasInfracc[posInfracc];
        }
        else {
            totalPagadoGraves[posEmpresa]+=multasInfracc[posInfracc];
        }
    }
}

int BuscarPlacas(char **placasEmpresas,int numEmpresas,char *placa) {
    bool Igual;
    for (int i=0;i<numEmpresas;i++) {
        Igual=VerificarSiEstaLaPlaca(placasEmpresas[i],placa);
        if (Igual) return i;
    }
    return NO_ENCONTRADO;
}

int LeerFechaIncompleta(ifstream &arch,int dd) {
    int mm,aa;
    char car;
    arch>>car>>mm>>car>>aa;
    return aa*10000+mm*100+dd;
}

void Concatenar(char *placasEmpresas,char *placa) {
    int num;
    num=strlen(placasEmpresas);
    if (num>0) {
        placasEmpresas[num]='/';
    }
    strcat(placasEmpresas,placa);
}

bool VerificarSiEstaLaPlaca(const char *listaDePlacas,char *placa) {
    char placaComp[10]{};
    for (int i=0;listaDePlacas[i];i+=8) {
        copiarPlaca(placaComp,listaDePlacas,i);
        if (strcmp(placa,placaComp)==0) return true;
        i++;
    }
    return false;
}

void copiarPlaca(char *placaComp,const char *listaDePlacas,int i) {
    for (int j=0;j<8;j++) {
        placaComp[j]=listaDePlacas[i];
        i++;
    }
    placaComp[8]='\0';
}

int BuscarInt(int *arrInt,int numDatos,int aBuscar) {
    for (int i=0;i<numDatos;i++) {
        if (arrInt[i]==aBuscar) return i;
    }
    return NO_ENCONTRADO;
}

char *LeerCadenaExacta(ifstream &arch,char delimitador,bool mayusculas) {
    char *ptr,cadenaAux[100];
    arch.getline(cadenaAux,100,delimitador);
    ptr=new char[strlen(cadenaAux)+1];
    if (mayusculas) {
        for (int i=0;cadenaAux[i];i++) {
            if (cadenaAux[i]>='a' and cadenaAux[i]<='z') cadenaAux[i]-='a'-'A';
        }
    }
    strcpy(ptr,cadenaAux);
    return ptr;
}