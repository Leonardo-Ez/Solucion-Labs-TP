//
// Autor: Hector Leonardo Bonifacio Espinoza
//
//
#include <iostream>
#include <iomanip>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 140
#define INTERLINEADO 15

void leerImprimirEncabezado(int &fechaInicial1,int &fechaInicial2) {
    cout<<setw((MAX_CAR+24)/2)<<"MINISTERIO DE TRANSPORTE"<<endl;
    cout<<setw((MAX_CAR+31)/2)<<"RANGO DE FECHAS: ";

    fechaInicial1=leerfecha();
    ImprimirFecha(fechaInicial1);
    cout<<"   ";
    fechaInicial2=leerfecha();
    ImprimirFecha(fechaInicial2);
    cout<<endl;
    ImprimirCarNVeces('=',MAX_CAR,true);

}

void procesarInfracciones(int fechaInicial1,int fechaInicial2) {
    int DNI,i=1,DNImayor,DNImenor;
    double totalPagoCompania,mayor=0,menor=999999999999,totalRecaudado=0;
    cout << fixed << setprecision(2);
    while (true) {
        cin>>DNI;
        if (cin.eof())break;
        totalPagoCompania=0;
        procesarComania(DNI,i,fechaInicial1,fechaInicial2,totalPagoCompania);
        ProcesarPago(totalPagoCompania,mayor,menor,DNImayor,DNImenor,DNI);
        totalRecaudado+=totalPagoCompania;
        i++;
    }
    cout<<"TOTAL RECAUDADO POR INFRACCIONES: "<<totalRecaudado<<endl;
    ImprimirCarNVeces('=',MAX_CAR,true);
    imprimirMayorMenor(mayor,menor,DNImayor,DNImenor);

}
void imprimirMayorMenor(double &mayor,
    double &menor,int &DNImayor,int &DNImenor) {

    ImprimirCarNVeces('/',48,true);
    cout<<"//  COMPANIA CON MAYOR PAGO POR INFRACCIONES:  //"<<endl;
    cout<<"//  DNI:          "<<setw(20)<<DNImayor<<setw(11)<<" //"<<endl;
    cout<<"//  TOTAL PAGADO: "<<setw(20)<<mayor<<setw(11)<<" //"<<endl;
    cout<<"//  COMPANIA CON MENOR PAGO POR INFRACCIONES:  //"<<endl;
    cout<<"//  DNI:          "<<setw(20)<<DNImenor<<setw(11)<<" //"<<endl;
    cout<<"//  TOTAL PAGADO: "<<setw(20)<<menor<<setw(11)<<" //"<<endl;
    ImprimirCarNVeces('/',48,true);

}
void ProcesarPago(double totalPagoCompania,double &mayor,
    double &menor,int &DNImayor,int &DNImenor,int DNI) {
    cout<<"PAGO TOTAL: "<<totalPagoCompania<<endl;
    ImprimirCarNVeces('=',MAX_CAR,true);
    if (totalPagoCompania>mayor) {
        mayor=totalPagoCompania;
        DNImayor=DNI;
    }
    if (totalPagoCompania<menor) {
        menor=totalPagoCompania;
        DNImenor=DNI;
    }
}

void LeerImprimirEncabezadoCompania(int DNI, int i) {
    cout<<"COMPANIA No. "<<setw(2)<<i<<endl;
    leerImprimirNombre(60,' ','/');
    cout<<"          "<<"DNI: "<<DNI<<endl;
    ImprimirCarNVeces('-',MAX_CAR,true);
    cout<<"VEHICULOS INFRACCIONADOS:  "<<endl;
    cout<<setw(INTERLINEADO*8)<<"INCREMENTOS"<<endl;
    cout<<left<<setw(5)<<"TIPO"<<right
        <<setw(INTERLINEADO)<<"PLACA"
        <<setw(INTERLINEADO)<<"FECHA"
        <<setw(INTERLINEADO)<<"HORA"
        <<setw(INTERLINEADO)<<"GRAVEDAD"
        <<setw(INTERLINEADO)<<"MULTA"
        <<setw(INTERLINEADO)<<"POR TIPO"
        <<setw(INTERLINEADO)<<"POR FECHA"
        <<setw(INTERLINEADO)<<"POR HORA"
        <<setw(INTERLINEADO)<<"TOTAL A PAGAR"<<endl;
}

void procesarComania(int DNI,int i,int fechaInicial1,int fechaInicial2,double &totalPAGOCompania) {
    char tipo,car,tipoInfraccion;
    int placa1,placa2,fecha,hora;
    bool confirmar;
    double totalPago=0;
    LeerImprimirEncabezadoCompania(DNI, i);
    cin>>ws;
    while (true) {
        cin>>tipo;
        procesarTipo(tipo);
        cin>>placa1>>car>>placa2;
        fecha=leerfecha();
        hora=leerHora();
        cin>>ws;
        cin>>tipoInfraccion;
        procesarInfracciones(fecha,hora,placa1,placa2,
            tipoInfraccion,tipo,fechaInicial1,fechaInicial2,totalPago);
        totalPAGOCompania+=totalPago;
        if (cin.get()=='\n')break;
    }
    ImprimirCarNVeces('-',MAX_CAR,true);
}

void procesarInfracciones(int fecha,int hora,int placa1,
    int placa2,char tipoInfraccion,char tipoPlaca,
    int fechaInicial1,int fechaInicial2,double &totalPAGO) {
    double multa,total=0;
    //imprimir placa:
    cout<<tipoPlaca<<placa1<<placa2<<"         ";
    ImprimirFecha(fecha);
    cout<<"    ";
    imprimirHora(hora);
    cout<<"    ";
    multa=imprimirTipoInfrac(tipoInfraccion);
    cout<<multa;
    total=procesarIncrementos(multa,tipoPlaca,fecha,hora,fechaInicial1,fechaInicial2);
    totalPAGO=total+multa;
    cout<<setw(15)<<totalPAGO<<endl;
}

double procesarIncrementos(double multa,char tipoPlaca,int fecha,
    int hora,int fechaInicial1,int fechaInicial2) {
    double porTipo,porHora,porFecha;
    porTipo=CalcularPortipo(tipoPlaca,multa);
    cout<<setw(15)<<porTipo;
    porFecha=CalcularPorFecha(fecha,fechaInicial1,fechaInicial2,multa);
    cout<<setw(15)<<porFecha;
    porHora=CalcularPorHora(hora,multa);
    cout<<setw(15)<<porHora;
    return porHora+porFecha+porTipo;
}

double CalcularPortipo(char tipoPlaca,double multa) {
    if (tipoPlaca=='P') return multa*2.7/100;
    if (tipoPlaca=='M') return multa*11.7/100;
    if (tipoPlaca=='C') return multa*15.3/100;

}

double CalcularPorHora(int hora,double multa) {
    int h1=comprimirHora(4,30,00);
    int h2=comprimirHora(11,25,00);
    int h3=comprimirHora(20,40,00);
    if (hora>=h1 and hora<=h2) return multa*8.5/100;
    if (hora>=h2 and hora<=h3) return multa*5.8/100;
    if (hora>=h3 or
        hora<=h1) return multa*3.7/100;
}

double CalcularPorFecha(int fecha,int fechaInicial1,
    int fechaInicial2,double multa) {
    if (fecha<fechaInicial1)return multa*(10.75/100);
    if (fecha>fechaInicial2)return multa*0;
    if (fecha>fechaInicial1 and fecha<fechaInicial2)return multa*(7.25/100);
}

double imprimirTipoInfrac(char tipoInfraccion) {
    if (tipoInfraccion=='G') {
        cout<<left<<setw(15)<<"GRAVE"<<right;
        return 516.75;
    }
    else {
        if (tipoInfraccion=='L') {
            cout<<left<<setw(15)<<"LEVE"<<right;
            return 158.33;
        }
        else {
            if (tipoInfraccion=='M') {
                cout<<left<<setw(15)<<"MUY GRAVE"<<right;
                return 3920.25;
            }
        }
    }
}

int leerHora() {
    int hh,mm,ss;
    char car;
    cin>>hh>>car>>mm>>car>>ss;
    return comprimirHora(hh,mm,ss);
}
int comprimirHora(int hh,int mm,int ss) {
    return hh*3600+mm*60+ss;
}
void imprimirHora(int horaComprimida) {
    int hh,mm,ss;
    hh=horaComprimida/3600;
    mm=(horaComprimida%3600)/60;
    ss=horaComprimida%60;
    cout<<setw(2)<<setfill('0')<<hh<<":"<<setw(2)<<setfill('0')
    <<mm<<":"<<setw(2)<<setfill('0')<<ss<<setfill(' ');
}

int leerfecha() {
    int dd,mm,aa;
    char car;
    cin>>dd>>car>>mm>>car>>aa;
    return aa*10000+mm*100+dd;
}

void ImprimirFecha(int FechaComprimida) {
    int dd,mm,aa;
    aa=FechaComprimida/10000;
    mm=(FechaComprimida%10000)/100;
    dd=FechaComprimida%100;
    cout<<setw(2)<<setfill('0')<<dd<<'/'<<
        setw(2)<<setfill('0')<<mm<<'/'<<aa<<setfill(' ');
}
void procesarTipo(char tipo) {
    if (tipo=='M') {
        cout<<"-  MEDIANO   ";
    }
    else {
        if (tipo=='P') {
            cout<<"-  PEQUENO   ";
        }
        else {
            if (tipo=='C') {
                cout<<"-  GRANDE    ";
            }

        }
    }
}



//esta funcion procesa el siguiente tipo de texto:
//  Farfan/Salazar/Margot
void leerImprimirNombre(int espaciosBlanco,char delimitador,char reemplazar) {
    int Ncaracteres=0,Imprimir;
    char car;
    cin>>ws;
    while (true) {
        cin.get(car);
        if (car==delimitador) break;
        if (car==reemplazar) car=' ';
        cout.put(car);
        Ncaracteres++;
    }
    Imprimir=espaciosBlanco-Ncaracteres;
    for (int i=0; i<=Imprimir; i++) {
        cout<<" ";
    }
}

void ImprimirCarNVeces(char car,int size,bool salto){
    for(int i=0;i<=size;i++) {
        cout<<car;
    }
    if(salto) cout<<endl;
}