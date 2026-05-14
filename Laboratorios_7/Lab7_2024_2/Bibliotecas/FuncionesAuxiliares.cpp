//
// Created by CompuCraft Lenovo i5 on 30/10/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "FuncionesAuxiliares.h"
#define INTERLINEADO 20
#define MAX_CAR 175
#define NO_ENCONTRADO -1

//funciones Principales
void LeerDatosArchivoRepartidores(const char *NombArch,
        int *arrDni,char **arrNombresRepartidores,
        char *arrVehiculos,char **arrDistrito,int *arrCodigoDistritos,
        int &numRepartidores) {
        //apertura de archivo:
        ifstream arch(NombArch,ios::in);
        if (!arch.is_open()) {
                cout << "ERROR EN LA APERTURA DEL ARCHIVO:  " << NombArch << endl;
                exit(1);
        }
        //variables auxiliares:
        int dni,codDist;
        char *ptrNombre,*ptrDistrito,tipoVehiculo;
        numRepartidores = 0;
        while (true) {
                //lectura de variables auxiliares
                arch >> dni;
                if (arch.eof()) break;
                ptrNombre = LeerCadenaExacta(arch,' ');
                arch>>tipoVehiculo;
                DescarteDetexto(arch,' ');
                arch>>codDist;
                ptrDistrito = LeerCadenaExacta(arch,'\n');
                //asignar a los arreglos:
                arrDni[numRepartidores] = dni;
                arrDistrito[numRepartidores] = ptrDistrito;
                arrNombresRepartidores[numRepartidores] = ptrNombre;
                arrVehiculos[numRepartidores] = tipoVehiculo;
                arrCodigoDistritos[numRepartidores]=codDist;
                numRepartidores++;
        }
}

void LeerDatosArchivoPlatosOfrecidos(const char *NombArch,
        int *arrCodigoPlatos,char **arrDescripciones,
        char **arrCategorias,double *arrPrecios,
        double *arrDescuentos,int &numPlatos) {
        //apertura de archivo:
        ifstream arch(NombArch,ios::in);
        if (!arch.is_open()) {
                cout << "ERROR EN LA APERTURA DEL ARCHIVO:  " << NombArch << endl;
                exit(1);
        }
        int codPlato,codDist;
        char *ptrDescripcion,*ptrCategoria,ultimoCar;
        double precio,descuento;
        numPlatos = 0;
        while (true) {
                arch >> codPlato;
                if (arch.eof()) break;
                ptrDescripcion = LeerCadenaExacta(arch,' ');
                arch>>precio;
                ptrCategoria = LeerCategoria(arch);
                if (arch.get() != '\n') {
                        arch>>descuento>>ultimoCar;
                }
                else {
                        descuento = 0;
                }
                //asignar a arreglos:
                arrCodigoPlatos[numPlatos] = codPlato;
                arrCategorias[numPlatos] = ptrCategoria;
                arrPrecios[numPlatos] = precio;
                arrDescuentos[numPlatos] = descuento;
                arrDescripciones[numPlatos] = ptrDescripcion;
                numPlatos++;
        }
}

void VerificarLectura(const char *NombArch,
        int *arrDni,char **arrNombresRepartidores,
        char *arrVehiculos,char **arrDistrito,
        int numRepartidores,int *arrCodigoPlatos,char **arrDescripciones,
        char **arrCategorias,double *arrPrecios,
        double *arrDescuentos,int numPlatos) {
        //apertura de archivo:
        ofstream reporte(NombArch,ios::out);
        if (!reporte.is_open()) {
                cout << "ERROR EN LA APERTURA DEL ARCHIVO:  " << NombArch << endl;
                exit(1);
        }
        reporte<<fixed<<setprecision(2);
        reporte<<"DNI"<<
                setw(INTERLINEADO+3)<<"NOMBRE"<<
                setw(INTERLINEADO+33)<<"VEHICULO"<<
                setw(INTERLINEADO-4)<<"DISTRITO"<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        for(int i=0;i<numRepartidores;i++) {
                reporte<<left<<setw(INTERLINEADO)<<arrDni[i]<<
                setw(INTERLINEADO*2)<<arrNombresRepartidores[i]<<right;
                ImprimirTipoVehiculo(reporte,arrVehiculos[i]);
                reporte<<setw(INTERLINEADO/4)<<' ';
                reporte<<left<<setw(INTERLINEADO+10)<<arrDistrito[i]<<right<<endl;
        }
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        reporte<<"CODIGO"<<
                setw(INTERLINEADO+5)<<"DESCRIPCION"<<
                setw(INTERLINEADO+38)<<"CATEGORIA"<<
                setw(INTERLINEADO+12)<<"PRECIO"<<
                setw(INTERLINEADO)<<"DESCUENTO"<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        for(int i=0;i<numPlatos;i++) {
                reporte<<left<<setw(INTERLINEADO)<<arrCodigoPlatos[i]<<
                setw(INTERLINEADO*3)<<arrDescripciones[i]<<
                setw(INTERLINEADO)<<arrCategorias[i]<<right<<
                setw(INTERLINEADO)<<arrPrecios[i]<<
                setw(INTERLINEADO)<<arrDescuentos[i]<<endl;
        }
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
}

void OrdenarRepartidores(int *arrDni,char **arrNombresRepartidores,
        char *arrVehiculos,char **arrDistrito,
        int *arrCodigoDistritos,int numRepartidores) {
        for(int i=0;i<numRepartidores-1;i++) {
                for(int j=i+1;j<numRepartidores;j++) {
                        if (0<strcmp(arrNombresRepartidores[i],arrNombresRepartidores[j])) {
                                IntercambiarInt(arrDni[i],arrDni[j]);
                                IntercambiarInt(arrCodigoDistritos[i],arrCodigoDistritos[j]);
                                IntercambiarPtrChar(arrNombresRepartidores[i],arrNombresRepartidores[j]);
                                IntercambiarChar(arrVehiculos[i],arrVehiculos[j]);
                                IntercambiarPtrChar(arrDistrito[i],arrDistrito[j]);

                        }
                }
        }
}

void LeerArchivosARealizar(const char*NombArch,
    int *arrDni,char *arrVehiculos,int *arrCodigoDistritos,int numRepartidores,
    int *arrTotalPlatos,double *arrMontoTotalPlatos,
    double *arrDescuentoClientes,double *arrDescuentoPorPlatos,
    double *arrPagoAlRepartidor,double *arrTotalIngresado,
    int *arrCodigoPlatos,double *arrPrecios,double *arrDescuentos,int numPlatos,
    double *arrMontoVendido,double *arrDescuentoAlPlato,
    double *arrPlatosDescuentoAlCliente,double *arrTotalIngresadoPlatos,
    int *arrCantidad){
        //apertura de archivo:
        ifstream arch(NombArch,ios::in);
        if (!arch.is_open()) {
                cout << "ERROR EN LA APERTURA DEL ARCHIVO:  " << NombArch << endl;
                exit(1);
        }
        int dni,nPedido,codDistrito,cantidad,posRepartidor;
        char tipoVehic,descuentoV;
        double dcto,pago;
        cout<<fixed<<setprecision(2);
        while (true) {
                arch>>nPedido;
                if (arch.eof()) break;
                arch>>dni>>codDistrito>>tipoVehic;
                DescarteDetexto(arch,' ');
                arch>>descuentoV;
                if (descuentoV=='S') {
                        arch>>dcto>>descuentoV;
                }
                else{
                        dcto=0;
                }
                posRepartidor=BusquedaRepartidor(arrCodigoDistritos,arrVehiculos,
                        codDistrito,tipoVehic,numRepartidores);
                if (posRepartidor!=NO_ENCONTRADO) {
                        if (arrVehiculos[posRepartidor]=='B') {
                                pago=5;
                        }
                        else {
                                pago=10;
                        }
                        PorcesarPlatos(arch,posRepartidor,dcto,
                        pago,arrTotalPlatos,arrMontoTotalPlatos,
                        arrDescuentoClientes,arrDescuentoPorPlatos,arrPagoAlRepartidor,arrTotalIngresado,
                        arrCodigoPlatos,arrPrecios,arrDescuentos,numPlatos,
                        arrMontoVendido,arrDescuentoAlPlato,arrPlatosDescuentoAlCliente,arrTotalIngresadoPlatos,
                        arrCantidad);
                }
                else {
                        DescarteDetexto(arch,'\n');
                }
        }
}

void OrdenarPlatos(int *arrCodigoPlatos,char **arrDescripciones,
        char **arrCategorias,double *arrPrecios,double *arrDescuentos,
        int numPlatos,double *arrMontoVendido,double *arrDescuentoAlPlato,double *arrDescuentoAlCliente,
        double *arrTotalIngresadoPlatos,int *arrCantidad) {
        for(int i=0;i<numPlatos-1;i++) {
                for(int j=i+1;j<numPlatos;j++) {
                        if (arrCantidad[i]>arrCantidad[j] or
                                (arrCantidad[i]==arrCantidad[j] and
                                        0>strcmp(arrDescripciones[j],arrDescripciones[i]))) {
                                IntercambiarInt(arrCodigoPlatos[i],arrCodigoPlatos[j]);
                                IntercambiarPtrChar(arrDescripciones[i],arrDescripciones[j]);
                                IntercambiarPtrChar(arrCategorias[i],arrCategorias[j]);
                                IntercambiarDouble(arrPrecios[i],arrPrecios[j]);
                                IntercambiarDouble(arrDescuentos[i],arrDescuentos[j]);
                                IntercambiarDouble(arrMontoVendido[i],arrMontoVendido[j]);
                                IntercambiarDouble(arrDescuentoAlPlato[i],arrDescuentoAlPlato[j]);
                                IntercambiarDouble(arrDescuentoAlCliente[i],arrDescuentoAlCliente[j]);
                                IntercambiarDouble(arrTotalIngresadoPlatos[i],arrTotalIngresadoPlatos[j]);
                                IntercambiarInt(arrCantidad[i],arrCantidad[j]);
                        }
                }
        }
}



void ImprimirReporte1(const char*NombArch,
                      int *arrDni,char **arrNombresRepartidores,char *arrVehiculos,
                      char **arrDistritoa,int numRepartidores,int *arrTotalPlatos,
                      double *arrMontoTotalPlatos,double *arrDescuentoClientes,
                      double *arrDescuentoPorPlatos,double *arrPagoAlRepartidor,
                      double *arrTotalIngresado) {
        //apertura de archivo:
        ofstream reporte(NombArch,ios::out);
        if (!reporte.is_open()) {
                cout << "ERROR EN LA APERTURA DEL ARCHIVO:  " << NombArch << endl;
                exit(1);
        }
        reporte<<fixed<<setprecision(2);
        int totalPlatos=0;
        double montoPlatosTotal=0,dctoPlatos=0,dctoCli=0,
                pagoRepartidor=0,total=0;
        ImprimirEncabezadoReporte1(reporte);
        for(int i=0;i<numRepartidores;i++) {
               reporte<<setw(INTERLINEADO/2)<<left<<arrDni[i]<<
                       setw(INTERLINEADO*2)<<arrNombresRepartidores[i]<<right;
                ImprimirTipoVehiculo(reporte,arrVehiculos[i]);
                reporte<<setw(INTERLINEADO+10)<<left<<arrDistritoa[i]<<right;
                reporte<<setw(INTERLINEADO/2-7)<<arrTotalPlatos[i];
                reporte<<setw(INTERLINEADO-5)<<arrMontoTotalPlatos[i]<<
                        setw(INTERLINEADO-5)<<arrDescuentoPorPlatos[i]<<
                        setw(INTERLINEADO-5)<<arrDescuentoClientes[i]<<
                        setw(INTERLINEADO-5)<<arrPagoAlRepartidor[i]<<
                        setw(INTERLINEADO-5)<<arrTotalIngresado[i]<<endl;
                totalPlatos+=arrTotalPlatos[i];
                montoPlatosTotal+=arrMontoTotalPlatos[i];
                dctoPlatos+=arrDescuentoPorPlatos[i];
                dctoCli+=arrDescuentoClientes[i];
                pagoRepartidor+=arrPagoAlRepartidor[i];
                total+=arrTotalIngresado[i];
        }
        ImprimirNVecesCar(reporte,'-',MAX_CAR);
        reporte<<"TOTALES OBTENIDOS: "<<setw(INTERLINEADO*4-1)<<totalPlatos<<
                setw(INTERLINEADO-5)<<montoPlatosTotal<<
                setw(INTERLINEADO-5)<<dctoPlatos<<
                setw(INTERLINEADO-5)<<dctoCli<<
                setw(INTERLINEADO-5)<<pagoRepartidor<<
                setw(INTERLINEADO-5)<<total<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
}



void ImprimirReporte2(const char *NombArch,
                      int *arrCodigoPlatos,char **arrDescripciones,
                      char **arrCategorias,double *arrPrecios,double *arrDescuentos,
                      int numPlatos,double *arrMontoVendido,double *arrDescuentoAlPlato,double *arrDescuentoAlCliente,
                      double *arrTotalIngresadoPlatos,int *arrCantidad) {
        //apertura de archivo:
        ofstream reporte(NombArch,ios::out);
        if (!reporte.is_open()) {
                cout << "ERROR EN LA APERTURA DEL ARCHIVO:  " << NombArch << endl;
                exit(1);
        }
        reporte<<fixed<<setprecision(2);
        int cantidadTotal=0;
        double montoTotal=0,dctoPlatos=0,dctoClientes=0,total=0;
        ImprimirEncabezadoReporte2(reporte);
        for(int i=0;i<numPlatos;i++) {
                reporte<<left<<setw(INTERLINEADO/2)<<arrCodigoPlatos[i]<<
                        setw(INTERLINEADO*2+10)<<arrDescripciones[i]<<
                        setw(INTERLINEADO-5)<<arrCategorias[i]<<right<<
                        setw(INTERLINEADO/2)<<arrPrecios[i];
                if (arrDescuentos[i]!=0) {
                        reporte<<setw(INTERLINEADO/2+1)<<arrDescuentos[i]<<'%';
                }
                else {
                        reporte<<setw(INTERLINEADO/2+2)<<"NO";
                }
                reporte<<setw(INTERLINEADO/2)<<arrCantidad[i]<<
                        setw(INTERLINEADO-5)<<arrMontoVendido[i]<<
                        setw(INTERLINEADO-5)<<arrDescuentoAlPlato[i]<<
                        setw(INTERLINEADO-5)<<arrDescuentoAlCliente[i]<<
                        setw(INTERLINEADO-5)<<arrTotalIngresadoPlatos[i]<<endl;
                cantidadTotal+=arrCantidad[i];
                montoTotal+=arrMontoVendido[i];
                dctoPlatos+=arrDescuentoAlPlato[i];
                dctoClientes+=arrDescuentoAlCliente[i];
                total+=arrTotalIngresadoPlatos[i];
        }
        ImprimirNVecesCar(reporte,'-',MAX_CAR);
        reporte<<"TOTALES OBTENIDOS: "<<setw(INTERLINEADO*4+8)<<
                cantidadTotal<<
                        setw(INTERLINEADO-5)<<montoTotal<<
                        setw(INTERLINEADO-5)<<dctoPlatos<<
                        setw(INTERLINEADO-5)<<dctoClientes<<
                        setw(INTERLINEADO-5)<<total<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
}

//funciones Secundarias
void ImprimirEncabezadoReporte2(ofstream &reporte) {
        reporte<<setw((MAX_CAR+40)/2)<<"EMPRESA DE REPARTOS A DOMICILIO TP S. A."<<endl;
        reporte<<setw((MAX_CAR+25)/2)<<"ENTREGAS POR PLATOS"<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        reporte<<
                        setw(INTERLINEADO*6+1)<<"MONTO"<<
                        setw(INTERLINEADO-3)<<"DESCUENTO"<<
                        setw(INTERLINEADO-5)<<"DESCUENTO"<<
                        setw(INTERLINEADO-6)<<"TOTAL"<<endl;
        reporte<<"CODIGO"<<
                        setw(INTERLINEADO-5)<<"DESCRIPCION"<<
                        setw(INTERLINEADO*2+8)<<"CATEGORIA"<<
                        setw(INTERLINEADO-5)<<"PRECIO"<<
                        setw(INTERLINEADO-5)<<"DESCUENTO"<<
                        setw(INTERLINEADO-8)<<"CANTIDAD"<<
                        setw(INTERLINEADO-9)<<"VENDIDO"<<
                        setw(INTERLINEADO-5)<<"AL PLATO"<<
                        setw(INTERLINEADO-3)<<"AL CLIENTE"<<
                        setw(INTERLINEADO/2+5)<<"INGRESADO"<<endl;
        ImprimirNVecesCar(reporte,'-',MAX_CAR);
}

void ImprimirEncabezadoReporte1(ofstream &reporte) {
        reporte<<setw((MAX_CAR+40)/2)<<"EMPRESA DE REPARTOS A DOMICILIO TP S. A."<<endl;
        reporte<<setw((MAX_CAR+25)/2)<<"ENTREGAS POR REPARTIDORES"<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR);
        reporte<<
                        setw(INTERLINEADO*6-18)<<"TOTAL DE"<<
                        setw(INTERLINEADO-6)<<"MONTO TOTAL"<<
                        setw(INTERLINEADO-5)<<"DESCUENTO"<<
                        setw(INTERLINEADO-7)<<"DESCUENTOS"<<
                        setw(INTERLINEADO-5)<<"PAGO AL"<<
                        setw(INTERLINEADO-7)<<"TOTAL"<<endl;
        reporte<<"DNI"<<
                        setw(INTERLINEADO-7)<<"NOMBRE"<<
                        setw(INTERLINEADO*2+2)<<"VEHICULO"<<
                        setw(INTERLINEADO-5)<<"DISTRITO"<<
                        setw(INTERLINEADO+8)<<"PLATOS"<<
                        setw(INTERLINEADO-5)<<"POR PLATOS"<<
                        setw(INTERLINEADO-5)<<"POR PLATOS"<<
                        setw(INTERLINEADO-5)<<"POR CLIENTES"<<
                        setw(INTERLINEADO-5)<<"REPARTIDOR"<<
                        setw(INTERLINEADO-7)<<"INGRESADO"<<endl;
        ImprimirNVecesCar(reporte,'-',MAX_CAR);
}

void PorcesarPlatos(ifstream &arch,int posRepartidor,double dcto,
        double pago,int *arrTotalPlatos,double *arrMontoTotalPlatos,
        double *arrDescuentoClientes,double *arrDescuentoPorPlatos,
        double *arrPagoAlRepartidor,double *arrTotalIngresado,
        int *arrCodigoPlatos,double *arrPrecios,double *arrDescuentos,int numPlatos,
        double *arrMontoVendido,double *arrDescuentoAlPlato,
        double *arrPlatosDescuentoAlCliente,double *arrTotalIngresadoPlatos,
        int *arrCantidad) {
        int cantidad,codPlato,posPlato;
        double precio,dctoCli,dctoPlato,precioPedido=0;
        while (true) {
                arch>>cantidad>>codPlato;
                posPlato=BusquedaInt(arrCodigoPlatos,numPlatos,codPlato);
                if (posPlato!=NO_ENCONTRADO) {
                        precio=arrPrecios[posPlato]*cantidad;
                        dctoCli=dcto*precio/100;
                        dctoPlato=precio*arrDescuentos[posPlato]/100;
                        arrTotalPlatos[posRepartidor]+=cantidad;
                        arrMontoTotalPlatos[posRepartidor]+=precio;
                        arrDescuentoClientes[posRepartidor]+=dctoCli;
                        arrDescuentoPorPlatos[posRepartidor]+=dctoPlato;
                        //actualizar platos:
                        arrMontoVendido[posPlato]+=precio;
                        arrDescuentoAlPlato[posPlato]+=dctoPlato;
                        arrPlatosDescuentoAlCliente[posPlato]+=dctoCli;
                        arrCantidad[posPlato]++;
                        arrTotalIngresadoPlatos[posPlato]+=precio-dctoCli-dctoPlato;
                        precioPedido+=precio-dctoCli-dctoPlato;
                }
                if (arch.get()=='\n')break;
        }
        arrPagoAlRepartidor[posRepartidor]+=(pago*precioPedido)/100;
        arrTotalIngresado[posRepartidor]+=precioPedido-arrPagoAlRepartidor[posRepartidor];
}

int BusquedaRepartidor(int *arrCodDistrito,char *arrVehiculos,
        int codDistrito,char tipoVehic,int numRepartidores) {
        for (int i=0;i<numRepartidores;i++) {
                if (arrCodDistrito[i]==codDistrito and
                        arrVehiculos[i]==tipoVehic)
                        return i;
        }
        return NO_ENCONTRADO;
}

int BusquedaInt(int *arrInt,int numDatos,int aBuscar) {
        for(int i=0;i<numDatos;i++) {
                if(arrInt[i]==aBuscar) return i;
        }
        return NO_ENCONTRADO;
}

void IntercambiarInt(int &dato1,int &dato2) {
        int aux = dato1;
        dato1 = dato2;
        dato2 = aux;
}
void IntercambiarDouble(double &dato1,double &dato2) {
        double aux = dato1;
        dato1 = dato2;
        dato2 = aux;
}

void IntercambiarPtrChar(char *&dato1,char *&dato2) {
        char *aux = dato1;
        dato1 = dato2;
        dato2 = aux;
}

void IntercambiarChar(char &dato1,char &dato2) {
        char aux = dato1;
        dato1 = dato2;
        dato2 = aux;
}

void ImprimirNVecesCar(ofstream &reporte,char car,int size) {
        for(int i=0;i<size;i++) {
                reporte<<car;
        }
        reporte<<endl;
}
void ImprimirTipoVehiculo(ofstream &reporte,char Vehiculo) {
        if (Vehiculo == 'B') {
                reporte<<left<<setw(INTERLINEADO-5)<<"BICICLETA"<<right;
        }
        else {
                reporte<<left<<setw(INTERLINEADO-5)<<"MOTOCICLETA"<<right;
        }
}

char *LeerCategoria(ifstream &arch) {
        char *ptr,texto[20]{};
        int i=0;
        arch>>ws>>texto;
        ptr=new char[strlen(texto)+1];
        strcpy(ptr,texto);
        return ptr;
}
void DescarteDetexto(ifstream &arch,char delimitador) {
        arch>>ws;
        while (arch.get()!=delimitador);
}

void modificarTexto(char *texto) {
        for (int i=0;texto[i];i++) {
                if (texto[i]=='_') {
                        texto[i]=' ';
                }
        }
}

char *LeerCadenaExacta(ifstream &arch,char delimitador) {
        char *ptr,texto[100];
        arch>>ws>>texto;
        modificarTexto(texto);
        ptr=new char[strlen(texto)+1];
        strcpy(ptr,texto);
        return ptr;
}