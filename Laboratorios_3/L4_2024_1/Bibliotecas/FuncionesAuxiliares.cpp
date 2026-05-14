//
// Created by CompuCraft Lenovo i5 on 21/09/2025.
//
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 170
#define INTERLINEADO 20

//funciones Principles:
void ImprimirEncabezadoReporte(ofstream &reporte) {
    reporte<<setw((MAX_CAR+2)/2)<<"EMPRESA DE SALUD S.A."<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw((MAX_CAR+2)/2)<<"REGISTRO DE CITAS MEDICAS"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);

}

void ProcesarImprimirDatos(ofstream &reporte,ifstream &archCitas,
    ifstream &archMedicinas,ifstream &archMedicos,int &cod_Mayor,
    double &totalMayor) {
    int codigoMedico;
    double tarifa;
    while (true) {
        archMedicos>>codigoMedico;
        if (archMedicos.eof()) break;
        ProcesarMedico(reporte,archMedicos,codigoMedico,tarifa);
        ProcesarPacientes(reporte,archCitas,archMedicinas,codigoMedico,tarifa,cod_Mayor,totalMayor);
    }
}

void ImprimirResumenMasAporte(ofstream &reporte,
    int cod_Mayor,ifstream &archMedicos,double totalMayor) {
    double tarifa;
    reporte<<"MEDICO QUE APORTO MAS INGRESOS AL INSTITUTO:"<<endl;
    buscarMedico(archMedicos,cod_Mayor);
    ProcesarMedico(reporte,archMedicos,cod_Mayor,tarifa);
    reporte<<"Total ingresado por el medico:   "<<totalMayor<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

//funciones Secundarias:
void buscarMedico(ifstream &archMedicos,int codigo) {
    int codigo_1;
    archMedicos.clear();
    archMedicos.seekg(0,ios_base::beg);
    while (true) {
        archMedicos>>codigo_1;
        if (archMedicos.eof())break;
        if (codigo_1 == codigo) {
            break;
        }
        else {
            //descarte de linea
            while (archMedicos.get()!='\n');
        }
    }
}
void ProcesarPacientes(ofstream &reporte,ifstream &archCitas,ifstream &archMedicinas,
    int codigoMedico,double tarifa,int &cod_Mayor,double &totalMayor) {
    int dd,fechaCita,DNI_paciente,horaInicio,horaFin,codigoMedicoComparar;
    int duracionCita;
    int limite=ComprimirHora(2,31,25);
    double TotalRecaudadoMedico=0;
    double descPaciente,pagoCita,pagoTotalMedicinas=0,PagoTotal,descuento;
    archCitas.clear();
    archCitas.seekg(0,ios::beg);

    while (true) {
        archCitas>>dd;
        if (archCitas.eof())break;

        fechaCita=leerFechaIncompleta(archCitas,dd);
        archCitas>>DNI_paciente>>descPaciente;
        horaInicio=LeerHora(archCitas);
        horaFin=LeerHora(archCitas);
        archCitas>>codigoMedicoComparar;

        if (codigoMedico==codigoMedicoComparar) {
            duracionCita=horaFin-horaInicio;
            if (duracionCita<=limite) {
                ImprimirEncabezadoPaciente(reporte);
                ImprimirDatos(reporte,fechaCita,horaFin,horaInicio,duracionCita,
                DNI_paciente,descPaciente);
                pagoCita=(duracionCita*tarifa/3600);
                descuento=pagoCita*descPaciente/100;
                pagoCita=pagoCita-descuento;
                reporte<<setw(INTERLINEADO+8)<<pagoCita<<endl;
                pagoTotalMedicinas=0;
                ImprimirMedicinas(reporte,archCitas,archMedicinas,descPaciente/2,pagoTotalMedicinas);
                PagoTotal=pagoTotalMedicinas+pagoCita;
                reporte<<left<<setw(INTERLINEADO+10)<<"Pago total por medicinas: "<<right
                    <<pagoTotalMedicinas<<endl;
                reporte<<left<<setw(INTERLINEADO+10)<<"Pago total: "<<right<<PagoTotal<<endl;
                TotalRecaudadoMedico+=PagoTotal;
            }
            else {
                //descarte del resto de linea
                while (archCitas.get()!='\n');
            }

        }
        else {
            //descarte del resto de linea
            while (archCitas.get()!='\n');
        }
    }
    evaluarMayor(codigoMedico,TotalRecaudadoMedico,cod_Mayor,totalMayor);
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}


void evaluarMayor(int codigoMedico,double TotalRecaudadoMedico,
    int &cod_Mayor,double &totalMayor) {
    if (TotalRecaudadoMedico>totalMayor) {
        totalMayor=TotalRecaudadoMedico;
        cod_Mayor=codigoMedico;
    }
}

void EncabezadoMedicinas(ofstream &reporte) {
    reporte<<"Medicinas recetadas:"<<endl;
    reporte<<setw(INTERLINEADO*2)<<"No."
            <<setw(INTERLINEADO)<<"Codigo"
            <<setw(INTERLINEADO+10)<<"Descripcion"
            <<setw(INTERLINEADO+22)<<"Cantidad"
            <<setw(INTERLINEADO-3)<<"Precio"
            <<setw(INTERLINEADO-1)<<"Pago"<<endl;
}

void ImprimirMedicinas(ofstream &reporte,ifstream &archCitas,ifstream &archMedicinas,
                       double descuento,double &pagoTotalMedicinas) {
    int codigo_Medicina,cantidad_Med;
    int i=1;
    double precio=0,descuentoCalc=0,pagoFinal=0;

    EncabezadoMedicinas(reporte);
    while (true) {
        if (archCitas.get()=='\n')break;
        archCitas>>codigo_Medicina>>cantidad_Med;
        buscarImprimirMedicina(reporte,archMedicinas,i,codigo_Medicina,cantidad_Med,precio);
        descuentoCalc=precio*descuento/100;
        pagoFinal=precio-descuentoCalc;
        reporte<<setw(INTERLINEADO)<<pagoFinal<<endl;
        pagoTotalMedicinas+=pagoFinal;
        i++;
    }
}

void buscarImprimirMedicina(ofstream &reporte,ifstream &archMedicinas,int i,
    int codigo_Medicina,int cantidad_Med,double &precio) {
    int codigo_1;
    archMedicinas.clear();
    archMedicinas.seekg(0,ios::beg);

    while (true) {
        archMedicinas>>codigo_1;
        if (archMedicinas.eof())break;
        if (codigo_1==codigo_Medicina) {
            reporte<<setw((INTERLINEADO*2)-3)<<' ';
            reporte<<setw(2)<<setfill('0')<<i<<setfill(' ')<<
                setw(INTERLINEADO)<<codigo_Medicina<<
                setw(INTERLINEADO)<<" ";
            LeerImprimirTexto(reporte,archMedicinas,' ',
                INTERLINEADO+10,'_');
            reporte<<setw(INTERLINEADO)<<cantidad_Med;
            archMedicinas>>precio;
            reporte<<setw(INTERLINEADO)<<precio;
            break;
        }
        else {
            //descarte de linea
            while (archMedicinas.get()!='\n');
        }
    }
}

void ImprimirDatos(ofstream &reporte,int fechaCita,int horaFin,
    int horaInicio,int duracionCita,int DNI_paciente,double descPaciente) {
    ImprimirFecha(reporte,fechaCita);
    reporte<<setw(INTERLINEADO)<<DNI_paciente;
    reporte<<setw(INTERLINEADO/2)<<' ';
    ImprimirHora(reporte,horaInicio);
    reporte<<setw(INTERLINEADO/2)<<' ';
    ImprimirHora(reporte,horaFin);
    reporte<<setw(INTERLINEADO/2)<<' ';
    ImprimirHora(reporte,duracionCita);
    reporte<<setw(INTERLINEADO+2)<<descPaciente;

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

int LeerHora(ifstream &archCitas) {
    int hh,mm,ss;
    char car;
    archCitas>>hh>>car>>mm>>car>>ss;
    return ComprimirHora(hh,mm,ss);
}
int ComprimirHora(int hh,int mm,int ss) {
    return hh*3600+mm*60+ss;
}

int leerFechaIncompleta(ifstream &archCitas,int dd) {
    int mm,aa;
    char car;
    archCitas>>car>>mm>>car>>aa;
    return ComprimiFecha(dd,mm,aa);
}

int ComprimiFecha(int dd,int mm,int aa) {
 return aa*10000+mm*100+dd;
}

void ImprimirEncabezadoPaciente(ofstream &reporte) {
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<"Fecha"<<
        setw(INTERLINEADO+5)<<"Paciente"<<
        setw(INTERLINEADO-3)<<"Inicio"<<
        setw(INTERLINEADO-4)<<"Fin"<<
        setw(INTERLINEADO+1)<<"Duracion"<<
        setw(INTERLINEADO+15)<<"% de descuento por Seguro"<<
        setw(INTERLINEADO)<<"Pago por cita"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

void ProcesarMedico(ofstream &reporte,ifstream &archMedicos,
    int codigoMedico,double &tarifa) {
    char car;
    reporte<<left<<setw(INTERLINEADO)<<"Codigo del medico:"<<right
    <<codigoMedico<<endl;
    reporte<<left<<setw(INTERLINEADO)<<"Nombre del medico:"<<right;
    archMedicos>>car;
    LeerImprimirTexto(reporte,archMedicos,'/',60,' ');
    reporte<<endl;
    reporte<<left<<setw(INTERLINEADO)<<"Especialidad:"<<right;
    LeerImprimirTexto(reporte,archMedicos,' ',60,' ');
    reporte<<endl;
    archMedicos>>tarifa;
    reporte<<left<<setw(INTERLINEADO)<<"Tarifa:"<<right<<tarifa<<endl;
    reporte<<"PACIENTES ATENDIDOS"<<endl;

}

void LeerImprimirTexto(ofstream &reporte,ifstream &archMedicos,
    char delimitador,int espaciosBlanco,char reemplazar) {
    int Imprimir,j=0;
    char car;
    archMedicos>>ws;
    while (true) {
        archMedicos.get(car);
        if (car==delimitador) break;
        if (car==reemplazar) car=' ';
        reporte.put(car);
        j++;
    }
    Imprimir=espaciosBlanco-j;
    ImprimirNVecesCar(reporte,' ',Imprimir,false);

}

void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto) {
    for(int i=0;i<size;i++) {
        reporte<<car;
    }
    if(salto) reporte<<endl;
}