//
// Created by CompuCraft Lenovo i5 on 21/10/2025.
//
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
#include "FuncionesAuxiliares.h"
#define NO_ENCONTRADO -1
#define MAX_CAR 200
#define INTERLINEADO 20
#define MAX_CADENA 60

//funciones principales
void LeerDatosReparto(const char *NombArch,
        int *arrCodigoPlatos,int *arrNumPlatosVendidos,
        int &numPlatos) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if (not arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares:
    int codPlato,numPedido,dniCli,cantidadPla;
    numPlatos=0;
    while (true) {
        arch >> numPedido;
        if (arch.eof())break;
        arch>>dniCli;
        int posCod;
        while (true) {
            arch>>cantidadPla>>codPlato;
            //asignar a los arreglos:
            posCod=BusquedaBinariaInt(arrCodigoPlatos,numPlatos,codPlato);
            if (posCod==NO_ENCONTRADO) {
                InsertarOrdenado(arrCodigoPlatos,arrNumPlatosVendidos,numPlatos,
                    cantidadPla,codPlato);
            }
            else {
                arrNumPlatosVendidos[posCod]+=cantidadPla;
            }
            if (arch.get()=='\n')break;

        }
    }
}



void CompletarCantidades(const char *NombArch,
                         double *arrPrecio,double *arrIngresoBruto,double *arrDescuento,double *arrTotal,
                         bool *arrTieneDescuento,int *arrCodigoPlatos,int *arrNumPlatosVendidos,
                         int numPlatos) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if (not arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }

    //variables auxiliares:
    int codPlato;
    double precio,descuento,ingBruto;
    int posCod;
    char car;

    while (true) {
        arch>>codPlato;
        if (arch.eof())break;
        DescarteDeTexto(arch,' ');
        arch>>precio;
        descuento=LeerDescuento(arch);
        //asignar a arreglos:
        posCod=BusquedaBinariaInt(arrCodigoPlatos,numPlatos,codPlato);
        if (posCod!=NO_ENCONTRADO) {
            arrPrecio[posCod]=precio;
            arrDescuento[posCod]=descuento;
            if (arrDescuento[posCod]!=0) {
                arrTieneDescuento[posCod]=true;
            }
            ingBruto=precio*arrNumPlatosVendidos[posCod];
            arrIngresoBruto[posCod]=ingBruto;
            descuento*=ingBruto/100;
            arrDescuento[posCod]=descuento;
            arrTotal[posCod]=ingBruto-descuento;
        }
    }
}

void verificarLectura(const char *NombArch,
                 double *arrPrecio,double *arrIngresoBruto,double *arrDescuento,double *arrTotal,
                 bool *arrTieneDescuento,int *arrCodigoPlatos,int *arrNumPlatosVendidos,
                 int numPlatos) {
    //apertura de archivos:
    ofstream reporte(NombArch,ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    reporte<<setw((MAX_CAR+54)/2)<<"VERIFICAR LA CORRECTA ASIGNACION Y ORDENACION DE DATOS"<<endl;
    ImprimirNVecesCat(reporte,'=',MAX_CAR,true);
    reporte<<"CODIGO"<<
                setw(INTERLINEADO)<<"CANTIDAD VENDIDA"<<
                setw(INTERLINEADO)<<"PRECIO"<<
                setw(INTERLINEADO)<<"DESCUENTO"<<
                setw(INTERLINEADO)<<"INGRESO BRUTO"<<
                setw(INTERLINEADO)<<"DESCUENTO"<<endl;
    for (int i=0;i<numPlatos;i++) {
        reporte<<arrCodigoPlatos[i]<<
            setw(INTERLINEADO)<<arrNumPlatosVendidos[i]<<
            setw(INTERLINEADO)<<arrPrecio[i]<<
            setw(INTERLINEADO)<<arrDescuento[i]<<
            setw(INTERLINEADO)<<arrIngresoBruto[i]<<
            setw(INTERLINEADO)<<arrTotal[i]<<endl;
    }
}


void ImprimirReporteFinal(const char *NombArch,const char *NombRep,
        double *arrPrecio,double *arrIngresoBruto,double *arrDescuento,double *arrTotal,
        bool *arrTieneDescuento,int *arrCodigoPlatos,int *arrNumPlatosVendidos,
        int numPlatos) {
    //apertura de archivos:
    ofstream reporte(NombRep,ios::out);
    if (not reporte.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombRep<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    ifstream arch(NombArch,ios::in);
    if (not arch.is_open()) {
        cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
        exit(1);
    }
    int codPlato,posPlato,i=1;
    char nombrePlato[MAX_CADENA],categoria[MAX_CADENA];
    double precio,totalIngresoBruto=0,totalFinal=0;
    ImprimirEncabezado(reporte);
    while (true) {
        arch>>codPlato;
        if (arch.eof())break;
        posPlato=BusquedaBinariaInt(arrCodigoPlatos,numPlatos,codPlato);
        if (posPlato!=NO_ENCONTRADO) {
            arch>>nombrePlato>>precio>>categoria;
            if (arch.get()!='\n') {
                DescarteDeTexto(arch,'\n');
            }
            ModificarCadena(nombrePlato,categoria,arrTieneDescuento[posPlato]);
            reporte<<setw(3)<<setfill('0')<<i<<setfill(' ')<<')'<<
                setw(INTERLINEADO/2)<<arrCodigoPlatos[posPlato]<<"  "<<
                left<<setw(INTERLINEADO*3+10)<<nombrePlato<<right<<
                setw(INTERLINEADO)<<arrNumPlatosVendidos[posPlato]<<
                setw(INTERLINEADO+7)<<arrPrecio[posPlato]<<
                setw(INTERLINEADO)<<arrIngresoBruto[posPlato];
            if (arrTieneDescuento[posPlato]) {
                reporte<<setw(INTERLINEADO)<<arrDescuento[posPlato];
            }
            else{
                reporte<<setw(INTERLINEADO)<<"...";
            }
            reporte<<setw(INTERLINEADO)<<arrTotal[posPlato]<<endl;
            totalIngresoBruto+=arrIngresoBruto[posPlato];
            totalFinal+=arrTotal[posPlato];
            i++;
        }
        else {
            DescarteDeTexto(arch,'\n');
        }
    }
    ImprimirNVecesCat(reporte,'=',MAX_CAR,true);
    reporte<<"TOTAL:"<<setw(INTERLINEADO*7 +7)<<totalIngresoBruto<<
        setw(INTERLINEADO*2)<<totalFinal<<endl;
    ImprimirNVecesCat(reporte,'=',MAX_CAR,true);
}


void ModificarCadena(char *nombrePlato,char *categoria,bool arrTieneDescuento) {
    char texto[20]{'P','R','O','M','O','C','O','N','A','D','O'};
    ModificarNombrePlato(nombrePlato);
    ConcatenarTexto(nombrePlato,categoria);
    if (arrTieneDescuento) {
        ConcatenarTexto(nombrePlato,texto);
    }
}

//funciones secundarias

void ImprimirEncabezado(ofstream &reporte) {
    reporte<<setw((MAX_CAR+39)/2)<<"EMPRESA DE REPARTOS A DOMICILIO TP S.A."<<endl;
    reporte<<setw((MAX_CAR+27)/2)<<"RELACION DE PLATOS VENDIDOS"<<endl;
    ImprimirNVecesCat(reporte,'=',MAX_CAR,true);
    reporte<<setw(3)<<"No."<<
        setw(INTERLINEADO)<<"PLATO OFRECIDO"<<
        setw(INTERLINEADO*4+10)<<"CANTIDAD VENDIDA"<<
        setw(INTERLINEADO)<<"PRECIO"<<
        setw(INTERLINEADO)<<"INGRESO BRUTO";
    reporte<<setw(INTERLINEADO)<<"DESCUENTO";
    reporte<<setw(INTERLINEADO)<<"TOTAL"<<endl;
    ImprimirNVecesCat(reporte,'-',MAX_CAR,true);

}

void ConcatenarTexto(char *nombrePlato,char *categoria) {
    int sizePlato=0;

    for (sizePlato=0;nombrePlato[sizePlato]!=0;sizePlato++);
    nombrePlato[sizePlato]='-';
    sizePlato++;
    for (int k=0;categoria[k]!=0;k++) {
        nombrePlato[sizePlato]=categoria[k];
        sizePlato++;
    }
    nombrePlato[sizePlato]=0;
}

void ModificarNombrePlato(char *nombrePlato) {
    int i=0;
    bool mayuscula=true;
    while (true) {
        if (nombrePlato[i]==0)break;
        if (nombrePlato[i]=='_') {
            nombrePlato[i]=' ';
            mayuscula=true;
        }
        else {
            if (mayuscula) {
                mayuscula=false;
            }
            else {
                if (nombrePlato[i]>='A' and nombrePlato[i]<='Z') {
                    nombrePlato[i]+='a'-'A';
                }
            }
        }

        i++;
    }
}

void ImprimirNVecesCat(ofstream &reporte,char car,int size,bool salto) {
    for (int i=0;i<size;i++) {
        reporte<<car;
    }
    if (salto) reporte<<endl;
}

double LeerDescuento(ifstream &arch) {
    double descuento;
    char car;
    arch>>ws;
    while (true) {
        arch.get(car);
        if (car==' ') {
            arch>>descuento>>car;
            break;
        }
        if (car=='\n') {
            descuento=0;
            break;
        }
    }
    return descuento;
}
void DescarteDeTexto(ifstream &arch,char delimitador) {
    arch>>ws;
    while (arch.get()!=delimitador);
}

void InsertarOrdenado(int *arrCodigoPlatos,int *arrNumPlatosVendidos,int &numPlatos,
                    int cantidadPla,int codPlato) {
    int i=numPlatos-1;
    while(i>=0 and arrCodigoPlatos[i]<codPlato) {
        arrNumPlatosVendidos[i+1]=arrNumPlatosVendidos[i];
        arrCodigoPlatos[i+1]=arrCodigoPlatos[i];
        i--;
    }
    arrNumPlatosVendidos[i+1]=cantidadPla;
    arrCodigoPlatos[i+1]=codPlato;
    numPlatos++;
}

int BusquedaBinariaInt(int *arrInt,int numDatos,int aBuscar) {
    int limiteInf=0,limiteSup=numDatos-1,puntoMedio;
    while (true) {
        if (limiteInf>limiteSup) return NO_ENCONTRADO;
        puntoMedio=(limiteInf+limiteSup)/2;
        if (aBuscar==arrInt[puntoMedio])return puntoMedio;
        if (aBuscar<arrInt[puntoMedio])limiteInf=puntoMedio+1;
        else limiteSup=puntoMedio-1;
    }
}