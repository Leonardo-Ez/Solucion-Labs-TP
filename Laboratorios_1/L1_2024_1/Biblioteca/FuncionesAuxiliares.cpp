//
// Created by aml on 8/09/2025.
//


//
// Created by aml on 8/09/2025.
//Creado por: Hector Leonardo Bonifacio Espinoza

#include <iostream>
#include <iomanip>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 170



void EmitirEncabezado() {
    cout<<setw((MAX_CAR+20)/2)<<"EMPRESA DE SALUD S.A"<<endl;
    ImprimirNcaracteres(MAX_CAR,'=',true);
    Encabezado_2();
}

void Encabezado_2() {
    cout<<setw(48)<<"REGISTRO DE CITAS DE LAS CONSULTAS MEDICAS"<<endl;
    ImprimirNcaracteres(MAX_CAR,'=',true);
    cout<<"Fecha"
        <<setw(20)<<"Paciente"
        <<setw(20)<<"Inicio"
        <<setw(20)<<"Fin"
        <<setw(20)<<"Duracion (H:M:S)"
        <<setw(20)<<"Duracion (H)"
        <<setw(20)<<"Especialidad"
        <<setw(30)<<"Pago (cita+medicinas)"<<endl;
    ImprimirNcaracteres(MAX_CAR,'-',true);
}

void LeerProcesarDatos() {
    int dd,fecha;
    char car;
    while(true) {
        //por el archivo, el primero que se lee es el dia de la fecha que aparece
        cin>>dd;
        if (cin.eof())break;
        //en el caso de que hayan fechas, mandamos el dato leido a una funcion que lea el resto
        procesarPaiente(dd);



    }
}

void procesarPaiente(int dd) {
    int fecha,DNI_PACIENTE,hora_Inicio,hora_fin;
    double tarifa_Hora,pago_Medicamentos;
    char Especialidad,Medicamentos;
    fecha=leerFechaIncompleta(dd);
    cin>>DNI_PACIENTE;
    hora_Inicio=leerHora();
    hora_fin=leerHora();
    cin>>tarifa_Hora;
    cin>>Especialidad>>Medicamentos;
    if (Medicamentos=='S') {
        cin>>pago_Medicamentos;
    }
    else {
        pago_Medicamentos=0;
    }
    imprimirDatosPaciente(fecha,DNI_PACIENTE,hora_Inicio,hora_fin,
        Especialidad,tarifa_Hora,pago_Medicamentos);

}

void imprimirDatosPaciente(int fecha,int DNI_PACIENTE,int hora_Inicio,
    int hora_fin,char Especialidad,double tarifa_Hora,
    double pago_Medicamentos) {
    int duracion;
    double Duracion_hora,pago_horas;
    ImprimirFecha(fecha);
    cout<<setw(20)<<DNI_PACIENTE<<setw(10)<<' ';
    ImprimirHora(hora_Inicio);
    cout<<setw(10)<<' ';
    ImprimirHora(hora_fin);
    duracion=hora_fin-hora_Inicio;
    cout<<setw(10)<<' ';
    ImprimirHora(duracion);
    Duracion_hora=(double)duracion/3600;
    cout<<setw(20)<<Duracion_hora;
    pago_horas=Duracion_hora*tarifa_Hora;
    ProcesarEspecialidad(Especialidad);
    cout<<setw(15)<<pago_horas+pago_Medicamentos<<endl;

}

void ProcesarEspecialidad(char Especialidad) {
    cout<<setw(10)<<' ';
    if (Especialidad=='C') {
        cout<<setw(20)<<left<<"Cardiologia"<<right;
    }
    else {
        if (Especialidad=='D') {
            cout<<setw(20)<<left<<"Dermatologia"<<right;
        }
        else {
            if (Especialidad=='P') {
                cout<<setw(20)<<left<<"Pediatria"<<right;
            }
        }
    }
}

void ImprimirHora(int hora) {
    int hh,mm,ss;
    hh=hora/3600;
    hora=hora%3600;
    mm=hh/60;
    hora=hh%60;
    ss=hora;
    cout<<setw(2)<<setfill('0')<<hh<<':'
    <<setw(2)<<setfill('0')<<mm<<':'
    <<setw(2)<<setfill('0')<<ss<<setfill(' ');;
}

void ImprimirFecha(int fecha) {
    int aa,mm,dd;
    aa=fecha/1000;
    fecha=fecha%1000;
    mm=fecha/100;
    fecha=fecha%100;
    dd=fecha;
    cout<<setw(2)<<setfill('0')<<dd<<'/'
        <<setw(2)<<setfill('0')<<mm<<'/'
        <<setw(4)<<aa<<setfill(' ');
}



int leerHora() {
    int hh,mm,ss;
    char car;
    cin>>hh>>car>>mm>>car>>ss;
    return ComprimirHora(hh,mm,ss);
}

int ComprimirHora(int hh,int mm,int ss) {
    return hh*3600+mm*60+ss;
}

int leerFechaIncompleta(int dd) {
    int mm,aa;
    char car;
    cin>>car>>mm>>car>>aa;
    return comprimirfecha(dd,mm,aa);
}

int comprimirfecha(int dd,int mm,int aa) {
    return aa+10000+mm*100+dd;
}


void ImprimirNcaracteres(int size,char car,bool salto ) {
    for(int i=0;i<size;i++) {
        cout.put(car);
    }
    if (salto) cout<<endl;
}