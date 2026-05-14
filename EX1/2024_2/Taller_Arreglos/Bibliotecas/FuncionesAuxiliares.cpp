//
// Created by CompuCraft Lenovo i5 on 12/10/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define INTERLINEADO 20
#define MAX_CAR 185
#define NO_ENCONTRADO -1
//funciones principales:
void LeerDatosArchivoLibros(const char *NombArch,
    int *codLibros,double *precioLibros,int &numLibros) {
    //apertura del archivo:
    ifstream arch(NombArch,ios::in);
    if (not arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares;
    int cod;
    char car;
    double precio;
    numLibros = 0;
    while (true) {
        arch>>cod;
        if (arch.eof())break;
        arch>>car;
        DescarteDeTexto(arch,']');
        arch>>car;
        DescarteDeTexto(arch,'*');
        arch>>precio;
        InsertarOrdenado(cod,precio,codLibros,precioLibros,numLibros);
    }
}

void VerificarLecturaDatosLibros(const char *NombArch,
    int *codLibros,double *precioLibros,int numLibros){
    //apertura del archivo:
    ofstream reporte(NombArch,ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    //variables principales:
    reporte<<"CODIGO"
        <<setw(INTERLINEADO)<<"PRECIO"<<endl;
    for (int i=0;i<numLibros;i++) {
        reporte<<codLibros[i]
            <<setw(INTERLINEADO)<<precioLibros[i]<<endl;
    }
}

void LeerDatosArchivoVentas(const char *NombArch,
    const int *codLibros,const double *precioLibros,int numLibros,
    int *unidadesVendidas,double *promCalificacion,double *totVnetas,
    int *fechaPrimeraVenta,int *dniPrimeraVenta,
    int *fechaUltimaVenta,int *dniUltimaVenta) {
    //apertura del archivo:
    ifstream arch(NombArch,ios::in);
    if (not arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares:
    int fecha,dni,codLibreria,calificacion,codLibro;
    double costo;
    int posLibro,i=0;
    while (true) {
        arch>>codLibreria;
        if (arch.eof())break;
        fecha=LeerFecha(arch);
        while (true) {
            arch>>codLibro>>dni>>calificacion;
            posLibro=BusquedaInt(codLibros,numLibros,codLibro);
            if (posLibro!=NO_ENCONTRADO) {
                unidadesVendidas[posLibro]++;
                costo=precioLibros[posLibro];
                promCalificacion[posLibro]+=calificacion;
                totVnetas[posLibro]+=costo;
                VerificarPrimeraVenta(fecha,dni,fechaPrimeraVenta[posLibro],
                    dniPrimeraVenta[posLibro]);
                VerificarUltimaVenta(fecha,dni,fechaUltimaVenta[posLibro],
                    dniUltimaVenta[posLibro]);
            }
            if (arch.get()=='\n')break;
        }
    }
    for (int i=0;i<numLibros;i++) {
        if (unidadesVendidas[i]>0) {
            promCalificacion[i]/=unidadesVendidas[i];
        }
    }

}


void ImprimirReporte(const char *NombArch,
    const int *codLibros,const double *precioLibros,int numLibros,
    const int *unidadesVendidas,const double *promCalificacion,const double *totVnetas,
    const int *fechaPrimeraVenta,const int *dniPrimeraVenta,
    const int *fechaUltimaVenta,const int *dniUltimaVenta) {
    //apertura del archivo:
    ofstream reporte(NombArch,ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    int totalUnidades=0;
    double totalVenta=0;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw((MAX_CAR+27)/2)<<"REPORTE DE VENTAS POR LIBRO"<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    reporte<<"#"<<
        setw(INTERLINEADO/3+2)<<"LIBRO"<<
        setw(INTERLINEADO+2)<<"PRECIO"<<
        setw(INTERLINEADO+11)<<"UNIDADES VENDIDAS"<<
        setw(INTERLINEADO)<<"PROM. CALIFICACION"<<
        setw(INTERLINEADO)<<"TOT. VENTAS"<<
        setw(INTERLINEADO+12)<<"PRIMERA VENTA"<<
        setw(INTERLINEADO*2)<<"ULTIMA VENTA"<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    for (int i=0;i<numLibros;i++) {
        reporte<<setw(3)<<setfill('0')<<i+1<<setfill(' ')<<')';
        reporte<<codLibros[i]<<
            setw(INTERLINEADO)<<precioLibros[i]<<
            setw(INTERLINEADO)<<unidadesVendidas[i];
        if (unidadesVendidas[i]>0) {
            reporte<<setw(INTERLINEADO+3)<<promCalificacion[i];
            reporte<<setw(INTERLINEADO+7)<<totVnetas[i];
            reporte<<setw(INTERLINEADO/2)<<' ';
            ImprimirFecha(reporte,fechaPrimeraVenta[i]);
            reporte<<setw(INTERLINEADO)<<dniPrimeraVenta[i];
            reporte<<setw(INTERLINEADO/2)<<' ';
            ImprimirFecha(reporte,fechaUltimaVenta[i]);
            reporte<<setw(INTERLINEADO)<<dniUltimaVenta[i]<<endl;
            totalUnidades+=unidadesVendidas[i];
            totalVenta+=totVnetas[i];
        }
        else {
            reporte<<setw(INTERLINEADO+3)<<'-';
            reporte<<setw(INTERLINEADO+7)<<'-';
            reporte<<setw(INTERLINEADO)<<'-';
            reporte<<setw(INTERLINEADO)<<'-';
            reporte<<setw(INTERLINEADO)<<'-';
            reporte<<setw(INTERLINEADO)<<'-'<<endl;
        }
    }
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    reporte<<"TOTALES"<<setw(INTERLINEADO*3-15)<<totalUnidades;
    reporte<<setw(INTERLINEADO*2+10)<<totalVenta<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

void OrdenarArreglos(int *codLibros,double *precioLibros,int numLibros,
            int *unidadesVendidas,double *promCalificacion,double *totVnetas,
            int *fechaPrimeraVenta,int *dniPrimeraVenta,
            int *fechaUltimaVenta,int *dniUltimaVenta) {
    for (int i=0;i<numLibros-1;i++) {
        for (int k=i+1;k<numLibros;k++) {
            if (unidadesVendidas[i]<unidadesVendidas[k] or
                (unidadesVendidas[i]==unidadesVendidas[k] and promCalificacion[i]>promCalificacion[k])) {
                CambiarInt(codLibros[i],codLibros[k]);
                CambiarDouble(precioLibros[i],precioLibros[k]);
                CambiarInt(unidadesVendidas[i],unidadesVendidas[k]);
                CambiarDouble(promCalificacion[i],promCalificacion[k]);
                CambiarDouble(totVnetas[i],totVnetas[k]);
                CambiarInt(fechaPrimeraVenta[i],fechaPrimeraVenta[k]);
                CambiarInt(dniPrimeraVenta[i],dniPrimeraVenta[k]);
                CambiarInt(fechaUltimaVenta[i],fechaUltimaVenta[k]);
                CambiarInt(dniUltimaVenta[i],dniUltimaVenta[k]);
            }
        }
    }
}

//funciones secundarias:

void CambiarInt(int &dato1,int &dato2) {
    int aux=dato1;
    dato1=dato2;
    dato2=aux;
}
void CambiarDouble(double &dato1,double &dato2) {
    double aux=dato1;
    dato1=dato2;
    dato2=aux;
}

void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto) {
    for (int i=0;i<size;i++) {
        reporte<<car;
    }
    if (salto) reporte<<endl;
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
void VerificarUltimaVenta(int fecha,int dni,int &fechaUltimaVenta,
                    int &dniUltimaVenta) {
    if (fecha>fechaUltimaVenta) {
        fechaUltimaVenta=fecha;
        dniUltimaVenta=dni;
    }
}

void VerificarPrimeraVenta(int fecha,int dni,int &fechaPrimeraVenta,
                    int &dniPrimeraVenta) {
    if (fechaPrimeraVenta!=0) {
        if (fecha<fechaPrimeraVenta) {
            fechaPrimeraVenta=fecha;
            dniPrimeraVenta=dni;
        }
    }
    else {
        fechaPrimeraVenta=fecha;
        dniPrimeraVenta=dni;
    }

}

int BusquedaInt(const int *arr,int size,int aBuscar) {
    for (int i=0; i<size; i++) {
        if (arr[i]==aBuscar) return i;
    }
    return NO_ENCONTRADO;
}

int LeerFecha(ifstream &arch) {
    int dd,mm,aa;
    char car;
    arch>>dd>>car>>mm>>car>>aa;
    return ComprimirFecha(dd,mm,aa);
}
int ComprimirFecha(int dd,int mm,int aa) {
    return aa*10000+mm*100+dd;
}


void InsertarOrdenado(int cod,double precio,
    int *codLibros,double *precioLibros,int &numLibros) {
    int i=numLibros-1;
    while (i>=0 and precioLibros[i]>precio) {
        precioLibros[i+1]=precioLibros[i];
        codLibros[i+1]=codLibros[i];
        i--;
    }
    codLibros[i+1]=cod;
    precioLibros[i+1]=precio;
    numLibros++;
}


void DescarteDeTexto(ifstream &arch,char delimitador) {
    arch>>ws;
    while (arch.get()!=delimitador);
}