#include <iostream>
#include <fstream>
#include <iomanip>
#include <math.h>
using namespace std;
#include  "FuncionesAuxiliares.h"
#define MAX_CAR 188
int main() {
    /*apertura del archivo: */
    ifstream Arch("EmpresaDeEnvios.txt",ios::in);
    if (not Arch.is_open()) {
        cout<<"EmpresaDeEnvios Not Opened"<<endl;
        exit(1);
    }

    //apertura del archivo de reporte
    ofstream ArchReporte("Reporte.txt",ios::out);
    if (not Arch.is_open()) {
        cout<<"EmpresaDeEnvios Not Opened"<<endl;
        exit(1);
    }
    ArchReporte.fixed;
    ArchReporte<<setprecision(2);
    int fecha;
    //lectura de la fecha
    fecha=leerfecha(Arch);
    //imprimir encabezado del reporte
    ImprimirEncabezado(ArchReporte,fecha);
    ImprimirCaracterNVeces(ArchReporte,MAX_CAR,'=',true);
    //lectura he impresion de los repartidores:
    int DNI;
    while (true) {
        Arch>>DNI;
        if (Arch.eof())break;
        //imprimir el repartidor:
        ArchReporte<<"Repartidor: "<<endl;
        ArchReporte<<"Nombre: ";
        leerImprimirTexto(ArchReporte,Arch,60,' ');
        ArchReporte<<"DNI:  "<<DNI<<endl;
        ImprimirCaracterNVeces(ArchReporte,MAX_CAR,'-',true);
        //imprimir datos de la ruta:
        int hh,mm,ss,i=1;
        int gg,min,seg;
        double velocidad_media,tiempoInicio,tiempoFinal,distancia;
        double x1=0,y1=0,x2,y2,angulo,distanciaAcumulada=0;
        double pago,pago_total=0;
        //lectura de la hora de partida
        leerHora(hh,mm,ss,Arch);

        ArchReporte<<"DATOS DE LA RUTA:"<<endl;
        //imprimir encabezado de tramos
        imprimirEncabezadoRuta(ArchReporte);

        while (true) {
            //calcular el tiempoInicio:
            tiempoInicio=CalcularTiempo(hh,mm,ss);
            //imprimir tramo n:
            ArchReporte<<"Tramo "<<i<<": ";
            i++;
            imprimir_Hora(hh,mm,ss,ArchReporte);
            //lectura de la velocidad:
            Arch>>velocidad_media;
            //lectura de la hora
            leerHora(hh,mm,ss,Arch);
            tiempoFinal=CalcularTiempo(hh,mm,ss);
            imprimir_Hora(hh,mm,ss,ArchReporte);
            //imprimir velocidad
            ArchReporte<<setw(10)<<velocidad_media;
            //imprimir distancia
            distancia=((tiempoFinal-tiempoInicio)*velocidad_media)/3600;
            ArchReporte<<setw(10)<<distancia;
            //direcion
            ArchReporte<<setw(5)<<x1<<" - "<<setw(5)<<y1;
            leerDireccion(gg,min,seg,Arch);
            angulo=comprimirDireccion(gg,min,seg);
            x2=distancia*cos(angulo);
            y2=distancia*sin(angulo);
            ArchReporte<<setw(5)<<x2<<" - "<<setw(5)<<y2;
            //imprimir distancia acumulada
            distanciaAcumulada+=distancia;
            //imprimir pago:
            ArchReporte<<setw(10)<<distanciaAcumulada;
            pago=calcularPago(distancia);
            ArchReporte<<setw(10)<<pago<<endl;
            //cambiar el x1 y y1
            x1=x2;
            y1=y2;
            pago_total+=pago;
        }
        ImprimirCaracterNVeces(ArchReporte,MAX_CAR,'-',true);
        ArchReporte<<"PAGO TOTAL AL REPARTIDOR:  "<<pago_total;
    }
}