//
// Created by CompuCraft Lenovo i5 on 11/10/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define INTERLINEADO 20
#define MAX_CAR 170
#define NO_ENCONTRADO -1

//funciones Principales
void LeerDatosArchivoPlatos(const char *NombArch,
                int *codPlato,int *cantidadPlatos,double *precioPlato,
                double *descuentoPlatos,int &numPlatos) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if (not arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares para la lectura:

    int cod,cantidad;
    double precio,descuento;
    char car;
    numPlatos=0;
    while (true) {
        arch>>cod;
        if (arch.eof())break;
        DescarteDeTexto(arch,'}');
        arch>>precio>>cantidad;
        if (arch.get()!='\n') {
            arch>>descuento>>car;
        }
        else {
            descuento=0;
        }
        //asignar a los arreglos:
        codPlato[numPlatos]=cod;
        cantidadPlatos[numPlatos]=cantidad;
        precioPlato[numPlatos]=precio;
        descuentoPlatos[numPlatos]=descuento;
        numPlatos++;
    }
}

void LeerDatosArchivoClientes(const char *NombArch,
        int *codClientes,int *codDistritos,char *tipoVehiculo,
        double *descuentoClientes,int &numClientes) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if (not arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares:
    int cod,codDist;
    char tipo,dcto,car;
    double descuento;
    numClientes=0;
    while (true) {
        arch>>cod;
        if (arch.eof())break;
        DescarteDeTexto(arch,']');
        arch>>codDist;
        DescarteDeTexto(arch,' ');
        arch>>tipo>>dcto;
        if (dcto=='S') {
            arch>>descuento>>car;
        }
        else {
            descuento=0;
        }
        //asignar a los arreglos:
        codClientes[numClientes]=cod;
        codDistritos[numClientes]=codDist;
        tipoVehiculo[numClientes]=tipo;
        descuentoClientes[numClientes]=descuento;
        numClientes++;
    }
}

void VerificarLecturaPlatos(const char *NomArch,
    const int *codPlato,const int *cantidadPlatos,const double *precioPlato,
    const double *descuentoPlatos,int numPlatos) {
    //apertura de archivos:
    ofstream reporte(NomArch,ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NomArch<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    reporte<<"CODIGO"
    <<setw(INTERLINEADO)<<"CANTIDAD"
    <<setw(INTERLINEADO)<<"PRECIO"
    <<setw(INTERLINEADO)<<"DESCUENTO"<<endl;
    for (int i=0;i<numPlatos;i++) {
        reporte<<codPlato[i]<<
            setw(INTERLINEADO)<<cantidadPlatos[i]<<
            setw(INTERLINEADO)<<precioPlato[i]<<
            setw(INTERLINEADO)<<descuentoPlatos[i]<<endl;
    }
}

void VerificarLecturaClientes(const char *NomArch,
        const int *codClientes,const int *codDistritos,
        const char *tipoVehiculo,const double *descuentoClientes,
        int numClientes) {
    //apertura de archivos:
    ofstream reporte(NomArch,ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NomArch<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    reporte<<"CODIGO"
    <<setw(INTERLINEADO)<<"DISTRITO"
    <<setw(INTERLINEADO)<<"TIPO VEHICULO"
    <<setw(INTERLINEADO)<<"DESCUENTO"<<endl;
    for (int i=0;i<numClientes;i++) {
        reporte<<codClientes[i]<<
            setw(INTERLINEADO)<<codDistritos[i]<<
            setw(INTERLINEADO)<<tipoVehiculo[i]<<
            setw(INTERLINEADO)<<descuentoClientes[i]<<endl;
    }
}


void ActualizarDatos(const char *NomArch,
                     const int *codPlato,const int *cantidadPlatos,const double *precioPlato,
                     const double *descuentoPlatos,int numPlatos,
                     const int *codClientes,const int *codDistritos,
                     const char *tipoVehiculo,const double *descuentoClientes,
                     int numClientes,
                     int *atendidos,int *noAtendidos,double *montoEsperado,
                     double *montoBruto,double *montoRecibido) {
    //apertura de archivos:
    ifstream arch(NomArch,ios::in);
    if (not arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NomArch<<endl;
        exit(1);
    }
    int dni,codPedido,posCliente;
    double descuentoCliente;
    actualizarmontoEsperado(cantidadPlatos,precioPlato,montoEsperado,numPlatos);
    while (true) {
        arch>>codPedido;
        if (arch.eof())break;
        arch>>dni;
        posCliente=BusquedaInt(codClientes,numClientes,dni);
        if (posCliente!=NO_ENCONTRADO) {
            descuentoCliente=descuentoClientes[posCliente];
        }
        else {
            descuentoCliente=0;
        }
        PorcesarPlatos(codPlato, cantidadPlatos, precioPlato, descuentoPlatos, numPlatos, atendidos, noAtendidos, montoBruto,
                       montoRecibido, arch,descuentoCliente);
    }
}

void OrdenarArreglos(int *codPlato, int *cantidadPlatos, double *precioPlato,
                      double *descuentoPlatos,int numPlatos,
                     int *atendidos,int *noAtendidos,double *montoEsperado,
                     double *montoBruto,double *montoRecibido) {

    for (int i=0;i<numPlatos-1;i++) {
        for (int k=i+1;k<(numPlatos);k++) {
            if (cantidadPlatos[i]<cantidadPlatos[k]) {
                cambiarInt(codPlato[i],codPlato[k]);
                cambiarInt(cantidadPlatos[i],cantidadPlatos[k]);
                cambiarDouble(precioPlato[i],precioPlato[k]);
                cambiarDouble(descuentoPlatos[i],descuentoPlatos[k]);
                cambiarInt(atendidos[i],atendidos[k]);
                cambiarInt(noAtendidos[i],noAtendidos[k]);
                cambiarDouble(montoEsperado[i],montoEsperado[k]);
                cambiarDouble(montoBruto[i],montoBruto[k]);
                cambiarDouble(montoRecibido[i],montoRecibido[k]);
            }
        }
    }

}

void ImprimirReporte(const char *NomArch,
    int *codPlato, int *cantidadPlatos, double *precioPlato,
                  double *descuentoPlatos,int numPlatos,
                 int *atendidos,int *noAtendidos,double *montoEsperado,
                 double *montoBruto,double *montoRecibido) {
    //apertura de archivos:
    ofstream reporte(NomArch,ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NomArch<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    reporte<<setw((MAX_CAR+39)/2)<<"EMPRESA DE REPARTOS A DOMICILIO TP S.A"<<endl;
    reporte<<setw((MAX_CAR+27)/2)<<"RELACION DE PLATOS VENDIDOS"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw(INTERLINEADO*2)<<"CANTIDAD DE PLATOS";
    reporte<<setw(INTERLINEADO*3)<<"MONTOS RECAUDADOS"<<endl;
    reporte<<"CODIGO";
    reporte<<setw(INTERLINEADO)<<"PRECIO";
    reporte<<setw(INTERLINEADO)<<"PREPARADOS";
    reporte<<setw(INTERLINEADO)<<"ATENDIDOS";
    reporte<<setw(INTERLINEADO)<<"NO ATENDIDOS";
    reporte<<setw(INTERLINEADO)<<"DESCUENTO";
    reporte<<setw(INTERLINEADO)<<"ESPERADO";
    reporte<<setw(INTERLINEADO)<<"BRUTO";
    reporte<<setw(INTERLINEADO)<<"RECIBIDO"<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    for (int i=0;i<numPlatos;i++) {
        reporte<<codPlato[i]<<
            setw(INTERLINEADO)<<precioPlato[i]<<
            setw(INTERLINEADO)<<cantidadPlatos[i]<<
            setw(INTERLINEADO)<<atendidos[i]<<
            setw(INTERLINEADO)<<noAtendidos[i]<<
            setw(INTERLINEADO)<<descuentoPlatos[i]<<'%'<<
            setw(INTERLINEADO)<<montoEsperado[i]<<
            setw(INTERLINEADO)<<montoBruto[i]<<
            setw(INTERLINEADO)<<montoRecibido[i]<<endl;
    }
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

void EliminarNoAtendidos0(int *codPlato, int *cantidadPlatos, double *precioPlato,
                      double *descuentoPlatos,int &numPlatos,
                     int *atendidos,int *noAtendidos,double *montoEsperado,
                     double *montoBruto,double *montoRecibido) {
    for (int i=0;i<numPlatos-1;i++) {
        if (noAtendidos[i]==0) {
            EliminarPlato(codPlato,cantidadPlatos,precioPlato,descuentoPlatos,numPlatos,
            atendidos,noAtendidos,montoEsperado,montoBruto,montoRecibido,i);
            //para verificar el ultimo que se desplazó a la posicion i
            i--;
        }
    }
}

//funciones Secundarias

void EliminarPlato(int *codPlato, int *cantidadPlatos, double *precioPlato,
                      double *descuentoPlatos,int &numPlatos,
                     int *atendidos,int *noAtendidos,double *montoEsperado,
                     double *montoBruto,double *montoRecibido,int pos) {
    for (int i=pos;i<numPlatos;i++) {
        codPlato[i]=codPlato[i+1];
        cantidadPlatos[i]=cantidadPlatos[i+1];
        precioPlato[i]=precioPlato[i+1];
        descuentoPlatos[i]=descuentoPlatos[i+1];
        atendidos[i]=atendidos[i+1];
        noAtendidos[i]=noAtendidos[i+1];
        montoEsperado[i]=montoEsperado[i+1];
        montoBruto[i]=montoBruto[i+1];
        montoRecibido[i]=montoRecibido[i+1];
    }
    numPlatos--;
}

void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto) {
    for (int i=0;i<size;i++) {
        reporte<<car;
    }
    if(salto==true)reporte<<endl;
}

void cambiarDouble(double &dato1,double &dato2) {
    double aux=dato1;
    dato1=dato2;
    dato2=aux;
}
void cambiarInt(int &dato1,int &dato2) {
    int aux=dato1;
    dato1=dato2;
    dato2=aux;
}

void PorcesarPlatos(const int *codPlato, const int *cantidadPlatos,
    const double *precioPlato, const double *descuentoPlatos,
    int numPlatos, int *atendidos, int *noAtendidos, double *montoBruto,
    double *montoRecibido, ifstream &arch,double descuentoCliente) {
    int codP,cantid,posPlato;
    double dcto,pago,dctoCliente;
    int diferencia;
    while (true) {
        arch>>cantid>>codP;
        if (arch.get()=='\n')break;
        posPlato=BusquedaInt(codPlato,numPlatos,codP);
        if (posPlato!=NO_ENCONTRADO) {
            pago=cantid*precioPlato[posPlato];
            dctoCliente=pago*descuentoCliente/100;
            dcto=precioPlato[posPlato]*cantid*descuentoPlatos[posPlato]/100;
            atendidos[posPlato]+=cantid;
            montoBruto[posPlato]+=pago;
            montoRecibido[posPlato]=pago-dcto-dctoCliente;
            if (atendidos[posPlato]>cantidadPlatos[posPlato]) {
                diferencia=atendidos[posPlato]-cantidadPlatos[posPlato];
                atendidos[posPlato]=cantidadPlatos[posPlato];
            }
            else {
                diferencia=0;
            }
            noAtendidos[posPlato]+=diferencia;
        }
    }
}

void actualizarmontoEsperado(const int*cantidadPlatos,
    const double *precioPlato,double *montoEsperado,int numPlatos) {
    //se hace en una funcion independiente, pues no podemos esperar
    //que en el archivo se actualizen si o si todos los platos
    for (int i=0;i<numPlatos;i++) {
        montoEsperado[i]=precioPlato[i]*cantidadPlatos[i];
    }
}

int BusquedaInt(const int *arreglo,int size,int aBuscar) {
    for (int i=0;i<size;i++) {
        if (arreglo[i]==aBuscar) return i;
    }
    return NO_ENCONTRADO;
}

void DescarteDeTexto(ifstream &arch,char delimitador) {
    char car;
    arch>>ws;
    while (arch.get()!=delimitador);
}