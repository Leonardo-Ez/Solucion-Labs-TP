//
// Created by CompuCraft Lenovo i5 on 03/10/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define NO_ENCONTRADO -1
#define INTERLINEADO 20
#define MAX_CAR 225
#define MAX_CAR2 210

//funciones principales:
void LeerDatosArchivoRepartidores(int *DniRepartidores,
        int *codDistritos,char *tipoVehiculos,int &numRepartidores) {
    //apertura del archivo:
    ifstream archRepartidores("ArchivosDeDatos/Repartidores.txt",ios::in);
    if (not archRepartidores.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/Repartidores.txt"<<endl;
        exit(1);
    }
    //variables auxiliares:
    int DNI,codDistrito;
    char tipoVe;
    numRepartidores=0;
    while (true) {
        //lectura de variables auxiliares:
        archRepartidores>>DNI;
        if (archRepartidores.eof())break;
        archRepartidores>>tipoVe;
        DescartarTexto(archRepartidores,' ');
        archRepartidores>>codDistrito;
        DescartarTexto(archRepartidores,'\n');
        //asignar a los arreglos:
        DniRepartidores[numRepartidores]=DNI;
        codDistritos[numRepartidores]=codDistrito;
        tipoVehiculos[numRepartidores]=tipoVe;
        numRepartidores++;
    }
}

void LeerDatosArchivoPlatos(int *codigosPlatos,double *precioPlatos,
        double *descuentosPlatos,int &numPlatos) {
    //apertura del archivo:
    ifstream archPlatos("ArchivosDeDatos/PlatosOfrecidos.txt",ios::in);
    if (not archPlatos.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/PlatosOfrecidos.txt"<<endl;
        exit(1);
    }
    //variables auxiliares:
    int codigo,entero;
    double precio,descuento;
    char car;
    numPlatos=0;
    while (true) {
        archPlatos>>codigo;
        if (archPlatos.eof())break;
        archPlatos>>precio;
        if (archPlatos.get()=='\n') {
            descuento=0;
        }
        else {
            archPlatos>>descuento>>car;
        }
        codigosPlatos[numPlatos]=codigo;
        precioPlatos[numPlatos]=precio;
        descuentosPlatos[numPlatos]=descuento;
        numPlatos++;
    }
}

void TestLecturaRepartidores(int *DniRepartidores,
        int *codDistritos,char *tipoVehiculos,int size) {
    //apertura de archivo:
    ofstream reporte("ArchivosDeReporte/TestRepartidores.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeReporte/TestRepartidores.txt"<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    ImprimirEncabezadoRepartidores(reporte);
    for (int i=0;i<size;i++) {
        reporte<<DniRepartidores[i];
        reporte<<setw(INTERLINEADO)<<codDistritos[i];
        ImprimirTipo(reporte,tipoVehiculos[i]);
        reporte<<endl;
    }

}

void TestLecturaPlatos(int *codigosPlatos,double *precioPlatos,
        double *descuentosPlatos,int numPlatos) {
    //apertura de archivo:
    ofstream reporte("ArchivosDeReporte/TestPlatos.txt",ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeReporte/TestPlatos.txt"<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    ImprimirEncabezadoPlatos(reporte);
    for (int i=0;i<numPlatos;i++) {
        reporte<<codigosPlatos[i];
        reporte<<setw(INTERLINEADO)<<precioPlatos[i];
        reporte<<setw(INTERLINEADO)<<descuentosPlatos[i]<<" %";
        reporte<<endl;
    }
}


void CompletarArreglos(int *DniRepartidores,int *codDistritos,char *tipoVehiculos,
                       int numRepartidores,int *TotalDePlatos,double *montosTotalPorPlatos,
                       double *descuentosPorPlatos,double *descuentosPorClientes,double *pagoRepartidores,double *totalIngresos,
                       int *codigosPlatos,double *precioPlatos,double *descuentosPlatos,int numPlatos,
                       int *cantidadPlatos,double *montoVendido,double *descuentoAlPlato,
                       double *descuentoAlClientes,double *TotalIngresado) {

    //apertura del archivo:
    ifstream archrRepartos("ArchivosDeDatos/RepartosARealizar.txt",ios::in);
    if (not archrRepartos.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<"ArchivosDeDatos/RepartosARealizar.txt"<<endl;
        exit(1);
    }
    //variables auxiliares:
    int codDist,posRepartidor;
    char tipoVehic,descuento,car;
    double ValDescuento;
    while (true) {
        //lectura de variables auxiliares:
        archrRepartos>>codDist;
        if (archrRepartos.eof())break;
        archrRepartos>>tipoVehic;
        DescartarTexto(archrRepartos,']');
        archrRepartos>>descuento;
        if (descuento=='N') {
            ValDescuento=0;
        }
        else {
            archrRepartos>>ValDescuento>>car;
        }
        posRepartidor=BusquedaRepartidor(codDistritos,numRepartidores,codDist,
            tipoVehic,tipoVehiculos);

        //otra funcion:


        ProcesarPlatos(tipoVehiculos, TotalDePlatos, montosTotalPorPlatos, descuentosPorPlatos, descuentosPorClientes,
                       pagoRepartidores, totalIngresos, codigosPlatos, precioPlatos, descuentosPlatos, numPlatos,
                       cantidadPlatos, montoVendido, descuentoAlPlato, descuentoAlClientes, TotalIngresado, archrRepartos,
                       posRepartidor, ValDescuento);
    }

}



void ImprimirReporte(const char *nomArchRep,const char *nomArchReporte,
                     int *DniRepartidores,int *codDistritos,char *tipoVehiculos,
                     int numRepartidores,int *TotalDePlatos,double *montosTotalPorPlatos,
                     double *descuentosPorPlatos,double *descuentosPorClientes,
                     double *pagoRepartidores,double *totalIngresos) {
    //apertura de archivo:
    ofstream reporte(nomArchReporte,ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<nomArchReporte<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    int NumPlatos=0;
    double totalmontosPlatos=0,totaldescuentosPlatos=0,totalRepartidor=0,
        totalIngresado=0,descuentoClientes=0;
    ImprimirEncabezadosRepartidores(reporte);
    for (int i=0;i<numRepartidores;i++) {
        reporte<<DniRepartidores[i]<<
            setw(INTERLINEADO/3)<<' ';
        BuscarImprimirNombre(DniRepartidores[i],nomArchRep,reporte,40);
            reporte<<setw(INTERLINEADO/3)<<' ';
        ImprimirTipo(reporte,tipoVehiculos[i]);
        reporte<<setw(INTERLINEADO)<<codDistritos[i]<<
            setw(INTERLINEADO)<<TotalDePlatos[i]<<
            setw(INTERLINEADO)<<montosTotalPorPlatos[i]<<
            setw(INTERLINEADO)<<descuentosPorPlatos[i]<<
            setw(INTERLINEADO)<<descuentosPorClientes[i]<<
            setw(INTERLINEADO)<<pagoRepartidores[i]<<
            setw(INTERLINEADO)<<totalIngresos[i]<<endl;
        NumPlatos+=TotalDePlatos[i];
        totalmontosPlatos+=montosTotalPorPlatos[i];
        totaldescuentosPlatos+=descuentosPorPlatos[i];
        descuentoClientes+=descuentosPorClientes[i];
        totalRepartidor+=pagoRepartidores[i];
        totalIngresado+=totalIngresos[i];
    }
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<"TOTALES OBTENIDOS:";
    reporte<<setw(INTERLINEADO*3+26)<<' '<<
            setw(INTERLINEADO-4)<<NumPlatos<<
            setw(INTERLINEADO)<<totalmontosPlatos<<
            setw(INTERLINEADO)<<totaldescuentosPlatos<<
            setw(INTERLINEADO)<<descuentoClientes<<
            setw(INTERLINEADO)<<totalRepartidor<<
            setw(INTERLINEADO)<<totalIngresado<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);

}

void ImprimirReporte2(const char *nomArchRep,const char *nomArchReporte,
                      int *codigosPlatos,double *precioPlatos,double *descuentosPlatos,int numPlatos,
                      int *cantidadPlatos,double *montoVendido,double *descuentoAlPlato,
                      double *descuentoAlClientes,double *TotalIngresado) {
    //apertura de archivo
    ofstream reporte(nomArchReporte,ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<nomArchReporte<<endl;
        exit(1);
    }
    int cantidad=0;
    double precios=0,descuentos=0,montoVendidos=0,
        descPlato=0,descCli=0,totalIng=0;
    reporte<<fixed<<setprecision(2);
    ImprimirEncabezadoPlatosReporte(reporte);
    for (int i=0;i<numPlatos;i++) {
        reporte<<codigosPlatos[i]<<setw(INTERLINEADO/3)<<' ';
        BuscarImprimirNombre(codigosPlatos[i],nomArchRep,reporte,50);
        reporte<<setw(INTERLINEADO)<<precioPlatos[i];
        if (descuentosPlatos[i]==0) {
            reporte<<setw(INTERLINEADO)<<"NO";
        }
        else {
            reporte<<setw(INTERLINEADO-1)<<descuentosPlatos[i]<<'%';
        }

        reporte<<setw(INTERLINEADO)<<cantidadPlatos[i]<<
                setw(INTERLINEADO)<<montoVendido[i]<<
                    setw(INTERLINEADO)<<descuentoAlPlato[i];
        reporte<<setw(INTERLINEADO)<<descuentoAlClientes[i]<<
                setw(INTERLINEADO)<<TotalIngresado[i]<<endl;
        precios+=precioPlatos[i];
        descuentos+=descuentosPlatos[i];
        cantidad+=cantidadPlatos[i];
        montoVendidos+=montoVendido[i];
        descPlato+=descuentoAlPlato[i];
        descCli+=descuentoAlClientes[i];
        totalIng+=TotalIngresado[i];
    }
    ImprimirNVecesCar(reporte,'=',MAX_CAR2,true);
    reporte<<"TOTALES OBTENIDOS:";
    reporte<<setw(INTERLINEADO+43)<<precios;
    reporte<<setw(INTERLINEADO-1)<<descuentos<<'%';
    reporte<<setw(INTERLINEADO)<<cantidad<<
                setw(INTERLINEADO)<<montoVendidos<<
                    setw(INTERLINEADO)<<descPlato;
    reporte<<setw(INTERLINEADO)<<descCli<<
            setw(INTERLINEADO)<<totalIng<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR2,true);

}

//funciones secundarias:

void ImprimirEncabezadoPlatosReporte(ofstream &reporte) {
    reporte<<setw((MAX_CAR2+40)/2)<<"EMPRESA DE REPARTOS A DOMICIOLIO TP S.A."<<endl;
    reporte<<setw((MAX_CAR2+25)/2)<<"ENTREGAS POR PLATOS"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR2,true);
    reporte<<" "<<
            setw(INTERLINEADO*5+41)<<"MONTO"<<
            setw(INTERLINEADO)<<"DESCUENTO"<<
            setw(INTERLINEADO)<<"DESCUENTO"<<
            setw(INTERLINEADO)<<"TOTAL"<<endl;
    reporte<<"CODIGO"<<
            setw(INTERLINEADO-4)<<"DESCRIPCION"<<
            setw(INTERLINEADO+40)<<"PRECIO"<<
            setw(INTERLINEADO)<<"DESCUENTO"<<
            setw(INTERLINEADO)<<"CANTIDAD"<<
            setw(INTERLINEADO)<<"VENDIDO"<<
            setw(INTERLINEADO)<<"AL PLATO"<<
            setw(INTERLINEADO)<<"AL CLIENTE"<<
            setw(INTERLINEADO)<<"INGRESADO"<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR2,true);
}

void BuscarImprimirNombre(int Codigo,const char *nomArchRep,ofstream &reporte,int size) {
    //apertura de archivo:
    ifstream archNombres(nomArchRep,ios::in);
    if (not archNombres.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<nomArchRep<<endl;
        exit(1);
    }
    int cod;
    while (true) {
        archNombres>>cod;
        if (archNombres.eof()) break;
        if (cod==Codigo) {
            LeerImprimirNombre(reporte,archNombres,'\n',size);
            break;
        }
        else {
            DescartarTexto(archNombres,'\n');
        }
    }
}

void LeerImprimirNombre(ofstream &reporte,ifstream &archNombres,char delimitador,
    int size) {
    char car;
    int i=0,Imprimir;
    archNombres>>ws;
    while (true) {
        archNombres.get(car);
        if (car==delimitador) break;
        reporte.put(car);
        i++;
    }
    Imprimir=size-i;
    ImprimirNVecesCar(reporte,' ',Imprimir,false);
}


void ImprimirEncabezadosRepartidores(ofstream &reporte) {
    reporte<<setw((MAX_CAR+40)/2)<<"EMPRESA DE REPARTOS A DOMICIOLIO TP S.A."<<endl;
    reporte<<setw((MAX_CAR+25)/2)<<"ENTREGAS POR REPARTIDORES"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<
            setw(INTERLINEADO*4 +43)<<"TOTAL DE"<<
            setw(INTERLINEADO)<<"MONTO TOTAL"<<
            setw(INTERLINEADO)<<"DESCUENTO"<<
            setw(INTERLINEADO)<<"DESCUENTOS"<<
            setw(INTERLINEADO)<<"PAGO AL"<<
            setw(INTERLINEADO-3)<<"TOTAL"<<endl;
    reporte<<"DNI"<<
            setw(INTERLINEADO*2 -23)<<"NOMBRE"<<
            setw(INTERLINEADO+14+24)<<"VEHICULO"<<
            setw(INTERLINEADO+4)<<"DISTRITO"<<
            setw(INTERLINEADO)<<"PLATOS"<<
            setw(INTERLINEADO)<<"POR PLATOS"<<
            setw(INTERLINEADO)<<"POR PLATOS"<<
            setw(INTERLINEADO)<<"POR CLIENTES"<<
            setw(INTERLINEADO)<<"REPARTIDOR"<<
            setw(INTERLINEADO)<<"INGRESADO"<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
}
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto) {
    for (int i=0;i<size;i++) {
        reporte<<car;
    }
    if (salto) reporte<<endl;
}

void ProcesarPlatos(char *tipoVehiculos, int *TotalDePlatos, double *montosTotalPorPlatos,
    double *descuentosPorPlatos, double *descuentosPorClientes,
    double *pagoRepartidores, double *totalIngresos, int *codigosPlatos,
    double *precioPlatos, double *descuentosPlatos, int numPlatos, int *cantidadPlatos,
    double *montoVendido, double *descuentoAlPlato, double *descuentoAlClientes, double *TotalIngresado,
    ifstream &archrRepartos, int posRepartidor, double ValDescuento) {
    int cantidad,codigoPla,posPla;
    double montoVender,descPlato,descCli;
    while (true) {
        if (archrRepartos.get()=='\n')break;
        archrRepartos>>cantidad>>codigoPla;
        posPla=BusquedaInt(codigosPlatos,codigoPla,numPlatos);
        if (posPla!=NO_ENCONTRADO) {
            montoVender=cantidad*precioPlatos[posPla];
            descPlato=montoVender*(descuentosPlatos[posPla]/100);
            descCli=montoVender*ValDescuento/100;
            //variables de platos:
            cantidadPlatos[posPla]+=cantidad;
            montoVendido[posPla]+=montoVender;
            descuentoAlPlato[posPla]+=descPlato;
            descuentoAlClientes[posPla]+=descCli;
            TotalIngresado[posPla]+=(montoVender-descPlato-descCli);

            if (posRepartidor!=NO_ENCONTRADO) {
                TotalDePlatos[posRepartidor]+=cantidad;
                montosTotalPorPlatos[posRepartidor]+=montoVender;
                descuentosPorPlatos[posRepartidor]+=descPlato;
                descuentosPorClientes[posRepartidor]+=descCli;
                pagoRepartidores[posRepartidor]+=(montoVender*ProcesarPagoRepartidor(tipoVehiculos[posRepartidor])/100);
                totalIngresos[posRepartidor]+=montoVender-descPlato-descCli-montoVender*ProcesarPagoRepartidor(tipoVehiculos[posRepartidor])/100;
            }
        }
    }
}

double ProcesarPagoRepartidor(char tipoVehiculos) {
    if (tipoVehiculos=='M') {
        return 10;
    }
    else {
        return 5;
    }
}
int BusquedaInt(int *Busqueda,int abuscar,int size) {
    for (int i=0;i<size;i++) {
        if (Busqueda[i]==abuscar) return i;
    }
    return NO_ENCONTRADO;
}

int BusquedaRepartidor(int *codDistritos,int numRepartidores,
    int codDist,char tipoVehic,char *tipoVehiculos) {
    for (int i=0;i<numRepartidores;i++) {
        if (codDist==codDistritos[i] and tipoVehiculos[i]==tipoVehic) {
            return i;
        }
    }
    return NO_ENCONTRADO;
}

void ProcesarPlatos(ifstream &archrRepartos) {

}


void ImprimirTipo(ofstream &reporte,char tipo) {
    if (tipo=='M') {
        reporte<<setw(INTERLINEADO)<<"Motocicleta";
    }
    if (tipo=='B') {
        reporte<<setw(INTERLINEADO)<<" Bicicleta ";
    }
}
void ImprimirEncabezadoRepartidores(ofstream &reporte) {
    reporte<<"DNI"<<
        setw(INTERLINEADO+5)<<"CODIGO DISTRITO"<<
        setw(INTERLINEADO)<<"TIPO VEHICULO"<<endl;
}

void ImprimirEncabezadoPlatos(ofstream &reporte) {
    reporte<<"CODIGO"<<
        setw(INTERLINEADO)<<"PRECIO"<<
        setw(INTERLINEADO)<<"DESCUENTO"<<endl;
}

double LeerDescuento(ifstream &archPlatos,int entero) {
    int num;
    char car;
    archPlatos>>car>>num>>car;
    return entero+((double)num/100);
}

void DescartarTexto(ifstream &arch,char delimitador) {
    arch>>ws;
    while (arch.get()!=delimitador);
}