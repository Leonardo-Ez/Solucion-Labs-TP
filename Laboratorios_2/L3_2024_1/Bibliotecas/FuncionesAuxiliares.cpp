//
// Created by CompuCraft Lenovo i5 on 14/09/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 249
#define INTERLINEADO 20


//funciones Principales:
void imprimirEncabezado(ofstream &reporte) {
    reporte<<setw((MAX_CAR+21)/2)<<"EMPRESA DE SALUD S.A."<<endl;
    ImprimirNVecesCaracter(reporte,'=',MAX_CAR,true);
    reporte<<setw((MAX_CAR+21)/2)<<"REGISTRO DE CITAS MEDICAS"<<endl;
    ImprimirNVecesCaracter(reporte,'=',MAX_CAR,true);
}

void procesarImprimirPacientes(ofstream &reporte,ifstream &archivoCitas,
    ifstream &archivoMedicos) {
    int fechaCita,DNIpaciente,horaInicio,horaFin,codigoMedico;
    char medicamento;
    double descuento,costoMedicamento,totalIngresos=0,Mayor_gasto=0,pago;
    int Dni_Mayor,dd;

    ImprimirEncabezadoPacientes(reporte);
    while (true) {
        archivoCitas>>dd;
        if (archivoCitas.eof())break;
        fechaCita=LeerFechaIncompleta(archivoCitas,dd);
        archivoCitas>>DNIpaciente>>descuento;
        horaInicio=LeerHora(archivoCitas);
        horaFin=LeerHora(archivoCitas);
        archivoCitas>>codigoMedico>>medicamento;
        if (medicamento=='S') {
            archivoCitas>>costoMedicamento;
        }
        else {
            costoMedicamento=0;
        }
        ImprimirDatos(reporte,fechaCita,DNIpaciente,descuento,horaInicio,horaFin,
            codigoMedico,costoMedicamento,pago,archivoMedicos);
        evaluarMayor(Dni_Mayor,DNIpaciente,Mayor_gasto,pago);
        totalIngresos+=pago;
    }
    ImprimirResumen(reporte,totalIngresos,Dni_Mayor,Mayor_gasto);
}





//funciones Secundarias:

void ImprimirResumen(ofstream &reporte,double totalIngresos,int Dni_Mayor,
    double Mayor_gasto) {
    ImprimirNVecesCaracter(reporte,'=',MAX_CAR,true);
    reporte<<"Total de ingresos: "<<setw(INTERLINEADO/2)<<totalIngresos<<endl;
    ImprimirNVecesCaracter(reporte,'=',MAX_CAR,true);
    reporte<<setw(45)<<left<<"Paciente que más gasto en una cita medica: "<<right<<setw(INTERLINEADO/2)<<Dni_Mayor<<endl;
    reporte<<setw(45)<<left<<"Monto gastado"<<right<<Mayor_gasto<<endl;
    ImprimirNVecesCaracter(reporte,'=',MAX_CAR,true);
}

void evaluarMayor(int &Dni_Mayor,int DNIpaciente,double &Mayor_gasto,
    double pago) {
    if (pago>Mayor_gasto) {
        Mayor_gasto=pago;
        Dni_Mayor=DNIpaciente;
    }
}

void ImprimirDatosCitas(ofstream &reporte, int fechaCita,
    int DNIpaciente, double descuento,
    int horaInicio, int horaFin, int duracion) {
    ImprimirFecha(reporte,fechaCita);
    reporte<<setw(INTERLINEADO)<<DNIpaciente;
    reporte<<setw(INTERLINEADO-1)<<" ";
    ImprimirHora(reporte,horaInicio);
    reporte<<setw(INTERLINEADO-1)<<" ";
    ImprimirHora(reporte,horaFin);
    reporte<<setw(INTERLINEADO-1)<<" ";
    ImprimirHora(reporte,duracion);
    reporte<<setw(INTERLINEADO)<<descuento<<"%";
}

void ImprimirDatos(ofstream &reporte,int fechaCita,int DNIpaciente,
                   double descuento,int horaInicio,int horaFin,int codigoMedico,
                   double costoMedicamento,double &pago,ifstream &archivoMedicos) {
    int duracion=horaFin-horaInicio;
    double pagoMedico,descuento_total;
    ImprimirDatosCitas(reporte, fechaCita, DNIpaciente, descuento, horaInicio, horaFin, duracion);
    buscarMedico(reporte,archivoMedicos,pagoMedico,duracion,codigoMedico);
    descuento_total=(pago*descuento/100)+(costoMedicamento*descuento/200);
    pago=pago+costoMedicamento-descuento_total;
    reporte<<setw(INTERLINEADO)<<pago<<endl;
}

void buscarMedico(ofstream &reporte,ifstream &archivoMedicos,
    double &pagoMedico,int duracion,int codigoMedico) {
    int cod_Med;
    double pago;
    archivoMedicos.clear();
    archivoMedicos.seekg(0,ios::beg);
    while (true) {
        archivoMedicos>>cod_Med;
        if (archivoMedicos.eof()) break;
        if (codigoMedico==cod_Med) {
            reporte<<setw(INTERLINEADO/2)<<" ";
            LeerImprimirTexto(reporte,archivoMedicos,60,' ','_',false);
            LeerImprimirTexto(reporte,archivoMedicos,20,' ','_',true);
            archivoMedicos>>pago;
            pagoMedico=pago*(double)duracion/3600;
            break;
        }
        else {
            while (archivoMedicos.get()!='\n');
        }
    }
}

void LeerImprimirTexto(ofstream &reporte,ifstream &archivoMedicos,
    int EspaciosBlanco,char delimitador,char reemplazo,bool mayuscula) {
    int i=0,imprimir,inicial=1;
    char car=' ';
    bool minuscula;
    archivoMedicos>>ws;
    if (not mayuscula) minuscula=true;
    while (true) {
        archivoMedicos.get(car);
        if (car==delimitador) break;
        if (car==reemplazo) {
            car=' ';
            inicial=0;
        }
        if (inicial>1 and minuscula) {
            if (car>='A' and car<='Z') car+='a'-'A';
        }
        if (mayuscula) {
            if (car>='a' and car<='z') car-='a'-'A';
        }
        reporte.put(car);
        inicial++;
        i++;
    }
    imprimir=EspaciosBlanco-i;
    for (int k=0;k<=imprimir;k++) {
        reporte.put(' ');
    }
}

void ImprimirHora(ofstream &reporte,int horaInicio) {
    int hh,mm,ss;
    hh=horaInicio/3600;
    horaInicio=horaInicio%3600;
    mm=horaInicio/60;
    horaInicio=horaInicio%60;
    ss=horaInicio;
    reporte<<setw(2)<<setfill('0')<<hh<<':';
    reporte<<setw(2)<<setfill('0')<<mm<<':';
    reporte<<setw(2)<<setfill('0')<<ss<<setfill(' ');
}

void ImprimirFecha(ofstream &reporte,int fechaCita) {
    int dd,mm,aa;
    aa=fechaCita/10000;
    fechaCita=fechaCita%10000;
    mm=fechaCita/100;
    fechaCita=fechaCita%100;
    dd=fechaCita;

    reporte<<setw(2)<<setfill('0')<<dd<<'/';
    reporte<<setw(2)<<setfill('0')<<mm<<'/';
    reporte<<aa<<setfill(' ');
}


int LeerHora(ifstream &archivoCitas) {
    int hh,mm,ss;
    char car;
    archivoCitas>>hh>>car>>mm>>car>>ss;
    return ComprimirHora(hh,mm,ss);
}

int ComprimirHora(int hh,int mm,int ss) {
    return hh*3600+mm*60+ss;
}

int LeerFechaIncompleta(ifstream &archivoCitas,int dd) {
    int mm,aa;
    char car;
    archivoCitas>>car>>mm>>car>>aa;
    return comprimirFecha(dd,mm,aa);
}

int comprimirFecha(int dd,int mm,int aa) {
    return aa*10000+mm*100+dd;
}


void ImprimirEncabezadoPacientes(ofstream &reporte) {
    reporte<<left<<"   Fecha"<<right;
    reporte<<setw(INTERLINEADO+2)<<"Paciente";
    reporte<<setw(INTERLINEADO+6)<<"Inicio";
    reporte<<setw(INTERLINEADO+6)<<"Fin";
    reporte<<setw(INTERLINEADO+10)<<"Duracion";
    reporte<<setw(INTERLINEADO+5)<<"% por Seguro";
    reporte<<setw(INTERLINEADO)<<"Medico";
    reporte<<setw(INTERLINEADO+41)<<"Especialidad";
    reporte<<setw(INTERLINEADO+10)<<"Pago(cita+medicinas)"<<endl;
}
void ImprimirNVecesCaracter(ofstream &reporte,char car,int size,bool salto) {
    for(int i=0;i<size;i++) {
        reporte<<car;
    }
    if(salto) reporte<<endl;
}