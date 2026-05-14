//
// Created by CompuCraft Lenovo i5 on 12/10/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 150
#define INTERLINEADO 20

//funciones Principales:
int SolicitarFecha(int num) {
    int dd,mm,aa;
    char car;
    cout<<"INGRESE LA FECHA "<<num<<" FORMATO: (DD/MM/AA)"<<endl;
    cin>>dd>>car>>mm>>car>>aa;
    return ComprimirFecha(dd,mm,aa);
}
void ImprimirEncabezado(ofstream &reporte,int fecha1,int fecha2) {
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw((MAX_CAR+28)/2)<<"REPORTE DE VENTAS POR LIBROS"<<endl;
    reporte<<setw((MAX_CAR+33)/2 -29)<<"DESDE ";
    ImprimirFecha(fecha1,reporte);
    reporte<<" HASTA ";
    ImprimirFecha(fecha2,reporte);
    reporte<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

void ProcesarDatos(ofstream &reporte,ifstream &archClientes,
    ifstream &archLibros,ifstream &archVentas,
    int &totalDeLibrosVendidos,double &TotalVentas) {
    int codLibro;
    double precio;
    char car;
    while (true) {
        archLibros>>codLibro;
        if (archLibros.eof())break;
        reporte<<"LIBRO: ";
        archLibros>>car;
        LeerImprimirNombre(reporte,archLibros,']',INTERLINEADO*3,true);
        archLibros>>car;
        reporte<<"AUTOR: ";
        LeerImprimirNombre(reporte,archLibros,'*',INTERLINEADO*2,true);
        archLibros>>precio;
        reporte<<"PRECIO: S/."<<precio<<endl;
        ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
        PorcesarLibros(reporte,archVentas,archClientes,codLibro,precio
            ,totalDeLibrosVendidos,TotalVentas);
    }
}

void ImprimirResumen(ofstream &reporte,
    int totalDeLibrosVendidos,double TotalVentas) {
    reporte<<"RESUMEN:"<<endl;
    reporte<<setw(INTERLINEADO*3)<<left<<"Total de libros vendidos:"<<
        right<<totalDeLibrosVendidos<<endl;
    reporte<<setw(INTERLINEADO*3)<<left<<"Total de ventas S/.: "<<
        right<<TotalVentas<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);


}
//funciones secundarias:

void PorcesarLibros(ofstream &reporte,ifstream &archVentas,
ifstream &archClientes,int codLibro,double precio,
int &totalDeLibrosVendidos,double &TotalVentas) {
    int codLibreria;
    int fecha,DNI,codComparar,calificacion,cantidad=0,sumCalificaciones=0;
    int mejorCalificacion=0,peorCalificacion=0,DniMejor,DniPeor;
    double total,promedioCal;
    archVentas.clear();
    archVentas.seekg(0,ios::beg);
    while (true) {
        archVentas>>codLibreria;
        if (archVentas.eof())break;
        fecha=LeerFecha(archVentas);
        while (true) {
            archVentas>>codComparar>>DNI>>calificacion;
            if (codComparar==codLibro) {
                if (cantidad<1) {
                    ImprimirEncabezadoLibrosVendidos(reporte);
                }
                ImprimirDatosCliente(reporte,archClientes,fecha,DNI,calificacion,codLibreria);
                VerficarMejorCalificacion(mejorCalificacion,DniMejor,DNI,calificacion);
                VerficarPeorCalificacion(peorCalificacion,DniPeor,DNI,calificacion);
                sumCalificaciones+=calificacion;
                cantidad++;
            }
            if (archVentas.get()=='\n')break;
        }
    }
    if (cantidad!=0) {
        total=cantidad*precio;
        promedioCal=(double)sumCalificaciones/cantidad;
        totalDeLibrosVendidos+=cantidad;
        TotalVentas+=total;
        ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
        reporte<<"Cantidades vendidas: "<<setw(INTERLINEADO)<<cantidad<<
            setw(INTERLINEADO)<<"TOTAL VENDIDAS"<<setw(INTERLINEADO)<<total<<endl;
        reporte<<"Promedio de calificaciones: "<<setw(INTERLINEADO)<<promedioCal<<endl;
        reporte<<"Mejor calificacion del cliente"<<setw(INTERLINEADO/2)<<DniMejor<<
            setw(INTERLINEADO)<<"Calificacion: "<<mejorCalificacion<<endl;
        reporte<<"Peor calificacion del cliente "<<setw(INTERLINEADO/2)<<DniPeor<<
            setw(INTERLINEADO)<<"Calificacion: "<<peorCalificacion<<endl;
    }
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}



void VerficarMejorCalificacion(int &mejorCalificacion,int &DniMejor,int dni,int calificacion) {
    if (mejorCalificacion<calificacion) {
        mejorCalificacion=calificacion;
        DniMejor=dni;
    }
}
void VerficarPeorCalificacion(int &peorCalificacion,int &DniPeor,int dni,int calificacion) {
    if (peorCalificacion!=0) {
        if (peorCalificacion>calificacion) {
            peorCalificacion=calificacion;
            DniPeor=dni;
        }
    }
    else {
        peorCalificacion=calificacion;
        DniPeor=dni;
    }
}

void ImprimirDatosCliente(ofstream &reporte,ifstream &archClientes,
    int fecha,int DNI,int calificacion,int codLibreria) {
    reporte<<codLibreria<<
        setw(INTERLINEADO)<<DNI<<" - ";
    BuscarImprimirNombre(reporte,archClientes,DNI);
    reporte<<setw(INTERLINEADO/2)<<" ";
    ImprimirFecha(fecha,reporte);
    reporte<<setw(INTERLINEADO)<<calificacion<<endl;
}

void BuscarImprimirNombre(ofstream &reporte,ifstream &archClientes,int DNI) {
    int DniComp;
    char tipo;
    archClientes.clear();
    archClientes.seekg(0,ios::beg);
    while (true) {
        archClientes>>DniComp;
        if (archClientes.eof())break;
        if (DniComp==DNI) {
            archClientes>>tipo;
            LeerImprimirNombre(reporte,archClientes,'\n',60,false);
            reporte<<tipo;
        }
        else {
            DescarteDeTexto(archClientes,'\n');
        }

    }
}


void ImprimirEncabezadoLibrosVendidos(ofstream &reporte) {
    reporte<<"LIBRERIA"<<
        setw(INTERLINEADO*2)<<"CLIENTE"<<
        setw(INTERLINEADO+22)<<"TIPO"<<
        setw(INTERLINEADO)<<"FECHA VENTA"<<
        setw(INTERLINEADO+6)<<"CALIFICACION"<<endl;
}

int LeerFecha(ifstream &arch) {
    int dd,mm,aa;
    char car;
    arch>>dd>>car>>mm>>car>>aa;
    return ComprimirFecha(dd,mm,aa);
}
void LeerImprimirNombre(ofstream &reporte,ifstream &archLibros,char delimitador,
    int size,bool mayuscula) {
    char car;
    int i=0,Imprimir;
    archLibros>>ws;
    while (true) {
        archLibros.get(car);
        if (car==delimitador) break;
        if (mayuscula) {
            if (car>='a' and car<='z') car-='a'-'A';
        }
        reporte.put(car);
        i++;
    }
    Imprimir=size-i;
    ImprimirNVecesCar(reporte,' ',Imprimir,false);
}

void DescarteDeTexto(ifstream &arch,char delimitador) {
    arch>>ws;
    while (arch.get()!=delimitador);
}

void ImprimirFecha(int fecha1,ofstream &reporte) {
    int dd,mm,aa;
    aa=fecha1/10000;
    fecha1%=10000;
    mm=fecha1/100;
    fecha1%=100;
    dd=fecha1;
    reporte<<setw(2)<<setfill('0')<<dd<<'/';
    reporte<<setw(2)<<setfill('0')<<mm<<'/';
    reporte<<setw(4)<<setfill(' ')<<aa;
}

int ComprimirFecha(int dd,int mm,int aa) {
    return aa*10000+mm*100+dd;
}
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto) {
    for(int i=0;i<size;i++) {
        reporte<<car;
    }
    if(salto) reporte<<endl;
}