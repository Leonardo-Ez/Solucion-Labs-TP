//
// Created by CompuCraft Lenovo i5 on 15/09/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 170
#define INTERLINEADO 20
//funciones Principales:
void ImprimirEncabezado(ofstream &reporte) {
    reporte<<setw((MAX_CAR+19)/2)<<"PLATAFORA TP Twitch"<<endl;
    reporte<<setw((MAX_CAR+33)/2)<<"REGISTRO DE LOS CANALES AFILIADOS"<<endl;
    reporte<<setw((MAX_CAR+54)/2)<<"FECGAS DE CREACION ENTRE EL 09/09/2022 Y EL 01/01/2023"<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
}

void ProcesarDatos(ofstream &reporte,ifstream &arch,int &cantidadStreams,
    int &duracionTotal,int &codigo,char &letraCodigo,
    double &IngresosPublicidad,double &MayoresIngresos) {
    int dd,duracion=0,numStreams=0,i=1;
    double Ingresos=0;
    while (true) {
        arch>>dd;
        if (arch.eof()) break;
        numStreams=0;
        procesarStreamer(reporte,arch,numStreams,duracionTotal,dd,codigo,
            letraCodigo,Ingresos,MayoresIngresos,i);
        cantidadStreams+=numStreams;
    }
        IngresosPublicidad=Ingresos;

}

void ImprimirResumenFinal(ofstream &reporte,int cantidadStreams,
    int duracionTotal,int codigo,char letraCodigo,
    double IngresosPublicidad,double MayoresIngresos) {
    reporte<<"RESUMEN FINAL"<<endl;
    reporte<<left<<setw(INTERLINEADO*3)<<"CANTIDAD TOTAL DE STREAMS COLOCADOS POR LOS CANALES"<<right<<
        setw(INTERLINEADO)<<cantidadStreams<<endl;
    reporte<<left<<setw(INTERLINEADO*3)<<"DURACION TOTAL DE STREAMS PUBLICADOS:"<<right<<
        setw(INTERLINEADO)<<" ";
    ImprimrHora(reporte,duracionTotal);
    reporte<<endl;
    reporte<<left<<setw(INTERLINEADO*3)<<"INGRESOS TOTALES POR STREAMS PUBLICADOS:"<<right<<
        setw(INTERLINEADO)<<"$"<<setw(7)<<IngresosPublicidad<<endl;
    reporte<<"CANAL CON MAYORES INGRESOS POR PUBLICIDAD: "<<
        setw(INTERLINEADO)<<letraCodigo<<codigo<<setw(INTERLINEADO)<<MayoresIngresos<<endl;;
}


//funciones secundarias:

void ImprimirEncabezadoCanal(ofstream &reporte, int i) {
    reporte<<"CANAL No"<<setw(4)<<i<<endl;
    reporte<<left<<setw(INTERLINEADO)<<"NOMBRE"<<right;
    reporte<<setw(INTERLINEADO)<<"CREADO EL";
    reporte<<setw(INTERLINEADO*2)<<"NUMERO DE SEGUIDORES"<<endl;
}

void ImprimirEncabezadoReproducciones(ofstream &reporte) {
    ImprimirNvecesCar(reporte,'-',MAX_CAR,true);
    reporte<<left<<setw(INTERLINEADO)<<"ULTIMAS REPRODUCCIONES:"<<endl;
    reporte<<left<<setw(INTERLINEADO)<<"FECHA DE PUBLICACION"<<right;
    reporte<<setw(INTERLINEADO)<<"TIEMPO DE DURACION";
    reporte<<setw(INTERLINEADO*2)<<"NUMERO DE REPRODUCCIONES"<<endl;
}

void procesarStreamer(ofstream &reporte,ifstream &arch,int &cantidadStreams,int &duracion,int dd,
                      int &codigo,char &letraCodigo,double &Ingresos,double &MayoresIngresos,int &i) {
    char IniCod;
    int fecha,Num_codigo,Nseguidores;
    int fecha1=comprimirFecha(9,9,2022);
    int fecha2=comprimirFecha(1,1,2023);
    fecha=LeerFechaIncompleta(arch,dd);
    double ingresos=0;
    if (fecha>fecha1 and fecha<fecha2) {
        arch>>IniCod>>Num_codigo;
        ImprimirEncabezadoCanal(reporte, i);
        LeerImprimirNombre(reporte,arch,' ',true,INTERLINEADO);
        reporte<<setw(INTERLINEADO)<<IniCod<<Num_codigo;
        reporte<<setw(INTERLINEADO/2)<<" ";
        ImprimirFecha(reporte,fecha);
        arch>>Nseguidores;
        reporte<<setw(INTERLINEADO)<<Nseguidores<<endl;
        ImprimirNvecesCar(reporte,'-',MAX_CAR,true);
        ImprimirEncabezadoReproducciones(reporte);
        ProcesarDatosStreams(reporte,arch,ingresos,duracion,cantidadStreams);
        Ingresos+=ingresos;
        verificarMayorIngresos(ingresos,MayoresIngresos,letraCodigo,IniCod,Num_codigo,codigo);
        i++;
    }
    else {
        //descarte de linea en caso no cumpla con el rango de fechas
        while (arch.get()!='\n');
    }
}
void verificarMayorIngresos(double Ingresos,double &MayoresIngresos,char &letraCodigo,char  IniCod,
    int Num_codigo,int &codigo) {
    if (Ingresos>MayoresIngresos) {
        MayoresIngresos=Ingresos;
        letraCodigo=IniCod;
        codigo=Num_codigo;
    }
}

void ProcesarDatosStreams(ofstream &reporte,ifstream &arch,
    double &ingresos,int &duracionF,int &cantidadStreams) {
    int fechaPublicado;
    double totalIngresos;
    int duracion,Nreproducciones,duracionTotal=0,ultimaFecha=0,totalRep=0;
    while (true) {
        fechaPublicado=LeerFecha(arch);
        duracion=leerTiempo(arch);
        arch>>Nreproducciones;
        ImprimirDatos(reporte,fechaPublicado,duracion,Nreproducciones);
        duracionTotal+=duracion;
        totalRep+=Nreproducciones;
        CompararUltimaPublicacion(fechaPublicado,ultimaFecha);
        cantidadStreams++;
        if (arch.get()=='\n') break;
    }
    duracionF+=duracionTotal;
    ingresos=((double)totalRep/1000)*3.25;
    ImprimirResumenCanal(reporte,duracionTotal,ultimaFecha,totalRep,ingresos);
}

void ImprimirResumenCanal(ofstream &reporte,int duracionTotal,
    int ultimaFecha,int totalRep,double Ingresos) {
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw(INTERLINEADO/2)<<" "<<"RESUMEN DEL CANAL"<<endl;
    reporte<<setw(INTERLINEADO/2)<<" "<<
        left<<setw(INTERLINEADO*2)<<"DURACION TOTAL DE LAS REPRODUCCIONES"<<right;
    ImprimrHora(reporte,duracionTotal);
    reporte<<endl;
    reporte<<setw(INTERLINEADO/2)<<" "<<
     left<<setw(INTERLINEADO*2)<<"ULTIMA PUBLICACION:"<<right;
    ImprimirFecha(reporte,ultimaFecha);
    reporte<<endl;
    reporte<<setw(INTERLINEADO/2)<<" "<<
     left<<setw(INTERLINEADO*2)<<"INGRESOS POR PUBLICIDAD:"<<right<<
         '$'<<Ingresos<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
}

void CompararUltimaPublicacion(int fechaPublicado,int &ultimaFecha) {
    if (fechaPublicado>ultimaFecha) {
        ultimaFecha=fechaPublicado;
    }
}

void ImprimirDatos(ofstream &reporte,int fechaPublicado,int duracion,
    int Nreproducciones) {
    reporte<<left<<setw(INTERLINEADO/2)<<" "<<right;
    ImprimirFecha(reporte,fechaPublicado);
    reporte<<setw(INTERLINEADO/2)<<" ";
    ImprimrHora(reporte,duracion);
    reporte<<setw(INTERLINEADO*2)<<Nreproducciones<<endl;


}

void ImprimrHora(ofstream &reporte,int duracion) {
    int hh,mm,ss;
    hh=duracion/3600;
    duracion=duracion%3600;
    mm=duracion/60;
    duracion=duracion%60;
    ss=duracion;

    reporte<<setw(2)<<setfill('0')<<hh<<':';
    reporte<<setw(2)<<setfill('0')<<mm<<':';
    reporte<<setw(2)<<setfill('0')<<ss<<setfill(' ');

}

int leerTiempo(ifstream &arch) {
    int hh,mm,ss;
    char car;
    arch>>hh>>car>>mm>>car>>ss;
    return comprimirHora(hh,mm,ss);
}
int comprimirHora(int hh,int mm,int ss) {
    return hh*3600+mm*60+ss;
}

int LeerFecha(ifstream &arch) {
    int dd,mm,aa;
    char car;
    arch>>dd>>car>>mm>>car>>aa;
    return comprimirFecha(dd,mm,aa);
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
    reporte<<aa<<setfill(' ');
}

void ImprimirNvecesCar(ofstream &reporte,char car,int size,bool salto) {
    for (int i=0;i<size;i++) {
        reporte.put(car);
    }
    if (salto) reporte<<endl;

}

void LeerImprimirNombre(ofstream &reporte,ifstream &arch,char delimitador,
    bool Mayuscula,int espaciosBlanco) {
    char car;
    int j=0,imprimir;
    arch>>ws;
    while (true) {
        arch.get(car);
        if (car==delimitador)break;
        if (Mayuscula) {
            if (car>='a' and car<='z') car-='a'-'A';
        }
        reporte.put(car);
        j++;
    }
    imprimir=espaciosBlanco-j;
    ImprimirNvecesCar(reporte,' ',imprimir,false);
}

int LeerFechaIncompleta(ifstream &arch,int dd) {
    int mm,aa;
    char car;
    arch>>car>>mm>>car>>aa;
    return comprimirFecha(dd,mm,aa);
}

int comprimirFecha(int dd,int mm,int aa) {
    return aa*10000+mm*100+dd;
}