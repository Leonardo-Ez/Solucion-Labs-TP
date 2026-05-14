//
// Created by aml on 15/09/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAXC_CAR 170
#define INTERLINEADO 20

//funciones principales:
void ImprimirEncabezado(ofstream &reporte) {
    reporte<<setw((MAXC_CAR+35)/2)<<"EMPRESA DE OPINION DE MERCADO S. A."<<endl;
    ImprimirNCaracteres(reporte,'=',MAXC_CAR,true);
}

void ProcesarDatos(ofstream &reporte,ifstream &archivoReg,
    int &cantidadTelevidentes,int &TiempoPromedio,
    double &porcentajeMujeres){
    int cantidad=0,N_mujeres=0;
    int DNI;
    double porcentaje;
    ImprimirEncabezadoRegistro(reporte);
    while (true) {
        archivoReg>>DNI;
        if (archivoReg.eof()) break;
        procesarTelevidente(reporte,archivoReg,DNI,TiempoPromedio,
            cantidad,porcentajeMujeres,N_mujeres);
        cantidadTelevidentes++;
    }
    TiempoPromedio=TiempoPromedio/cantidad;
    porcentaje=porcentajeMujeres/(N_mujeres);
    cout<<porcentajeMujeres<<"  "<<N_mujeres<<endl;
    porcentajeMujeres=porcentaje;
}

void ImprimirEstadisticas(ofstream &reporte,int cantidadTelevidentes,
    int TiempoPromedio,double porcentajeMujeres) {
    ImprimirNCaracteres(reporte,'=',MAXC_CAR,true);
    reporte<<setw(INTERLINEADO/2)<<" "
    <<"ESTADISTICAS OBTENIDAS: "<<endl;
    reporte<<setw(INTERLINEADO/2)<<" "
    <<left<<setw(INTERLINEADO*3)<<"Cantidad de televidentes registrados"<<
        right<<cantidadTelevidentes<<endl;
    reporte<<setw(INTERLINEADO/2)<<" "
    <<left<<setw(INTERLINEADO*3)<<"Tiempo promedio que ven en los menores y adultos"<<
        right;
    ImprimirHora(reporte,TiempoPromedio);
    reporte<<endl;
    reporte<<setw(INTERLINEADO/2)<<" "
    <<left<<setw(INTERLINEADO*3)<<"Porcentaje de mujeres que ve TVPUCP"<<
        right<<porcentajeMujeres<<'%'<<endl;
    ImprimirNCaracteres(reporte,'=',MAXC_CAR,true);
}



//funciones secundarias:
void procesarTelevidente(ofstream &reporte,ifstream &archivoReg,int DNI,
    int &TiempoPromedio,int &cantidad,double &porcentajeMujeres,int &N_mujeres) {
    int fechaNacimiento,tiempo_Total=0;
    char sexo,compania;
    archivoReg>>sexo;
    reporte<<left<<setw(INTERLINEADO/2)<<DNI<<right;
    LeerImprimirNombre(reporte,archivoReg,' ','-',54);
    ProcesarSexo(reporte,sexo);
    archivoReg>>compania;
    fechaNacimiento=Leerfecha(archivoReg);
    ProcesarFechaNacimiento(reporte,fechaNacimiento);
    ProcesarCompania(reporte,compania);
    procesarCanales(reporte,archivoReg,tiempo_Total);
    procesarCantidadPromedio(TiempoPromedio,fechaNacimiento,tiempo_Total,cantidad);
    procesarMujeres(sexo,compania,porcentajeMujeres,N_mujeres);
}

void procesarMujeres(char sexo,char compania,double &porcentajeMujeres,int &N_mujeres) {
    if (sexo=='F') {
        N_mujeres++;
        if (compania=='A') {
            porcentajeMujeres++;
        }
    }
}

void procesarCantidadPromedio(int &TiempoPromedio,int fechaNacimiento,
    int tiempo_Total,int &cantidad) {
    int fecha1=comprimirFecha(1,1,2009);
    int fecha2=comprimirFecha(1,1,1988);
    if (fechaNacimiento>=fecha1 or fechaNacimiento<=fecha2) {
        TiempoPromedio+=tiempo_Total;
        cantidad++;
    }
}

void procesarCanales(ofstream &reporte,ifstream &archivoReg,int &tiempo_Total) {
    int canal, horaInicio,horaFin,duracion;
    archivoReg>>ws;
    while (true) {
        archivoReg>>canal;
        horaInicio=leerHora(archivoReg);
        horaFin=leerHora(archivoReg);
        ImprimirDatos(reporte,horaFin,horaInicio,canal,duracion);
        tiempo_Total+=duracion;
        if (archivoReg.get() == '\n') break;
    }
    ImprimirTiempototal(reporte,tiempo_Total);
}

void ImprimirTiempototal(ofstream &reporte,int tiempo_Total) {
    reporte<<setw(INTERLINEADO*8)<<"TIEMPO TOTAL: ";
    ImprimirHora(reporte,tiempo_Total);
    reporte<<endl;
}

void ImprimirDatos(ofstream &reporte,int horaFin,int horaInicio,int canal,
    int &duracion) {
    reporte<<right<<setw(INTERLINEADO*6)<<canal;
    reporte<<setw(INTERLINEADO/5)<<" ";
    ImprimirHora(reporte,horaInicio);
    reporte<<" - ";
    ImprimirHora(reporte,horaFin);
    duracion=horaFin-horaInicio;
    reporte<<setw(INTERLINEADO/5)<<" ";
    ImprimirHora(reporte,duracion);
    reporte<<endl;
}

void ImprimirHora(ofstream &reporte,int horaInicio) {
    int hh,mm,ss;
    hh=horaInicio/3600;
    horaInicio=horaInicio%3600;
    mm=horaInicio/60;
    horaInicio=horaInicio%60;
    ss=horaInicio;
    reporte<<setw(2)<<setfill('0')<<hh<<":";
    reporte<<setw(2)<<setfill('0')<<mm<<":";
    reporte<<setw(2)<<setfill('0')<<ss<<setfill(' ');
}

int leerHora(ifstream &archivoReg) {
    int hh,mm,ss;
    char car;
    archivoReg>>hh>>car>>mm>>car>>ss;
    return ComprimirHora(hh,mm,ss);
}
int ComprimirHora(int hh,int mm,int ss) {
    return hh*3600+mm*60+ss;
}

void ProcesarCompania(ofstream &reporte,char compania) {
    if (compania=='A') {
        reporte<<setw(INTERLINEADO-3)<<"TVPUCP"<<endl;
    }
    else {
        if (compania=='B') {
            reporte<<setw(INTERLINEADO-3)<<"CableMas"<<endl;
        }
        else {
            reporte<<setw(INTERLINEADO-2)<<"TPVision"<<endl;
        }
    }
}

void ProcesarFechaNacimiento(ofstream &reporte,int fechaNacimiento) {
    int fecha1=comprimirFecha(1,1,2009);
    int fecha2=comprimirFecha(1,1,1988);
    if (fechaNacimiento>=fecha1) {
        reporte<<setw(INTERLINEADO)<<"MENOR";
    }
    else {
        if (fechaNacimiento>=fecha2) {
            reporte<<setw(INTERLINEADO)<<"JOVEN";
        }
        else {
            reporte<<setw(INTERLINEADO)<<"ADULTO";
        }
    }
}

int Leerfecha(ifstream &archivoReg) {
    int dd,mm,aa;
    char car;
    archivoReg>>dd>>car>>mm>>car>>aa;
    return comprimirFecha(dd,mm,aa);
}

int comprimirFecha(int dd,int mm,int aa) {
    return aa*10000+mm*100+dd;
}

void ProcesarSexo(ofstream &reporte,char sexo) {
    if (sexo=='F') {
        reporte<<setw(INTERLINEADO-17)<<"Femenino";
    }
    else if (sexo=='M') {
        reporte<<setw(INTERLINEADO-17)<<"Masculino";
    }
}

void LeerImprimirNombre(ofstream &reporte,ifstream &archivoReg,char delimitador,
    char reemplazar,int espaciosBlanco) {
    int imprimir,j=0;
    char car;
    archivoReg>>ws;
    while (true) {
        archivoReg.get(car);
        if (car==delimitador) break;
        if (car==reemplazar) car=' ';
        reporte.put(car);
        j++;
    }
    imprimir=espaciosBlanco-j;
    ImprimirNCaracteres(reporte,' ',imprimir,false);
}

void ImprimirEncabezadoRegistro(ofstream &reporte) {
    reporte<<left<<setw(51)<<"REGISTRO DE PREFERENCIAS DE LOS TELEVIDENTES"<<right<<endl;
    ImprimirNCaracteres(reporte,'=',MAXC_CAR,true);
    reporte<<left<<setw(INTERLINEADO/2)<<"DNI No."<<right;
    reporte<<left<<setw(INTERLINEADO*2)<<"NOMBRE"<<right;
    reporte<<setw(INTERLINEADO)<<"SEXO";
    reporte<<setw(INTERLINEADO)<<"CATEGORIA";
    reporte<<setw(INTERLINEADO)<<"CANAL";
    reporte<<setw(INTERLINEADO+4)<<"RANGO";
    reporte<<setw(INTERLINEADO+5)<<"DURACION"<<endl;
    ImprimirNCaracteres(reporte,'=',MAXC_CAR,true);


}

void ImprimirNCaracteres(ofstream &reporte,char car, int size, bool salto) {
    for(int i=0;i<=size;i++) {
        reporte<<car;
    }
    if (salto) {
        reporte<<endl;
    }
}

