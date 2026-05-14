//
// Created by CompuCraft Lenovo i5 on 08/09/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 170
#define INTERLINEADO 20

//funciones principales:
void ImprimirEncabezado(ofstream &Reporte) {
    Reporte<<setw((MAX_CAR+20)/2)<<"PLATAFORMA TP_Twitch"<<endl;
    Reporte<<setw((MAX_CAR+33)/2)<<"REGISTRO DE LOS CANALES AFILIADOS"<<endl;
    Reporte<<setw((MAX_CAR+54)/2)<<"FECHAS DE CREACION ENTRE EL 01/02/2022 Y EL 01/01/2023"<<endl;
    ImprimirNVecesCaracter(Reporte,'=',MAX_CAR,true);
    cout<<endl;
}

void ProcesarDatos(ifstream &Archivo,ofstream &Reporte, int &cantidadStreams,int &duracionTotal,
    double &IngresosTotales,char &letraCod,int &numCod,double &ingresosMayores){
    int dd,i=1;
    while (true) {
        Archivo>>dd;
        if (Archivo.eof()) break;
        ProcesarCanal(dd,Archivo,Reporte,i,cantidadStreams,duracionTotal,IngresosTotales,letraCod,numCod,
            ingresosMayores);

    }
}

void ImprimirResumenFinal(ofstream &reporte, int cantidadStreams,int duracionTotal,
    double IngresosTotales,char letraCod,int numCod,double ingresosMayores) {
    reporte<<"RESUMEN FINAL"<<endl;
    reporte<<left<<setw(INTERLINEADO*3)<<"CANTIDAD TOTAL DE STREAMS COLOCADOS POR LOS CANALES"<<right<<
        setw(INTERLINEADO)<<cantidadStreams<<endl;
    reporte<<left<<setw(INTERLINEADO*3)<<"DURACION TOTAL DE STREAMS PUBLICADOS:"<<right<<
        setw(INTERLINEADO-2)<<" ";
    ImprimirHora(reporte,duracionTotal);
    reporte<<endl;
    reporte<<left<<setw(INTERLINEADO*3)<<"INGRESOS TOTALES POR STREAMS PUBLICADOS:"<<right<<
        setw(INTERLINEADO-1)<<"$"<<setw(INTERLINEADO/2)<<IngresosTotales<<endl;
    reporte<<"CANAL CON MAYORES INGRESOS POR PUBLICIDAD: "<<
        setw(INTERLINEADO)<<letraCod<<numCod<<setw(INTERLINEADO-8)<<'$'<<
            setw(INTERLINEADO/2)<<ingresosMayores<<endl;;

}



//funciones secundarias
void ProcesarCanal(int dd,ifstream &Arch,ofstream &reporte,int &i,int &cantidadStreams,int &duracionTotal,
    double &IngresosTotales,char &letraCod,int &numCod,double &ingresosMayores) {
    int fechaCreacion,Codigo;
    char letraCodigo;
    int fecha1=comprimirFecha(9,9,2022);
    int fecha2=comprimirFecha(1,1,2023);
    fechaCreacion=leerFechaIncompleta(Arch,dd);
    if (fechaCreacion>fecha1 and fechaCreacion<fecha2) {
    //si se encuentra en el rango de fechas continuamos
        Arch>>letraCodigo>>Codigo;
        ImprimirEncabezadoCanal(Arch,reporte,letraCodigo,Codigo,
            fechaCreacion,i);
        ProcesarStreams(Arch,reporte,cantidadStreams,duracionTotal,IngresosTotales,
            letraCod,numCod,ingresosMayores,letraCodigo,Codigo);
        i++;
    }
    else {
        //en caso de que no, hacemos descarte de linea
        while (Arch.get()!='\n');
    }

}

void ProcesarStreams(ifstream &Arch,ofstream &reporte,int &cantidadStreams,int &duracionTotal,
    double &IngresosTotales,char &letraCod,int &numCod,double &ingresosMayores,char letraCodigo,
    int Codigo) {
    int fechaEmitido,tiempoEmitido,Reproducciones,fechaUltimo=0;
    int duracionTotalS=0,totalReproducciones;
    double totalIngresos;
    ImprimirEncabezado_2(reporte);
    while (true) {
        Arch>>ws;
        fechaEmitido=leerFecha(Arch);
        tiempoEmitido=leerTiempo(Arch);
        Arch>>Reproducciones;
        ImprimirDatos(reporte,tiempoEmitido,fechaEmitido,Reproducciones);
        EvaluarUltimareproduccion(fechaEmitido,fechaUltimo);
        duracionTotalS+=tiempoEmitido;
        totalReproducciones+=Reproducciones;
        cantidadStreams++;
        if (Arch.get()=='\n') break;
    }
    duracionTotal+=duracionTotalS;
    totalIngresos=3.25*(double)totalReproducciones/1000;
    IngresosTotales+=totalIngresos;
    ImprimirNVecesCaracter(reporte,'-',MAX_CAR,true);
    imprimirResumenCanal(reporte,duracionTotalS,fechaUltimo,totalReproducciones,
        totalIngresos);
    evaluarMayor(letraCod,numCod,ingresosMayores,totalIngresos,letraCodigo,Codigo);
}
void evaluarMayor(char &letraCod,int &numCod,double &ingresosMayores,
    double totalIngresos,char letraCodigo,int Codigo) {
    if (totalIngresos>ingresosMayores) {
        ingresosMayores=totalIngresos;
        letraCod=letraCodigo;
        numCod=Codigo;
    }
}

void imprimirResumenCanal(ofstream &reporte,int duracionTotal,
    int fechaUltimo,int totalReproducciones,double totalIngresos) {
    reporte<<"RESUMEN DEL CANAL:"<<endl;
    reporte<<left<<setw(45)<<"DURACION TOTAL DE LAS REPRODUCCIONES:"<<right;
    ImprimirHora(reporte,duracionTotal);
    reporte<<endl;
    reporte<<left<<setw(45)<<"ULTIMA PUBLICACION:"<<right;
    imprimirFecha(reporte,fechaUltimo);
    reporte<<endl;
    reporte<<left<<setw(45)<<"TOTAL DE REPRODUCCIONES:"<<right;
    reporte<<totalReproducciones<<endl;
    reporte<<left<<setw(45)<<"INGRESOS POR PUBLICIDAD:"<<right;
    reporte<<"$"<<totalIngresos<<endl;
    ImprimirNVecesCaracter(reporte,'=',MAX_CAR,true);
}

void EvaluarUltimareproduccion(int fechaEmitido,int &fechaUltimo) {
    if (fechaEmitido>fechaUltimo) {
        fechaUltimo=fechaEmitido;
    }
}

void ImprimirEncabezado_2(ofstream &reporte) {
    reporte<<setw(30)<<"ULTIMAS REPRODUCCIONES"<<endl;
    reporte<<setw(40)<<"FECHA DE PUBLICACION"
        <<setw(20)<<"TIEMPO DE DURACION"
        <<setw(25)<<"NUMERO DE REPRODUCCIONES"<<endl;
}


void ImprimirDatos(ofstream &reporte,int tiempoEmitido,int fechaEmitido,
    int Reproducciones) {
    reporte<<setw(20)<<" ";
    imprimirFecha(reporte,fechaEmitido);
    reporte<<setw(20)<<" ";
    ImprimirHora(reporte,tiempoEmitido);
    reporte<<setw(20)<<Reproducciones<<endl;
}

void ImprimirHora(ofstream &reporte,int tiempoEmitido) {
    int hh,mm,ss;
    hh=tiempoEmitido/3600;
    tiempoEmitido%=3600;
    mm=tiempoEmitido/60;
    tiempoEmitido%=60;
    ss=tiempoEmitido;
    reporte<<setw(2)<<setfill('0')<<hh<<':';
    reporte<<setw(2)<<setfill('0')<<mm<<':';
    reporte<<setw(2)<<setfill('0')<<ss<<setfill(' ');
}

int leerTiempo(ifstream &Arch) {
    int hh,mm,ss;
    char car;
    Arch>>hh>>car>>mm>>car>>ss;
    return comprimirHora(hh,mm,ss);
}

int leerFecha(ifstream &Arch) {
    int dd,mm,aa;
    char car;
    Arch>>dd>>car>>mm>>car>>aa;
    return comprimirFecha(dd,mm,aa);
}

void EncabezadoCanal(ofstream &reporte, int i) {
    reporte<<"CANAL No"<<setw(4)<<i<<endl;
    reporte<<setw(20)<<"NOMBRE"
            <<setw(20)<<"CODIGO"
            <<setw(20)<<"CREADO EL"
            <<setw(28)<<"NUMERO DE SEGUIDORES"<<endl;
}

void ImprimirEncabezadoCanal(ifstream &Arch,ofstream &reporte,
                             char letraCodigo,int Codigo,int fechaCreacion,int i) {
    int NSeguidores;
    EncabezadoCanal(reporte, i);
    reporte<<setw(5)<<" ";
    leerImprimirNombre(Arch,reporte,15,' ',true);
    Arch>>NSeguidores;
    reporte<<setw(INTERLINEADO-5)<<letraCodigo<<Codigo;
    reporte<<setw(15)<<" ";
    imprimirFecha(reporte,fechaCreacion);
    reporte<<setw(INTERLINEADO)<<NSeguidores<<endl;
    ImprimirNVecesCaracter(reporte,'-',MAX_CAR,true);
}

void imprimirFecha(ofstream &reporte,int fecha) {
    int dd,mm,aa;
    aa=fecha/10000;
    fecha=fecha%10000;
    mm=fecha/100;
    fecha=fecha%100;
    dd=fecha;
    reporte<<setw(2)<<setfill('0')<<dd<<'/';
    reporte<<setw(2)<<setfill('0')<<mm<<'/';
    reporte<<setw(4)<<setfill('0')<<aa<<setfill(' ');
}


void leerImprimirNombre(ifstream &Arch,ofstream &reporte,int espaciosBlanco,
    char delimitador,bool mayuscula) {
    char car;
    int imprimir,letras=0;
    Arch>>ws;
    while (true) {
        Arch.get(car);
        if (car==delimitador)break;
        if (mayuscula) {
            if ( car>='a' and car<='<') car-='a'-'A';
        }
        reporte.put(car);
        letras++;
    }
    imprimir=espaciosBlanco-letras;
    ImprimirNVecesCaracter(reporte,' ',imprimir,false);
}

int leerFechaIncompleta(ifstream &Arch,int dd) {
    int mm,aa;
    char car;
    Arch>>car>>mm>>car>>aa;
    return comprimirFecha(dd,mm,aa);
}

int comprimirHora(int hh,int mm,int ss) {
    return hh*3600+mm*60+ss;
}
int comprimirFecha(int dd,int mm,int aa) {
    return aa*10000+mm*100+dd;
}




//funciones secundarias:
void ImprimirNVecesCaracter(ofstream &Reporte,char car,int size,bool salto) {
    for(int i=0;i<size;i++) {
        Reporte.put(car);
    }
    if (salto)Reporte<<endl;
}