//
// Created by CompuCraft Lenovo i5 on 01/09/2025.
//
#include <iomanip>
#include <iostream>
#include <iostream>
#include <bits/regex_constants.h>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 188

int leerFecha() {
    int dd,mm,aa;
    char car;
    cin>>dd>>car>>mm>>car>>aa;
    return dd*1000000+mm*100+aa;
}

void ImprimirFecha(int fechaInicio) {
    cout<<fechaInicio/1000000;
    fechaInicio=fechaInicio%1000000;
    cout<<'/'<<fechaInicio/100;
    fechaInicio%=100;
    cout<<'/'<<fechaInicio;
}

void imprimirEncabezado(int fechaFinal,int fechaInicio) {

    cout<<setw((MAX_CAR+24)/2)<<"MINISTERIO DE TRANSPORTE"<<endl;
    cout<<setw((MAX_CAR+28)/2)<<"MULTAS IMPUESTAS A COMPANIAS"<<endl;
    cout<<setw((MAX_CAR+40)/2)<<"RANGO DE FECHAS A CONSIDERAR: ";

    ImprimirFecha(fechaInicio);
    cout<<"   ";
    ImprimirFecha(fechaFinal);
    cout<<endl;
    ImprimirNVecesCaracter(MAX_CAR,'=',true);
}

void ProcesarCompania() {
    int DNI,i=0;
    while (true) {
        cin>>DNI;
        if (cin.eof())break;
        imprimirEncabezadoCompania(DNI,i);
        procesarVehiculosCompania();
    }

}

void procesarVehiculosCompania() {

    char tipo,car,gravedad;
    int placa_1,placa_2,fecha,hora;
    double multa;

    while (true) {
        cin>>tipo;
        if (cin.get()=='\n')break;
        cout<<"- ";
        imprimirTipo(tipo);
        cin>>placa_1>>car>>placa_2;
        imprimirPlaca(placa_1,placa_2,tipo);
        fecha=leerFecha();
        ImprimirFecha(fecha);
        hora=leerComprimirHora();
        ImprimirHora(hora);
        cin>>gravedad;
        multa=imprimirGravedad(gravedad);
        //calcularIncrementos(tipo,fecha,hora);
    }

}

double imprimirGravedad(char gravedad) {
    if (gravedad=='L') {
        cout<<setw(15)<<"LEVE"<<endl;
        return 158.33;
    }
    else {
        if (gravedad=='G') {
                cout<<setw(15)<<"GRAVE"<<endl;
                return 516.75;
        }
        else {
                cout<<setw(15)<<"MUY GRAVE"<<endl;
                return 3920.25;
        }
    }
}

void ImprimirHora(int hora) {
    int hh,min,seg;
    hh=hora/3600;
    min=(hora%3600)/60;
    seg=hora%60;
    cout<<setw(2)<<setfill('0')<<hh<<":";
    cout<<setw(2)<<setfill('0')<<min<<":";
    cout<<setw(2)<<setfill('0')<<seg;
}

void imprimirPlaca(int placa_1,int  placa_2,char tipo) {
    cout<<tipo<<placa_1<<placa_2;
}

void imprimirTipo(char tipo) {
    if (tipo=='P') {
        cout<<"PEQUEÑO  ";
    }
    else {
        if (tipo=='M') {
            cout<<"MEDIANO  ";
        }
        else {
            if (tipo=='G') {
                cout<<"GRANDE  ";
            }
        }
    }
}

int leerComprimirHora() {
    int hh,min,seg;
    char car;
    cin>>hh>>car>>min>>car>>seg;
    return hh*3600+min*60+seg;
}


void imprimirEncabezadoCompania(int DNI,int i) {
    cout<<"COMPANIA No. "<<i<<endl;
    cout<<"REPRESENTANTE LEGAL: ";
    LeerImprimirNombre(60,' ','/');
    ImprimirNVecesCaracter(MAX_CAR,'-',true);
    cout<<"VEHICULOS INFRACCIONADOS: "<<endl;
    ImprimirNVecesCaracter(MAX_CAR-80,' ',false);
    cout<<setw(20)<<"INCREMENTOS:"<<endl;
    cout<<setw(10)<<"TIPO"<<setw(15)<<left<<"FECHA"<<setw(15)<<"HORA"
    <<setw(15)<<"GRAVEDAD"<<setw(15)<<"MULTA"<<setw(15)<<"POR TIPO"
    <<setw(15)<<"POR FECHA"<<setw(15)<<"TOTAL A PAGAR";
}

/*texto de muestra:
 *
 *Contreras/Chang/Johana-Cinthia
 *
 */
void LeerImprimirNombre(int espacioBlanco,char limite,char reemplazable) {
    int N_Car,imprimir;
    char car;
    while (true) {
        cin.get(car);
        if (car==limite) break;
        if (car==reemplazable)car=' ';
        cout.put(car);
        N_Car++;
    }
    imprimir=espacioBlanco-N_Car;
    for (int i=0;i<imprimir;i++) {
        cout<<" ";
    }

}

void ImprimirNVecesCaracter(int size,char car,bool salto) {
    for(int i=0;i<size;i++) {
        cout.put(car);
    }
    if (salto) cout<<'\n';

}


