//
// Created by CompuCraft Lenovo i5 on 21/08/2025.
//
#include <iostream>
#include <iomanip>
#include <math.h>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 188
void ImprimirEncabezado() {
    cout<<setw((MAX_CAR+39)/2)<<"EMPRESA DE REPARTOS A DOMICILIO TP S.A."<<endl;
    cout<<setw((MAX_CAR+33)/2)<<"FECHA DE LOS REPARTOS: ";
    leerImprimirFecha();
    ImprimirNVecesCaracter('=',MAX_CAR,true);
}
void leerImprimirFecha() {
    int dd,mm,aa;
    char car;
    cin>>dd>>car>>mm>>car>>aa;
    cout<<dd<<'/'<<mm<<'/'<<aa<<endl;
}

void ImprimirNVecesCaracter(char car,int size,bool salto) {
    for(int i=0;i<size;i++) {
        cout<<car;
    }
    if(salto) cout<<endl;
}

void ProcesarRepartidores(int &DNI_Mayor,int &DNI_Menor,
    double &distancia_Mayor,double &distancia_Menor){
    //procesamos un Repartidor:
    int DNI;
    while (true) {
        cin>>DNI;
        if (cin.eof())break;
        ImprimirNombre(DNI);
        ProcesarRuta(DNI_Mayor,DNI_Menor,distancia_Mayor,
            distancia_Menor,DNI);
    }


}

void ProcesarRuta(int &DNI_Mayor,int &DNI_Menor,
    double &distancia_Mayor,double &distancia_Menor,int DNI) {
    int i=1,hh,mm,ss,horaInicio,horaFin;
    int gg,min,seg;
    double velocidad,x1=0,y1=0,x2,y2,distancia,angulo,distanciaAcumulada,pago;
    double pagoTotal=0;
    ImprimirEncabezadoRuta();
    //lectura de hora de partida:
    leerHora(hh,mm,ss);
    horaInicio=comprimirHora(hh,mm,ss);
    cout<<fixed<<setprecision(2);
    while (true) {
        if (cin.get()=='\n')break;
        cin>>velocidad;
        cout<<"Tramo "<<i<<":   ";
        i++;
        imprimirHora(hh,mm,ss);
        //hora final:
        leerHora(hh,mm,ss);
        horaFin=comprimirHora(hh,mm,ss);
        cout<<"          ";
        imprimirHora(hh,mm,ss);
        //velocidad:
        cout<<setw(15)<<velocidad;
        distancia=calcularImprimirDistancia(horaInicio,horaFin,velocidad);
        cout<<setw(10)<<distancia;
        //calcular mayor/menor distancia
        mayorDistancia(DNI_Mayor,distancia_Mayor,DNI,distancia);
        menorDistancia(DNI_Menor,distancia_Menor,DNI,distancia);



        //punto de partida:
        cout<<setw(22)<<x1<<" - "<<y1;
        //lectura de los angulos:
        angulo=leerComprimirAngulo(gg,min,seg);
        x2=calcularX(distancia,angulo);
        y2=calcularY(distancia,angulo);
        cout<<setw(20)<<x2<<" - "<<y2;
        distanciaAcumulada+=distancia;
        cout<<setw(28)<<distanciaAcumulada;
        pago=CalcularPago(distancia);
        cout<<setw(24)<<pago<<endl;
        pagoTotal+=pago;
        x1=x2;
        y1=y2;

    }
    ImprimirNVecesCaracter('-',MAX_CAR,true);


}

void ImprimirRepartidorMayorRecorrido(int DNI_Mayor,double distancia_Mayor) {
    cout<<"REPARTIDOR CON MAYOR RECORRIDO:"<<endl;
    cout<<"DNI:"<<setw(30)<<DNI_Mayor<<endl;
    cout<<"DISTANCIA: "<<setw(30)<<distancia_Mayor<<"Km."<<endl;
}
void ImprimirRepartidorMenorRecorrido(int DNI_Menor,double distancia_Menor) {
    cout<<"REPARTIDOR CON MENOS RECORRIDO:"<<endl;
    cout<<"DNI:"<<setw(30)<<DNI_Menor<<endl;
    cout<<"DISTANCIA: "<<setw(30)<<distancia_Menor<<"Km."<<endl;

}


void  menorDistancia(int &DNI_Menor,double &distancia_Menor,
    int DNI,double distancia) {
    if (distancia<distancia_Menor) {
        distancia_Menor=distancia;
        DNI_Menor=DNI;
    }
}

void mayorDistancia(int &DNI_Mayor,double &distancia_Mayor,
    int DNI,double distancia) {
    if (distancia>distancia_Mayor) {
        distancia_Mayor=distancia;
        DNI_Mayor=DNI;
    }
}

double CalcularPago(double distancia) {
    if (distancia<10.5) {
        return distancia*8.5;
    }
    else {
        if (distancia<20.5) {
            return distancia*17.75;
        }
        else {
            if (distancia<35.5) {
                return distancia*29.85;
            }
            else {
                return distancia*45.69;
            }
        }
    }
}

double leerComprimirAngulo(int &gg,int &min,int &seg) {
    char car;
    cin>>gg>>car>>min>>car>>seg;
    cin.get();
    return (gg+min/60+seg/3600);
}

double calcularX(double distancia,double angulo) {
    return abs(distancia*cos(angulo));
}
double calcularY(double distancia,double angulo) {
    return abs(distancia*sin(angulo));
}

double calcularImprimirDistancia(int horaInicio,
    int horaFin,double velocidad) {
    double distancia;
    return distancia=(horaFin-horaInicio)*velocidad/3600;
}

void imprimirHora(int hh,int mm,int ss) {
    cout<<setw(2)<<hh<<':'<<mm<<':'<<ss;
}
void leerHora(int &hh,int &mm,int &ss) {
    char car;
    cin>>hh>>car>>mm>>car>>ss;
}

int comprimirHora(int hh,int mm,int ss) {
   return hh*3600+mm*60+ss;
}

void ImprimirEncabezadoRuta() {
    cout<<"DATOS DE LA RUTA: "<<endl;
    cout<<setw(20)<<"HORA INI"<<
        setw(15)<<"HORA FIN"<<
            setw(15)<<"VELOCIDAD"<<
                setw(15)<<"DISTANCIA"<<
                    setw(30)<<"PUNTO DE PARTIDA(X,Y)"<<
                        setw(30)<<"PUNTO DE LLEGADA(X,Y)"<<
                            setw(30)<<"DISTANCIA ACUMULADA"<<
                                setw(20)<<"PAGO POR ENVIO"<<endl;

}

void ImprimirNombre(int DNI) {
    cout<<"Repartidor: "<<endl;
    cout<<"Nombre: ";
    LeerImprimirNombre(60);
    cout<<"DNI: "<<DNI<<endl;
    ImprimirNVecesCaracter('-',MAX_CAR,true);
}

void LeerImprimirNombre(int espacioBlanco) {
    char car;
    int k=0;
    cin>>ws;
    while (true) {
        cin.get(car);
        if (car==' ')break;
        cout.put(car);
        k++;
    }

    for (int i = 0; i < espacioBlanco-k; ++i) {
        cout<<' ';
    }
    cout<<endl;
}