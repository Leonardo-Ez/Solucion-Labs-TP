//
// Created by CompuCraft Lenovo i5 on 08/09/2025.
//
#include <iostream>
#include <iomanip>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 170
#define MAX_TEXTO 80
//funciones principales
void EmitirEncabezadoReporte() {
    cout<<setw((MAX_CAR+37)/2)<<"EMPRESA DE OPINION DE MERCADO S . A. "<<endl;
    ImprimirNVecesCaracter(MAX_CAR,'=',true);
    cout<<setw(5)<<" "<<left<<"REGISTRO DE PREFERENCIAS DE LOS TELEVIDENTES"<<right<<endl;
    ImprimirNVecesCaracter(MAX_CAR,'=',true);
    Encabezado_2();
}
void ProcesarDatos(int &TelevisoresReg,int &cantidadMenores,int &mujeresAdultas,int &hombresJovenes,
    int &PersonasCanalesEspecificos,double &TiempoPromedio,double &mujeresTvPUCP,
    double &jovenesTPVision,double &TotalAdultos,double &PromedioCanales){
    int DNI;
    while (true) {
        cin>>DNI;
        if (cin.eof())break;
        procesarTelevidente(DNI,cantidadMenores,mujeresAdultas,hombresJovenes);
        TelevisoresReg++;
    }
    ImprimirNVecesCaracter(MAX_CAR,'=',true);
}

void ImprimirEstadisticas (int TelevisoresReg,int cantidadMenores,int mujeresAdultas,int hombresJovenes,
    int PersonasCanalesEspecificos,double TiempoPromedio,double mujeresTvPUCP,
    double jovenesTPVision,double TotalAdultos,double PromedioCanales) {
    cout<<"ESTADISTICAS OBTENIDAS:"<<endl;
    cout<<left<<setw(MAX_TEXTO)<<"Cantidad de televidentes registrados "<<setw(10)<<TelevisoresReg<<endl;
    cout<<left<<setw(MAX_TEXTO)<<"Cantidad de menores que ven entre las 14:00:00 y las 19:00:00"
    <<right<<setw(10)<<cantidadMenores<<endl;
    cout<<left<<setw(MAX_TEXTO)<<"Cantidad de mujeres adultas que NO ven television entre las 9:30:00 y las 12:45"
    <<right<<setw(10)<<mujeresAdultas<<endl;
    cout<<left<<setw(MAX_TEXTO)<<"Cantidad de hombres jovenes que ven más de 3 horas y media"
    <<right<<setw(10)<<hombresJovenes<<endl;
    cout<<left<<setw(MAX_TEXTO)<<"Cantidad de personas que ven los canales 770, 312 o 577 pero no 314 ni 550"
    <<right<<setw(10)<<PersonasCanalesEspecificos<<endl;


}






//funciones Secundarias


void procesarTelevidente(int DNI,int &cantidadMenores,int &mujeresAdultas,
    int &hombresJovenes) {
    char sexo,compania;
    int fechaNacimiento,horaPrendido,horaApagado;
    int canal_1,canal_2,canal_3;
    cin>>sexo;
    fechaNacimiento=LeerFecha();
    horaPrendido=LeerHora();
    horaApagado=LeerHora();
    cin>>canal_1>>canal_2>>canal_3>>compania;
    calcularHombresJovenes(hombresJovenes,horaPrendido,horaApagado);
    calcularCantidadDeMenores(cantidadMenores,horaPrendido,fechaNacimiento);
    calcularmujeresAdultasNO(sexo,fechaNacimiento,horaPrendido,mujeresAdultas);
    ImprimirDatosTelevidente(DNI,sexo,fechaNacimiento,horaApagado,horaPrendido,
        canal_1,canal_2,canal_3,compania);
}

void calcularHombresJovenes(int &hombresJovenes,int horaPrendido,
    int horaApagado) {
    int diferencia=horaApagado-horaPrendido;
    double diferencia_1;
    diferencia_1=(double)diferencia/3600;
    if (diferencia_1>3.5) hombresJovenes++;
}

void calcularmujeresAdultasNO(char sexo,int fechaNacimiento,int horaPrendido,
    int &mujeresAdultas) {
    int hora_1=comprimirHora(19,30,0);
    int hora_2=comprimirHora(12,45,0);
    bool mujer=false,adulta=false;
    if (sexo=='M') mujer=true;
    if (fechaNacimiento/10000<1988) adulta=true;
    if (mujer and adulta and not(horaPrendido>hora_1 and horaPrendido<hora_2))
        mujeresAdultas++;
}

void calcularCantidadDeMenores(int &cantidadMenores,int horaPrendido,int fechaNacimiento) {
    int hora_1=comprimirHora(14,00,00);
    int hora_2=comprimirHora(19,00,00);
    bool menor=false;
    if (fechaNacimiento/10000>2009) menor=true;
    if (horaPrendido>=hora_1 and horaPrendido<=hora_2 and menor) {
        cantidadMenores++;
    }
}

void ImprimirDatosTelevidente(int DNI,char sexo,int fechaNacimiento,
    int horaApagado,int horaPrendido,int canal_1,int canal_2,int canal_3,
    char compania) {
    int duracion=horaApagado-horaPrendido;
    double duracionH;
    cout<<DNI;
    ProcesarSexo(sexo);
    ProcesarCategoria(fechaNacimiento);
    cout<<setw(10)<<" ";
    ImprimirHora(horaPrendido);
    cout<<setw(10)<<" ";
    ImprimirHora(horaApagado);
    cout<<setw(10)<<" ";
    ImprimirHora(duracion);
    duracionH=(double)duracion/3600;
    cout<<setw(20)<< duracionH;
    cout<<setw(5)<<" ";
    ImprimirCanales(canal_1,canal_2,canal_3);
    cout<<setw(5)<<" ";
    ImprimirCompania(compania);
}

void ImprimirCompania(char compania) {
    int Ncanales=0;
    if (compania=='A') {
        cout<<left<<setw(20)<<"TVPUCP"<<right<<endl;
    }
    if (compania=='B') {
        cout<<left<<setw(20)<<"CableMas"<<right<<endl;
    }
    if (compania=='C') {
        cout<<left<<setw(20)<<"TPVision"<<right<<endl;
    }
}

void ImprimirCanales(int canal_1,int canal_2,int canal_3) {
    int N_canales=0;
    if (canal_1!=0) {
        cout<<canal_1;
        N_canales++;
    }

    if (canal_2!=0) {
        if (N_canales==1)cout<<"/";
        cout<<canal_2;
        N_canales++;
    }
    if (canal_3!=0) {
        if (N_canales!=0)cout<<'/';
        cout<<canal_3;
        N_canales++;
    }
    cout<<setw(20-(3*N_canales))<<"     ";

}

void ImprimirHora(int hora) {
    int hh,mm,ss;
    hh=hora/3600;
    hora=hora%3600;
    mm=hora/60;
    hora=hora%60;
    ss=hora;
    cout<<setw(2)<<setfill('0')<<hh<<":"
    <<setw(2)<<setfill('0')<<mm<<":"
    <<setw(2)<<setfill('0')<<ss<<setfill(' ');
}

void ProcesarCategoria(int fechaNacimiento) {
    int aa=fechaNacimiento/10000;
    int fecha1=2009;
    int fecha2=1988;

    if (fechaNacimiento>=fecha2) {
        cout<<setw(20)<<"Menor";
    }
    if (fechaNacimiento>=fecha2 and fechaNacimiento<=fecha1) {
        cout<<setw(20)<<"Joven";
    }
    if (fechaNacimiento<fecha2) {
        cout<<setw(20)<<"Adulto";
    }
}

void ProcesarSexo(char sexo) {
    if (sexo=='F') {
        cout<<setw(20)<<"Femenino";
    }
    else {
        cout<<setw(20)<<"Masculino";
    }
}

int LeerHora() {
    char car;
    int hh,mm,ss;
    cin>>hh>>car>>mm>>car>>ss;
    return comprimirHora(hh,mm,ss);
}
int comprimirHora(int hh,int mm,int ss) {
    return hh*3600+mm*60+ss;
}

int LeerFecha() {
    int dd,mm,aa;
    char car;
    cin>>dd>>car>>mm>>car>>aa;
    return comprimirFecha(aa,mm,dd);
}

int comprimirFecha(int aa,int mm,int dd) {
    return aa*10000+mm*100+dd;
}

void ImprimirNVecesCaracter(int size,char car,bool salto) {
    for (int i=0;i<size;i++) {
        cout<<car;
    }
    if (salto) cout<<endl;
}

void Encabezado_2() {
    cout<<"DNI no. "<<setw(20)<<"Sexo"
            <<setw(20)<<"Categoria"
            <<setw(20)<<"Hora (P)"
            <<setw(20)<<"Hora (A)"
            <<setw(20)<<"Duracion (H:M:S)"
            <<setw(20)<<"Duracion (H)"
            <<setw(20)<<"Canales"
            <<setw(20)<<"Compania"<<endl;
    ImprimirNVecesCaracter(MAX_CAR,'-',true);
}
