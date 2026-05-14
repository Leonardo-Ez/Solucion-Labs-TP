//
// Created by CompuCraft Lenovo i5 on 14/09/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 150
#define INTERLINEADO 20
#define NO_ENCONTRADO -1


//funciones Principales

void ImprimirEncabezado(ofstream &reporte) {
    reporte<<setw((MAX_CAR+71)/2)<<"LISTADO DE LAS PERSONAS QUE PODRIAN ASISITIR A LAS SIGUIENTES PELICULAS"<<endl;
    ImprimirNvecesCaracter(reporte,'=',MAX_CAR,true);
}

void ProcesarCartelera(ofstream &reporte,
    ifstream &archCartelera,ifstream &archClientes) {
    int cod_distrito;
    while (true) {
        archCartelera >> cod_distrito;
        if (archCartelera.eof()) break;
        ImprimirEncabezadoDistrito(reporte,archCartelera,cod_distrito);
        ProcesarSalas(reporte,archCartelera,archClientes,cod_distrito);
    }

}



//funciones Secundarias

void ProcesarSalas(ofstream &reporte,ifstream &archCartelera,
    ifstream &archClientes,int cod_distrito) {
    int codigo_Sala,horaInicio,horaFin,duracion,cantidad=0;
    double costo_Entrada;
    char permiso;
    bool fin=false;
    archCartelera>>ws;
    while (true) {
        ImprimirEncabezadoSalas(reporte);
        archCartelera>>codigo_Sala>>costo_Entrada>>permiso;
        horaInicio=leerHora(archCartelera);
        horaFin=leerHora(archCartelera);
        descartarNombre(archCartelera,' ',fin);
        ImprimirDatos(reporte,codigo_Sala,costo_Entrada,permiso,
            horaInicio,horaFin);
        duracion=horaFin-horaInicio;
        cantidad=0;
        ImprimirNvecesCaracter(reporte,'-',MAX_CAR,true);
        ProcesarAsistentes(reporte,archClientes,cod_distrito,
            duracion,cantidad,permiso);
        if (fin)break;
    }

}

void ProcesarAsistentes(ofstream &reporte,ifstream &archClientes,
    int cod_distrito,int duracion,int cantidad,char permiso) {
    int cod_distrito_1,cod_distrito_2;
    int tiempoDuracion,horaInicio;
    char permiso_cli;
    archClientes.clear();
    archClientes.seekg(0,ios::beg);
    EncabezadoClientes(reporte);
    while (true) {
        archClientes >> cod_distrito_1;
        if (archClientes.eof())break;
        archClientes >> cod_distrito_2;
        if (cod_distrito_1==cod_distrito){
            horaInicio=leerHora(archClientes);
            tiempoDuracion=leerHora(archClientes);
            if (tiempoDuracion<duracion) {
                archClientes>>permiso_cli;
                if (permiso==permiso_cli) {
                    ImprimirCliente(reporte,archClientes,horaInicio,tiempoDuracion,permiso_cli);
                    cantidad++;
                }
                else {
                    while (archClientes.get()!='\n');
                }
            }
            else {
                while (archClientes.get()!='\n');
            }
        }
        else {
            if (cod_distrito_2==cod_distrito) {
                horaInicio=leerHora(archClientes);
                tiempoDuracion=leerHora(archClientes);
                if (tiempoDuracion<duracion) {
                    archClientes>>permiso_cli;
                    if (permiso==permiso_cli) {
                        ImprimirCliente(reporte,archClientes,horaInicio,tiempoDuracion,permiso_cli);
                        cantidad++;
                    }
                    else {
                        while (archClientes.get()!='\n');
                    }
                }
                else {
                    while (archClientes.get()!='\n');
                }
            }
            else {
                //descarte de linea
                while (archClientes.get()!='\n');
            }
        }
    }
    if (cantidad!=0) {
        ImprimirNvecesCaracter(reporte,'-',MAX_CAR,true);
        reporte<<"TOTAL DE PERSONAS: "<<cantidad<<endl;
    }
    else {
        reporte<<"Ningun cinefilo cumple con las condiciones para asistitr a este distrito"<<endl;

    }
    ImprimirNvecesCaracter(reporte,'=',MAX_CAR,true);
}


void ImprimirCliente(ofstream &reporte,ifstream &archClientes,int horaInicio,
    int duracion,char permiso_cli) {
    int DNI;
    archClientes>>DNI;
    reporte<<left<<setw(INTERLINEADO)<<DNI<<right;
    leerImprimirTexto(reporte,archClientes,60,' ','_');
    reporte<<setw(INTERLINEADO-1)<<" ";
    ImprimirHora(reporte,horaInicio);
    reporte<<setw(INTERLINEADO-1)<<" ";
    ImprimirHora(reporte,duracion);
    if (permiso_cli=='S') {
        reporte<<setw(INTERLINEADO)<<"SI"<<endl;
    }
    if (permiso_cli=='N') {
        reporte<<setw(INTERLINEADO)<<"NO"<<endl;
    }
}


void EncabezadoClientes(ofstream &reporte) {
    reporte<<"PERSONAS QUE PODRIAN ASISTIR"<<endl;
    reporte<<setw(INTERLINEADO/2)<<"DNI";
    reporte<<setw(INTERLINEADO)<<"NOMBRE";
    reporte<<setw(INTERLINEADO)<<"HORA";
    reporte<<setw(INTERLINEADO)<<"DURACION";
    reporte<<setw(INTERLINEADO)<<"ALIMENTOS"<<endl;
}

int LeerVerificarHora(ifstream &archClientes,int horaInicio) {
    int hora_Fin;
    hora_Fin=leerHora(archClientes);
    return hora_Fin-horaInicio;
}

void ImprimirDatos(ofstream &reporte,int codigo_Sala,double costo_Entrada,char permiso,
            int horaInicio,int horaFin) {
    int duracion;
    reporte<<setw(INTERLINEADO/2)<<codigo_Sala;
    reporte<<setw(INTERLINEADO)<<costo_Entrada;
    reporte<<setw(INTERLINEADO-1)<<" ";
    ImprimirHora(reporte,horaInicio);
    reporte<<setw(INTERLINEADO-1)<<" ";
    ImprimirHora(reporte,horaFin);
    duracion=horaFin-horaInicio;
    reporte<<setw(INTERLINEADO-1)<<" ";
    ImprimirHora(reporte,duracion);
    if (permiso=='S') {
        reporte<<setw(INTERLINEADO*2)<<"SI"<<endl;
    }
    if (permiso=='N') {
        reporte<<setw(INTERLINEADO*2)<<"NO"<<endl;
    }
}

void ImprimirHora(ofstream &reporte,int horaInicio) {
    int hh,mm,ss;
    hh=horaInicio/3600;
    horaInicio=horaInicio%3600;
    mm=horaInicio%60;
    horaInicio=horaInicio%60;
    ss=horaInicio;

    reporte<<setw(2)<<setfill('0')<<hh<<":";
    reporte<<setw(2)<<setfill('0')<<mm<<":";
    reporte<<setw(2)<<setfill('0')<<ss<<setfill(' ');

}

void ImprimirEncabezadoSalas(ofstream &reporte) {
    reporte<<setw(INTERLINEADO)<<"SALA";
    reporte<<setw(INTERLINEADO)<<"COSTO";
    reporte<<setw(INTERLINEADO)<<"INICIO";
    reporte<<setw(INTERLINEADO)<<"FIN";
    reporte<<setw(INTERLINEADO)<<"DURACION";
    reporte<<setw(INTERLINEADO*2)<<"SE PUEDE INGRESAR CON ALIMENTOS"<<endl;
}

void descartarNombre(ifstream &archCartelera,char delimitador,bool &fin) {
    char car;
    archCartelera>>ws;
    while (true) {
        archCartelera.get(car);
        if (car==delimitador) break;
        if (car=='\n') {
            fin=true;
            break;
        }
    }
}

int leerHora(ifstream &arch) {
    int hh,mm,ss;
    char car;
    arch>>hh>>car>>mm>>car>>ss;
    return ComprimirHora(hh,mm,ss);
}

int ComprimirHora(int hh,int mm,int ss) {
    return hh*3600+mm*60+ss;
}

void ImprimirEncabezadoDistrito(ofstream &reporte,ifstream &archCartelera,
    int cod_distrito) {
    reporte<<"DISTRITO: "<<setw(7)<<cod_distrito<<" - ";
    leerImprimirTexto(reporte,archCartelera,60,' ',0);
    reporte<<endl;
    ImprimirNvecesCaracter(reporte,'-',MAX_CAR,true);
}

void leerImprimirTexto(ofstream &reporte,ifstream &archCartelera,
    int espaciosBlanco,char delimitador,char reemplazar) {
    int j=0,Imprimir;
    char car;
    archCartelera >> ws;
    while (true) {
        archCartelera.get(car);
        if (car==delimitador or car=='\n')break;
        if (car==reemplazar) car=' ';
        reporte.put(car);
        j++;
    }
    Imprimir=espaciosBlanco-j;
    for (int i=0;i<=Imprimir;i++) {
        reporte.put(' ');
    }
}


void ImprimirNvecesCaracter(ofstream &reporte,char car,int size,bool salto) {
    for(int i=0;i<size;i++) {
        reporte<<car;
    }
    if (salto) reporte<<endl;
}

/*
 *
* if (cod_distrito_1==cod_distrito){
            horaInicio=leerHora(archClientes);
            tiempoDuracion=leerHora(archClientes);
            if (tiempoDuracion<duracion) {
                archClientes>>permiso_cli;
                if (permiso==permiso_cli) {
                    ImprimirCliente(reporte,archClientes,horaInicio,tiempoDuracion,permiso_cli);
                    cantidad++;
                }
                else {
                    while (archClientes.get()!='\n');
                }
            }
            else {
                while (archClientes.get()!='\n');
            }
        }
        else {
            if (cod_distrito_2==cod_distrito) {
                horaInicio=leerHora(archClientes);
                tiempoDuracion=leerHora(archClientes);
                if (tiempoDuracion<duracion) {
                    archClientes>>permiso_cli;
                    if (permiso==permiso_cli) {
                        ImprimirCliente(reporte,archClientes,horaInicio,tiempoDuracion,permiso_cli);
                        cantidad++;
                    }
                    else {
                        while (archClientes.get()!='\n');
                    }
                }
                else {
                    while (archClientes.get()!='\n');
                }
            }
            else {
                //descarte de linea
                while (archClientes.get()!='\n');
            }
        }

 */