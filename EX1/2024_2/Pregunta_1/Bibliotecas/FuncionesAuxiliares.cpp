//
// Created by CompuCraft Lenovo i5 on 11/10/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 150
#define INTERLINEADO 20

//Funciones Principales:
void ImprimirEncabezadoReporte(ofstream &reporte) {
    reporte<<setw((MAX_CAR+40)/2)<<"EMPRESA DE REPARTOS A DOMICILIO TP S. A."<<endl;
    reporte<<setw((MAX_CAR+20)/2)<<"CLIENTES POR ATENDER"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

void ProcesarDatos(ofstream &reporte,ifstream &archClientes,ifstream &archPlatos,
    ifstream &archRepartidores,ifstream &archRepartos) {

    int DNI,codDistrito;
    char tipoVehic,desc;
    double descuento;
    while (true) {
        archClientes>>DNI;
        if (archClientes.eof())break;
        reporte<<"CLIENTE: "<<setw(10)<<DNI<<" - ";
        LeerImprimirTexto(reporte,archClientes,INTERLINEADO+10,']',' ');
        archClientes>>codDistrito;
        reporte<<"DISTRITO: ";
        LeerImprimirTexto(reporte,archClientes,INTERLINEADO+10,' ','_');
        archClientes>>tipoVehic>>desc;
        reporte<<"TIPO DE VEHICULO: ";
        ImprimirTipoVehic(reporte,tipoVehic);
        reporte<<"DESCUENTO: ";
        if (desc=='S') {
            archClientes>>descuento>>desc;
        }
        else {
            descuento=0;
        }
        reporte<<descuento<<'%'<<endl;
        ProcesarImprimirRepartos(reporte,archPlatos,archRepartidores,archRepartos,
            DNI,descuento,tipoVehic);
    }

}

//Funciones Secundarias:

void ProcesarImprimirRepartos(ofstream &reporte,ifstream &archPlatos,
    ifstream &archRepartidores,ifstream &archRepartos,
    int DNI,double descuento,char tipoVehic) {
    int codPedido,dniComp,i=1;
    archRepartos.clear();
    archRepartos.seekg(0,ios::beg);
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    reporte<<"REPARTOS:"<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    while (true) {
        archRepartos>>codPedido;
        if (archRepartos.eof())break;
        archRepartos>>dniComp;
        if (dniComp==DNI) {
            ImprimirPedido(reporte,i,codPedido);
            ProcesarPlatos(reporte,archRepartos,archPlatos,
                descuento,tipoVehic);
            i++;
        }
        else {
            //descartamos la linea en caso no sea el mismo dni
            while (archRepartos.get()!='\n');
        }
    }
}

void ProcesarPlatos(ofstream &reporte,ifstream &archRepartos,
    ifstream &archPlatos,double descuento,char tipoVehic) {
    int cantidad,codPlato,i=1;
    double totalSinDescuento=0,descuentoTotalPlatos=0,
        descuentoPorClientes,totalPagadoPorCliente,
        pagoAlRepartidor;
    while (true) {
        archRepartos>>cantidad>>codPlato;
        if (archRepartos.get()=='\n')break;
        buscarPlato(reporte,archPlatos,codPlato,cantidad,
            totalSinDescuento,descuentoTotalPlatos,i);
    }
    descuentoPorClientes=totalSinDescuento*(100-descuento)/100;
    totalPagadoPorCliente=totalSinDescuento-descuentoPorClientes-descuentoTotalPlatos;
    pagoAlRepartidor=procesarPagoRep(tipoVehic,totalSinDescuento);
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    reporte<<setw(INTERLINEADO*3)<<left<<"TOTAL PEDIDO SIN DESCUENTOS: "<<right<<totalSinDescuento<<endl;
    reporte<<setw(INTERLINEADO*3)<<left<<"DESCUENTO TOTAL POR PLATOS: "<<right<<descuentoTotalPlatos<<endl;
    reporte<<setw(INTERLINEADO*3)<<left<<"DESCUENTO DEL CLIENTE: "<<right<<descuentoPorClientes<<endl;
    reporte<<setw(INTERLINEADO*3)<<left<<"TOTAL PAGADO POR EL CLIENTE: "<<right<<totalPagadoPorCliente<<endl;
    reporte<<setw(INTERLINEADO*3)<<left<<"PAGO AL REPARTIDOR: "<<right<<pagoAlRepartidor<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
}

double procesarPagoRep(char tipoVehic,double totalSinDescuento) {
    double pag;
    if (tipoVehic=='M') {
        pag=5;
    }
    else {
        pag=10;
    }
    return pag*totalSinDescuento/100;
}

void buscarPlato(ofstream &reporte,ifstream &archPlatos,
    int codPlato,int cantidad,double &totalSinDescuento,
    double &descuentoTotalPlatos,int &i) {
    int codComp,cantidad1;
    double descuentoPla,precio,subTotal,descuentoCalc;
    char car;
    archPlatos.clear();
    archPlatos.seekg(0,ios::beg);
    while (true) {
        archPlatos>>codComp;
        if (archPlatos.eof())break;
        if (codComp==codPlato) {
            reporte<<setw(2)<<setfill('0')<<i<<")"<<setfill(' ');
            reporte<<codPlato<<"-";
            LeerImprimirTexto(reporte,archPlatos,INTERLINEADO+13,'}',' ');
            archPlatos>>precio>>cantidad1;
            if (archPlatos.get()!='\n') {
                archPlatos>>descuentoPla>>car;
            }
            else{
                descuentoPla=0;
            }
            subTotal=cantidad*precio;
            descuentoCalc=(descuentoPla)*subTotal/100;
            totalSinDescuento+=subTotal;
            descuentoTotalPlatos+=descuentoCalc;
            reporte<<setw(INTERLINEADO)<<cantidad<<
                setw(INTERLINEADO)<<precio<<
                setw(INTERLINEADO)<<subTotal<<
                setw(INTERLINEADO)<<descuentoPla<<'%'<<" - "<<descuentoCalc<<endl;
            i++;
            break;
        }
        else {
            //descarte de linea
            while (archPlatos.get()!='\n');
        }
    }
}

void ImprimirPedido(ofstream &reporte,int i,int codPedido) {
    reporte<<setw(2)<<setfill('0')<<i<<")"<<setfill(' ');
    reporte<<setw(INTERLINEADO)<<"PEDIDO: "<<codPedido<<endl;
    reporte<<setw(INTERLINEADO+10)<<"PLATO";
    reporte<<setw(INTERLINEADO)<<"CANTIDAD";
    reporte<<setw(INTERLINEADO)<<"PRECIO";
    reporte<<setw(INTERLINEADO)<<"SUBTOTAL";
    reporte<<setw(INTERLINEADO)<<"DESCUENTO"<<endl;
}

void ImprimirTipoVehic(ofstream &reporte,char tipoVehic) {
    if (tipoVehic=='M') {
        reporte<<"Motocicleta ";
    }
    else {
        reporte<<"Bicicleta   ";
    }
}

void LeerImprimirTexto(ofstream &reporte,ifstream &arch,
    int EspaciosBlanco,char delimitador,char reemplazar) {
    int imprimir,i=0;
    char car;
    arch>>ws;
    while (true) {
        arch.get(car);
        if (car==delimitador) break;
        if (reemplazar==car)car=' ';
        reporte.put(car);
        i++;
    }
    imprimir=EspaciosBlanco-i;
    ImprimirNVecesCar(reporte,' ',imprimir,false);


}


void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto) {
    for(int i=0;i<size;i++) {
        reporte<<car;
    }
    if(salto) reporte<<endl;
}