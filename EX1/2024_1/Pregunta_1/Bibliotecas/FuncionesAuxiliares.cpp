//
// Created by CompuCraft Lenovo i5 on 13/10/2025.
//
#include <complex.h>
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 180
#define INTERLINEADO 20
//funciones principales:
void ImprimirEncabezado(ofstream &reporte) {
    reporte<<setw((MAX_CAR+21)/2)<<"EMPRESA DE SALUD S.A."<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw((MAX_CAR+37)/2)<<"DETALLE DE CITAS MEDICAS POR PACIENTE"<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
}

void ProcesarDatos(ofstream &reporte,ifstream &archPacientes,
    ifstream &archMedicos,ifstream &archMedicinas,
    ifstream &archCitas) {
    int DNI,codDistrito,aaNacimiento;
    char car;
    double descuento;
    while (true) {
        archPacientes>>DNI;
        if (archPacientes.eof())break;
        archPacientes>>car;
        reporte<<"PACIENTE: "<<DNI<<" - ";
        LeerImprimirNombre(reporte,archPacientes,']',INTERLINEADO*2,' ');
        archPacientes>>codDistrito>>aaNacimiento>>descuento;
        reporte<<"Año de nacimiento: "<<aaNacimiento<<
            setw(INTERLINEADO)<<"%Descuento: "<<descuento<<endl;
        ImprimirNvecesCar(reporte,'-',MAX_CAR,true);
        reporte<<"CITAS: "<<endl;
        ImprimirNvecesCar(reporte,'-',MAX_CAR,true);
        ProcesarCitas(reporte,archCitas,archMedicinas,archMedicos,DNI,descuento);
    }
}
//funciones secundarias:

void ProcesarMedicinas(ofstream &reporte,
    ifstream &archCitas, ifstream &archMedicinas,double &totalMedicinas) {
    int codMedicamento,cantidad;
    int i=1;
    totalMedicinas=0;
    while (true) {
        if (archCitas.get()=='\n')break;
        archCitas>>codMedicamento>>cantidad;
        ImprimirMedicinas(reporte,archMedicinas,
            codMedicamento,cantidad,i,totalMedicinas);
    }
    reporte<<"Pago total por medicinas:  "<<totalMedicinas<<endl;
}

void ProcesarCitas(ofstream &reporte,ifstream &archCitas,ifstream &archMedicinas,
    ifstream &archMedicos,int DNI,double descuento) {
    double tarifaMedico,totalMedicinas;
    int dd,fecha,dniComp,duracion,codMedico;
    double totalPaciente=0;
    archCitas.clear();
    archCitas.seekg(0,ios::beg);
    while (true) {
        archCitas>>dd;
        if (archCitas.eof())break;
        fecha=LeerFechaIncompleta(archCitas,dd);
        archCitas>>dniComp;
        if (dniComp==DNI) {
            ImprimirEncabezadoCitas(reporte);
            reporte<<setw(INTERLINEADO/2)<<' ';
            ImprimirFecha(reporte,fecha);
            duracion=CalcularDuracion(archCitas);
            reporte<<setw(INTERLINEADO/2)<<' ';
            ImprimirDuracion(reporte,duracion);
            archCitas>>codMedico;
            buscarImprimirMedico(reporte,archMedicos,codMedico,tarifaMedico,
                duracion);
            ProcesarMedicinas(reporte, archCitas, archMedicinas,totalMedicinas);
            totalPaciente+=tarifaMedico+totalMedicinas;
            reporte<<"Pago total:  "<<tarifaMedico+totalMedicinas<<endl;
            ImprimirNvecesCar(reporte,'-',MAX_CAR,true);
        }
        else {
            //descarte de linea
            DescarteDeTexto(archCitas,'\n');
        }
    }
    reporte<<"PAGO TOTAL POR EL PACIENTE: "<<totalPaciente<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
}
void ImprimirEncabezadoCitas(ofstream &reporte) {
    reporte<<setw(INTERLINEADO)<<"Fecha"<<
        setw(INTERLINEADO)<<"Duracion"<<
        setw(INTERLINEADO)<<"Medico"<<
        setw(INTERLINEADO+32)<<"Especialidad"<<
        setw(INTERLINEADO)<<"Pago por cita"<<endl;
}

void ImprimirMedicinas(ofstream &reporte,
    ifstream &archMedicinas,int codMedicamento,
    int cantidad, int &i,double &totalMedicinas) {
    int codComp;
    double precio,pago;
    archMedicinas.clear();
    archMedicinas.seekg(0,ios::beg);
    while (true) {
        archMedicinas>>codComp;
        if (archMedicinas.eof())break;
        if (codMedicamento==codComp) {
            if (i==1) {
                reporte<<"Medicinas Recetadas:"<<endl;
                reporte<<setw(INTERLINEADO*2-1)<<"No."<<
                    setw(INTERLINEADO-10)<<"Codigo"<<
                    setw(INTERLINEADO)<<"Descripcion"<<
                    setw(INTERLINEADO*2+15)<<"Cantidad"<<
                    setw(INTERLINEADO-6)<<"Precio"<<
                    setw(INTERLINEADO)<<"Pago"<<endl;
            }
            reporte<<setw(INTERLINEADO*2-4)<<' ';
            reporte<<setw(2)<<setfill('0')<<i<<')'<<setfill(' ')<<
              setw(10)<<codMedicamento;
            reporte<<setw(INTERLINEADO/2)<<' ';
            LeerImprimirNombre(reporte,archMedicinas,' ',INTERLINEADO*2,'_');
            archMedicinas>>precio;
            reporte<<setw(INTERLINEADO)<<cantidad;
            reporte<<setw(INTERLINEADO)<<precio;
            pago=precio*cantidad;
            reporte<<setw(INTERLINEADO)<<pago<<endl;
            totalMedicinas+=pago;
            i++;
        }
        else {
            DescarteDeTexto(archMedicinas,'\n');
        }
    }

}

void buscarImprimirMedico(ofstream &reporte,ifstream &archMedicos,
    int codMedico,double &tarifaMedico,int duracion) {
    int codComparar;
    char car;
    archMedicos.clear();
    archMedicos.seekg(0,ios::beg);
    tarifaMedico=0;
    while (true) {
        archMedicos>>codComparar;
        if (archMedicos.eof())break;
        if (codMedico==codComparar) {
            archMedicos>>car;
            reporte<<setw(INTERLINEADO/2)<<' ';
            LeerImprimirNombre(reporte,archMedicos,'/',INTERLINEADO*2,' ');
            reporte<<setw(INTERLINEADO/2)<<' ';
            LeerImprimirNombre(reporte,archMedicos,' ',INTERLINEADO,' ');
            archMedicos>>tarifaMedico;
            tarifaMedico*=(double)duracion/3600;
            reporte<<setw(INTERLINEADO/2)<<tarifaMedico<<endl;
            break;
        }
        else {
            DescarteDeTexto(archMedicos,'\n');
        }
    }
}

void LeerImprimirNombre(ofstream &reporte,ifstream &arch,
    char delimitador,int EspaciosBlanco,char reemplazar) {
    char car;
    int i=0,imprimir;
    arch>>ws;
    while (true) {
        arch.get(car);
        if (car==delimitador)break;
        if (car==reemplazar)car=' ';
        reporte.put(car);
        i++;
    }
    imprimir=EspaciosBlanco-i;
    ImprimirNvecesCar(reporte,' ',imprimir,false);
}

//funciones de impresion:

void ImprimirDuracion(ofstream &reporte,int duracion) {
    int ss,mm,hh;
    hh=duracion/3600;
    duracion%=3600;
    mm=duracion/60;
    duracion%=60;
    ss=duracion;
    reporte<<setw(2)<<setfill('0')<<hh<<':';
    reporte<<setw(2)<<setfill('0')<<mm<<':';
    reporte<<setw(2)<<setfill('0')<<ss<<setfill(' ');
}

void ImprimirFecha(ofstream &reporte,int fecha) {
    int dd,mm,aa;
    aa=fecha/10000;
    fecha%=10000;
    mm=fecha/100;
    fecha%=100;
    dd=fecha;
    reporte<<setw(2)<<setfill('0')<<dd<<'/';
    reporte<<setw(2)<<setfill('0')<<mm<<'/';
    reporte<<setw(4)<<setfill(' ')<<aa;
}

int CalcularDuracion(ifstream &archCitas) {
    int tiempo1,tiempo2;
    tiempo1=LeerTiempo(archCitas);
    tiempo2=LeerTiempo(archCitas);
    return tiempo2-tiempo1;
}

int LeerTiempo(ifstream &archCitas) {
    int hh,mm,ss;
    char car;
    archCitas>>hh>>car>>mm>>car>>ss;
    return ComprimirHora(hh,mm,ss);
}

int ComprimirHora(int hh,int mm,int ss) {
    return hh*3600+mm*60+ss;
}

void ImprimirNvecesCar(ofstream &reporte,char car,int size,bool salto) {
    for(int i=0;i<size;i++) {
        reporte<<car;
    }
    if(salto) reporte<<endl;
}
int LeerFechaIncompleta(ifstream &archCitas,int dd) {
    int mm,aa;
    char car;
    archCitas>>car>>mm>>car>>aa;
    return ComprimirFecha(dd,mm,aa);
}
int ComprimirFecha(int dd,int mm,int aa) {
    return aa*10000+mm*100+dd;
}
void DescarteDeTexto(ifstream &arch,char delimitador) {
    arch>>ws;
    while (arch.get()!=delimitador);
}