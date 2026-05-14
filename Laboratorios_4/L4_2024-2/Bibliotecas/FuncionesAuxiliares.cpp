//
// Created by CompuCraft Lenovo i5 on 26/09/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 120
#define INTERLINEADO 20
#define NO_ENCONTRADO -1
//funciones Principales

void LeerArchivoPlatos(ifstream &archPlatos,int *codigoPlatos,
    double *precioPlatos,int &numPlatos) {
    int codigo;
    double precio;
    numPlatos=0;
    while (true) {
        //lectura de las variables a asignar
        archPlatos>>codigo;
        if (archPlatos.eof())break;
        descarteDeTexto(archPlatos,' ');
        archPlatos>>precio;
        descarteDeTexto(archPlatos,'\n');
        //asignar variables a los arreglos:
        codigoPlatos[numPlatos]=codigo;
        precioPlatos[numPlatos]=precio;
        numPlatos++;
    }

}


void ProcesarDatosImprimirReporte(ofstream &reporte,ifstream &archRepartidores,
    ifstream &archRepartos,int *codigoPlatos,
    double *precioPlatos,int numplatos) {
    double TotalRecaudadoPedidos=0,totalRepartidores=0;
    reporte<<fixed<<setprecision(2);
    ImprimirEncabezadoReporte(reporte);
    ProcesarRepartidores(reporte,archRepartidores,archRepartos,codigoPlatos,
        precioPlatos,numplatos,TotalRecaudadoPedidos,totalRepartidores);
    ImprimirResumenFinal(reporte,TotalRecaudadoPedidos,totalRepartidores);
}

//funciones Secundarias
//double &TotalRecaudadoPedidos,double &totalRepartidores
void ImprimirResumenFinal(ofstream &reporte,
    double TotalRecaudadoPedidos,double totalRepartidores) {
    reporte<<left<<setw(INTERLINEADO*3)<<"TOTAL RECAUDADO POR LOS PEDIDOS SOLICITADOS:"<<right<<
        setw(10)<<TotalRecaudadoPedidos<<endl;
    reporte<<left<<setw(INTERLINEADO*3)<<"TOTAL A PAGAR A LOS REPARTIDORES:"<<right<<
        setw(10)<<totalRepartidores<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
}

void ImprimirRepartidor(ofstream &reporte, ifstream &archRepartidores,
    int &codigoDistrito, int i, int DNI, char &tipoVehic) {
    ImprimirEncabezadoRepartidor(reporte, i);
    LeerImprimirNombre(reporte,archRepartidores,
                       ' ','/',30,true);
    reporte<<setw(INTERLINEADO)<<DNI;
    archRepartidores>>tipoVehic;
    ImprimirTipoVehiculo(reporte,tipoVehic);
    //descarte del resto del vehiculo:
    descarteDeTexto(archRepartidores,' ');
    archRepartidores>>codigoDistrito;
    reporte<<setw(INTERLINEADO)<<codigoDistrito<<"   ";
    LeerImprimirNombre(reporte,archRepartidores,
                       '\n','/',20,false);
    reporte<<endl;
    ImprimirNvecesCar(reporte,'-',MAX_CAR,true);
}

void ProcesarRepartidores(ofstream &reporte,ifstream &archRepartidores,
                          ifstream &archRepartos,int *codigoPlatos,
                          double *precioPlatos,int numplatos,
                          double &TotalRecaudadoPedidos,double &totalRepartidores) {
    int codigoDistrito,i=1,DNI;
    char tipoVehic;

    while (true) {
        archRepartidores>>DNI;
        if (archRepartidores.eof())break;
        ImprimirRepartidor(reporte, archRepartidores,
            codigoDistrito, i, DNI, tipoVehic);
        ProcesarClientesAtender(reporte,archRepartos,tipoVehic,codigoDistrito,
            codigoPlatos,precioPlatos,numplatos,TotalRecaudadoPedidos,totalRepartidores);
        i++;
    }
}

void ImprimirEncabezadoCliente(ofstream &reporte, ifstream &archRepartos,int i) {
    reporte<<setw(5)<<' ';
    reporte<<setw(2)<<setfill('0')<<i<<")  "<<setfill(' ');
    LeerImprimirNombre(reporte,archRepartos,']',' ',
                       60,true);
    reporte<<endl;
    reporte<<setw(5)<<' ';
    reporte<<"PLATOS SOLICITADOS"<<endl;
    reporte<<setw(INTERLINEADO+5)<<"CODIGO";
    reporte<<setw(INTERLINEADO+3)<<"CANTIDAD";
    reporte<<setw(INTERLINEADO-4)<<"PRECIO";
    reporte<<setw(INTERLINEADO+2)<<"SUBTOTAL"<<endl;
}

void ProcesarClientesAtender(ofstream &reporte,ifstream &archRepartos,
                             char tipoVehic,int codigoDistrito,int *codigoPlatos,
                             double *precioPlatos,int numplatos,
                             double &TotalRecaudadoPedidos,double &totalRepartidores) {
    archRepartos.clear();
    archRepartos.seekg(0,ios::beg);
    reporte<<"CLIENTES A ATENDER"<<endl;
    int codDistritoComp,i=1;
    char tipoVehicComp;
    double reciben;
    while (true) {
        archRepartos>>codDistritoComp;
        if (archRepartos.eof())break;
        if (codDistritoComp==codigoDistrito) {
            archRepartos>>tipoVehicComp;
            if (tipoVehicComp==tipoVehic) {
                if (tipoVehic=='M') {
                    reciben=0.1;
                }
                else {
                    reciben=0.05;
                }
                ImprimirEncabezadoCliente(reporte, archRepartos,i);
                ProcesarPlatos(reporte,archRepartos,codigoPlatos,precioPlatos,
                    numplatos,reciben,TotalRecaudadoPedidos,totalRepartidores);
                i++;
            }
            else {
                //descarte de linea
                descarteDeTexto(archRepartos,'\n');
            }
        }
        else{
            //descarte de linea
            descarteDeTexto(archRepartos,'\n');
        }
    }
}

void ProcesarPlatos(ofstream &reporte,ifstream &archRepartos,
    int *codigoPlatos,double *precioPlatos,int numplatos,
    double reciben,double &TotalRecaudadoPedidos,double &totalRepartidores) {
    int i=1,cantidad,codPlato,pos;
    double subTotal,totalPagar=0,repartidor;
    while (true) {
        if (archRepartos.get()=='\n')break;
        archRepartos>>cantidad>>codPlato;
        pos=busquedaPlato(codigoPlatos,numplatos,codPlato);
        if (pos!=NO_ENCONTRADO) {
            reporte<<setw(INTERLINEADO-5)<<" ";
            reporte<<setw(2)<<setfill('0')<<i<<") "<<setfill(' ');
            reporte<<codigoPlatos[pos];
            reporte<<setw(INTERLINEADO)<<cantidad;
            reporte<<setw(INTERLINEADO)<<precioPlatos[pos];
            subTotal=precioPlatos[pos]*cantidad;
            reporte<<setw(INTERLINEADO)<<subTotal<<endl;
            totalPagar+=subTotal;
            i++;
        }
    }
    TotalRecaudadoPedidos+=totalPagar;
    ImprimirNvecesCar(reporte,'-',MAX_CAR,true);
    reporte<<left<<setw(INTERLINEADO*3)<<"TOTAL A PAGAR:"<<right<<
        setw(8)<<totalPagar<<endl;
    repartidor=totalPagar*reciben;
    reporte<<left<<setw(INTERLINEADO*3)<<"PAGO AL REPARTIDOR:"<<right<<
        setw(8)<<repartidor<<endl;
    totalRepartidores+=repartidor;
    ImprimirNvecesCar(reporte,'-',MAX_CAR,true);
    reporte<<left<<setw(INTERLINEADO*3)<<"TOTAL RECAUDADO: "<<right<<
        totalPagar+repartidor<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
}

int busquedaPlato(int *codigoPlatos,int numplatos,int codPlato) {
    for (int i=0;i<numplatos;i++) {
        if (codPlato==codigoPlatos[i]) return i;
    }
    return NO_ENCONTRADO;
}

void ImprimirTipoVehiculo(ofstream &reporte,char tipoVehic) {
    if (tipoVehic=='M') {
        reporte<<setw(INTERLINEADO)<<"MOTOCICLETA";
    }
    else {
        reporte<<setw(INTERLINEADO)<<" BICICLETA ";

    }
}
void ImprimirEncabezadoRepartidor(ofstream &reporte, int i) {
    reporte<<setw(2)<<setfill('0')<<i<<") REPARTIDOR:"<<setfill(' ')<<endl;
    reporte<<setw(INTERLINEADO/2)<<"NOMBRE"<<
            setw(INTERLINEADO+15)<<"DNI"<<
            setw(INTERLINEADO+6)<<"VEHICULO"<<
            setw(INTERLINEADO+14)<<"DISTRITO A VENDER"<<endl;
}

void LeerImprimirNombre(ofstream &reporte,
    ifstream &archRepartidores,char delimitador,char reemplazar,
    int EspaciosBlanco,bool mayuscula) {
    char car,Imprimir;
    int j=0;
    archRepartidores>>ws;
    while (true) {
        archRepartidores.get(car);
        if (car==delimitador)break;
        if (car==reemplazar) car=' ';
        if (mayuscula) {
            if (car>='a' and car<='z') car-='a'-'A';
        }
        reporte.put(car);
        j++;
    }
    Imprimir=EspaciosBlanco-j;
    ImprimirNvecesCar(reporte,' ',Imprimir,false);
}

void ImprimirEncabezadoReporte(ofstream &reporte) {
    reporte<<setw((MAX_CAR+38)/2)<<"EMPRESA DE REPARTOS A DOMICILIO TP S.A"<<endl;
    reporte<<setw((MAX_CAR+44)/2)<<
        "ENTREGAS QUE DEBEN REALIZAR LOS REPARTIDORES"<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
}

void ImprimirNvecesCar(ofstream &reporte,char car,int size,bool salto) {
    for (int i=0;i<size;i++) {
        reporte<<car;
    }
    if (salto) reporte<<endl;
}

void descarteDeTexto(ifstream &arch,char delimitador) {
    /*esta funcion se puede usar como descarte de lineal al
        mandarle como delimitador '\n'
    */
    arch>>ws;
    while (arch.get()!=delimitador);
}
