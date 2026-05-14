//
// Created by aml on 29/09/2025.
//
#include <iomanip>
#include <iostream>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define NO_ENCONTRADO -1
#define MAX_CAR 130
#define INTERLINEADO 20
//funciones Principales:

void LeerDatosArchivo(ifstream &archLibros, int *codLibros,
    double *precio_libros, int &num_libros) {
    int codigo;
    double precio;
    num_libros=0;
    while (true) {
        //lectura de variables:
        archLibros>>codigo;
        if (archLibros.eof())break;
        descarteDeTexto(archLibros,' ');
        archLibros>>precio;
        //asignacion a los arreglos:
        codigo=codLibros[num_libros]=codigo;
        precio_libros[num_libros]=precio;
        num_libros++;
    }
}

void LeerDatosAutores(ifstream &archAutores,int *codAutores,int *codLibrosAutor,
        double *regalias,int &numAutores) {

    int codigo,codLibro;
    double regalia;
    numAutores=0;
    while (true) {
        //lectura de variables
        archAutores>>codigo;
        if (archAutores.eof())break;
        archAutores>>codLibro>>regalia;
        //asignacion a loas arreglos:
        codAutores[numAutores]=codigo;
        codLibrosAutor[numAutores]=codLibro;
        regalias[numAutores]=regalia;
        numAutores++;
    }
}
void SolicitarFechas(int &fecha1,int &fecha2) {
    int dd,mm,aa;
    char car;
    fecha2=0;
    fecha1=1;
    while (fecha2<fecha1) {
        cout<<"INGRESE DOS FECHAS(LA PRIMERA ANTERIOR A LA SEGUNDA) FORMATO: "<<endl;
        cout<<"dd/mm/aa"<<endl;
        cout<<"fecha 1:"<<endl;
        cin>>dd>>car>>mm>>car>>aa;
        fecha1=comprimirFecha(dd,mm,aa);
        cout<<"fecha 2:"<<endl;
        cin>>dd>>car>>mm>>car>>aa;
        fecha2=comprimirFecha(dd,mm,aa);
    }
}


void ProcesarDatosVenta(ifstream &archVentas,int *codLibros,double *precioLibros,
    int *cantidadVendida,double *montoRecaudado,int numLibros,
    int *codAutores,int *codLibrosAutor,double *regalias,
    double *montoARecibir,int numAutores,int fecha1,int fecha2) {
    int fecha,dd;
    while (true) {
        archVentas>>dd;
        if (archVentas.eof()) break;
        fecha=LeerFechaIncompleta(archVentas,dd);
        if (fecha>=fecha1 and fecha<=fecha2) {
            ProcesarLibros(archVentas, codLibros, precioLibros, cantidadVendida, montoRecaudado, numLibros, codLibrosAutor,
                           regalias, montoARecibir,numAutores);
        }
        else {
            //con ese caracter de delimitador descarta la linea
            descarteDeTexto(archVentas,'\n');
        }
    }

}



void ImprimirReporte(ofstream &reporte,int *codLibros,double *precioLibros,
                     int *cantidadVendida,double *montoRecaudado,int numLibros,
                     int *codAutores,int *codLibrosAutor,double *regalias,
                     double *montoARecibir,int numAutores,int fecha1,int fecha2) {
    reporte<<fixed<<setprecision(2);
    ImprimirEncabezadoReporte(reporte, fecha1, fecha2);
    for (int k=0;k<numLibros;k++) {
        ImprimirEncabezadoLibro(reporte, k);
        reporte<<setw(INTERLINEADO/2+2)<<codLibros[k]<<
            setw(INTERLINEADO-4)<<cantidadVendida[k]<<
            setw(INTERLINEADO)<<precioLibros[k]<<
            setw(INTERLINEADO-3)<<montoRecaudado[k]<<endl;
        ImprimirRegalias(reporte, codLibros[k], numAutores,codLibrosAutor,
            codAutores, regalias, montoARecibir);
        ImprimirNVecesCaracter(reporte,'=',MAX_CAR,true);
    }
}


//funciones Secundarias:
void ImprimirRegalias(ofstream &reporte, int codLibro,
    int numAutores,int *codLibrosAutor, int *codAutores, double *regalias,
    double *montoARecibir) {
    ImprimirEncabezadoRegalias(reporte);
    for (int i=0;i<numAutores;i++) {
        if (codLibrosAutor[i]==codLibro) {
            reporte<<setw(INTERLINEADO)<<codAutores[i]<<
                    setw(INTERLINEADO)<<regalias[i]<<'%'<<
                    setw(INTERLINEADO+4)<<montoARecibir[i]<<endl;
        }
    }
}
void ImprimirEncabezadoRegalias(ofstream &reporte) {
    reporte<<setw(INTERLINEADO+10)<<"REGALIAS PARA LOS AUTORES"<<endl;
    reporte<<setw(INTERLINEADO)<<"AUTOR";
    reporte<<setw(INTERLINEADO+10)<<"PORCENTAJE A RECIBIR";
    reporte<<setw(INTERLINEADO)<<"MONTO A RECIBIR"<<endl;
}
void ImprimirEncabezadoLibro(ofstream &reporte, int k) {
    reporte<<setw(2)<<setfill('0')<<k+1<<')'<<setfill(' ');
    reporte<<" LIBRO"<<
            setw(INTERLINEADO)<<"CANTIDAD"<<
            setw(INTERLINEADO)<<"PRECIO"<<
            setw(INTERLINEADO)<<"MONTO RECAUDADO"<<endl;
}

void ImprimirEncabezadoReporte(ofstream &reporte, int fecha1, int fecha2) {
    reporte<<setw((MAX_CAR+22)/2)<<"LIBRERIA LOS LIBROS_TP"<<endl;
    reporte<<setw((MAX_CAR+22)/2 -5)<<"VENTA DE LIBROS EN EL RANGO ";
    ImprimirFecha(reporte,fecha1);
    reporte<<setw(3)<<' ';
    ImprimirFecha(reporte,fecha2);
    reporte<<endl;
    ImprimirNVecesCaracter(reporte,'=',MAX_CAR,true);
}
void ImprimirNVecesCaracter(ofstream &reporte,char car,int size,bool salto) {
    for (int i=0;i<size;i++) {
        reporte<<car;
    }
    if (salto) reporte<<endl;
}

void ImprimirFecha(ofstream &reporte,int fecha2) {
    int dd,mm,aa;
    aa=fecha2/10000;
    fecha2=fecha2%10000;
    mm=fecha2/100;
    fecha2=fecha2%100;
    dd=fecha2;

    reporte<<setw(2)<<setfill('0')<<dd<<'/';
    reporte<<setw(2)<<setfill('0')<<mm<<'/';
    reporte<<setfill(' ')<<aa;
}

void ProcesarLibros(ifstream &archVentas, int *codLibros,
    double *precioLibros, int *cantidadVendida, double *montoRecaudado,
    int numLibros, int *codLibrosAutor, double *regalias,
    double *montoARecibir,int numAutor) {
    int codigo,cantidad,pos;
    double recaudado;
    while (true) {
        if (archVentas.get()=='\n')break;
        archVentas>>codigo>>cantidad;
        pos=busquedaInt(codLibros,codigo,numLibros);
        if (pos!=NO_ENCONTRADO) {
            cantidadVendida[pos]+=cantidad;
            montoRecaudado[pos]+=cantidad*precioLibros[pos];
            recaudado=montoRecaudado[pos];
            AsignarRegaliasAutores(numAutor, codLibrosAutor,
                regalias, montoARecibir, codigo, recaudado);
        }
    }
}
void AsignarRegaliasAutores(int numAutor, int *codLibrosAutor,
    double *regalias, double *montoARecibir,
    int codigo, double recaudado) {
    for (int i=0;i<numAutor;i++) {
        if (codLibrosAutor[i]==codigo) {
            montoARecibir[i]+=recaudado*regalias[i]/100;
        }
    }
}

int busquedaInt(int *Busqueda,int aBuscar,int size) {
    for (int i=0; i<size; i++) {
        if (Busqueda[i]==aBuscar) return i;
    }
    return NO_ENCONTRADO;
}

int LeerFechaIncompleta(ifstream &archVentas,int dd) {
    int mm,aa;
    char car;
    archVentas>>car>>mm>>car>>aa;
    return comprimirFecha(dd,mm,aa);
}


int comprimirFecha(int dd,int mm,int aa) {
    return aa*10000+mm*100+dd;
}

void descarteDeTexto(ifstream &arch,char delimitador) {
    /*
     * si esta funcion se le da de delimitador el caracter
     * '\n' sirve como descarte de linea
     */
    arch>>ws;
    while (arch.get()!=delimitador);
}