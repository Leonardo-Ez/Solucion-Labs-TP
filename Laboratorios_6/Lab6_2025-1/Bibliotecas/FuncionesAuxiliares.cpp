//
// Created by CompuCraft Lenovo i5 on 17/10/2025.
//
#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define INTERLINEADO 20
#define MAX_CAR 173
#define SIZE_PLACAS 9
#define NO_ENCONTRADO -1
//funciones principales;
void LeerDatosArchivoTablaInfrac(const char *NombArch,
        int *arrCodInfrac,double *arrMultasInfrac,
        int &numInfracciones) {
        //apertura de archivos:
        ifstream arch(NombArch,ios::in);
        if (not arch.is_open()) {
                cout << "ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }

        //variables auxiliares:
        int cod;
        double multa;
        numInfracciones = 0;
        while (true) {
                arch >> cod ;
                if (arch.eof()) break;
                arch>>multa;
                DescarteDeTexto(arch,'\n');
                InsertarOrdenado(cod,multa,
                        arrCodInfrac,arrMultasInfrac,numInfracciones);
        }
}

void TestLecturaTablaInfracc(const char *NombArch,
        int *arrCodInfrac,double *arrMultasInfrac,
        int numInfracciones) {
        //apertura de archivo:
        ofstream reporte(NombArch,ios::out);
        if (not reporte.is_open()) {
                cout << "ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        reporte<<fixed<<setprecision(2);
        reporte<<"CODIGO"<<setw(INTERLINEADO)<<"MULTA"<<endl;
        for (int i=0;i<numInfracciones;i++) {
                reporte<<arrCodInfrac[i]<<
                        setw(INTERLINEADO)<<arrMultasInfrac[i]<<endl;
        }
}

void LecturaArchivoInfracCometidas(const char *NombArch,const char *NombPlacasReg,
        int *arrDni,int *arrMasMultaAntigua,double *arrTotalMultas,double *arrTotalPagadas,
        int *arrUltimaPendiente,double *arrTotalPendientes,int &numDni,
        int *arrCodInfrac,double *arrMultasInfrac,
        int numInfracciones) {
        //apertura de archivos:
        ifstream arch(NombArch,ios::in);
        if (not arch.is_open()) {
                cout << "ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        //apertura de archivo:
        ofstream reportePlac(NombPlacasReg,ios::out);
        if (not reportePlac.is_open()) {
                cout << "ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        //variables auxiliares:
        int dni,dd,fecha,placa,codInfrac,
                fechaPago,posDni;
        char car,letraPlaca;
        int posInfrac;
        numDni=0;
        while (true) {
                arch >> dd;
                if (arch.eof()) break;
                fecha=LeerFechaIncompleta(arch,dd);
                arch>>letraPlaca;
                placa=LeerPlaca(arch);
                arch>>dni>>codInfrac;
                if (arch.get()!='\n') {
                        arch>>car;
                        fechaPago=LeerFecha(arch);
                }
                else {
                        fechaPago=0;
                }
                ImprimirEnArchivo(reportePlac,dni,letraPlaca,placa);
                posInfrac=BusquedaBinariaInt(arrCodInfrac,codInfrac,numInfracciones);
                posDni=BusquedaBinariaInt(arrDni,dni,numDni);
                if (posDni==NO_ENCONTRADO) {
                        posDni=InsertarOrdenadoDNI(arrDni,numDni,dni,arrMasMultaAntigua,arrTotalMultas,
                                arrUltimaPendiente,arrTotalPagadas,arrTotalPendientes);
                }
                if (posInfrac!=NO_ENCONTRADO) {
                        EvaluarMultaAntigua(arrMasMultaAntigua[posDni],fecha);
                        arrTotalMultas[posDni]+=arrMultasInfrac[posInfrac];
                        if (fechaPago!=0) {
                                EvaluarUltimaPagada(arrUltimaPendiente[posDni],fechaPago);
                                arrTotalPagadas[posDni]+=arrMultasInfrac[posInfrac];
                        }
                        else {
                                arrTotalPendientes[posDni]+=arrMultasInfrac[posInfrac];
                        }
                }
        }
}


void ImprimirReporte(const char *NombArch,const char *NombPlacasReg,
                     int *arrDni,int *arrMasMultaAntigua,double *arrTotalMultas,double *arrTotalPagadas,
                     int *arrUltimaPendiente,double *arrTotalPendientes,int numDni) {
        //apertura de archivos:
        ifstream arch(NombPlacasReg,ios::in);
        if (not arch.is_open()) {
                cout << "ERROR EN LA APERTURA DEL ARCHIVO: "<<NombPlacasReg<<endl;
                exit(1);
        }
        //apertura de archivo:
        ofstream reporte(NombArch,ios::out);
        if (not reporte.is_open()) {
                cout << "ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
                exit(1);
        }
        double totalMultas=0,totalPagadas=0,totalPendientes=0;
        reporte<<fixed<<setprecision(2);
        ImprimirEncabezadoReporte(reporte);
        ImprimirDatos(arrDni, arrMasMultaAntigua, arrTotalMultas, arrTotalPagadas, arrUltimaPendiente, arrTotalPendientes,
                      numDni, arch, reporte, totalMultas, totalPagadas, totalPendientes);
        ImprimirTotales(reporte, totalMultas, totalPagadas, totalPendientes);
}

//funciones secundarias
int InsertarOrdenadoDNI(int *arrDni,int &numDni,int dni,int *arrMasMultaAntigua,double *arrTotalMultas,
                                int *arrUltimaPendiente,double *arrTotalPagadas,double *arrTotalPendientes) {
        int i=numDni-1;
        while (i>=0 and arrDni[i]>dni) {
                arrDni[i+1]=arrDni[i];
                arrMasMultaAntigua[i+1]=arrMasMultaAntigua[i];
                arrTotalMultas[i+1]=arrTotalMultas[i];
                arrUltimaPendiente[i+1]=arrUltimaPendiente[i];
                arrTotalPagadas[i+1]=arrTotalPagadas[i];
                arrTotalPendientes[i+1]=arrTotalPendientes[i];
                i--;
        }
        arrDni[i+1]=dni;
        arrMasMultaAntigua[i+1]=0;
        arrTotalMultas[i+1]=0;
        arrUltimaPendiente[i+1]=0;
        arrTotalPagadas[i+1]=0;
        arrTotalPendientes[i+1]=0;
        numDni++;
        return i+1;
}


void ImprimirTotales(ofstream &reporte, double totalMultas,
        double totalPagadas, double totalPendientes) {
        ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
        reporte<<"TOTALES:"<<setw(INTERLINEADO*7-18)<<totalMultas<<
                        setw(INTERLINEADO)<<totalPagadas<<
                        setw(INTERLINEADO)<<totalPendientes<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

void ImprimirDatos(int *arrDni, int *arrMasMultaAntigua, double *arrTotalMultas, double *arrTotalPagadas,
        int *arrUltimaPendiente, double *arrTotalPendientes, int numDni, ifstream &arch, ofstream &reporte,
        double &totalMultas, double &totalPagadas, double &totalPendientes) {
        for (int i=0;i<numDni;i++) {
                reporte<<setw(2)<<setfill('0')<<i+1<<')'<<setfill(' ');
                reporte<<setw(INTERLINEADO/2-3)<<' ';
                reporte<<arrDni[i]<<' ';
                BuscarImprimirPlacas(reporte,arch,arrDni[i]);
                ImprimirFecha(reporte,arrMasMultaAntigua[i]);
                if (arrUltimaPendiente[i]!=0) {
                        reporte<<setw(INTERLINEADO/2-1)<<' ';
                        ImprimirFecha(reporte,arrUltimaPendiente[i]);
                }
                else {
                        reporte<<setw(INTERLINEADO)<<"NO HAY REGISTRO";
                }
                reporte<<setw(INTERLINEADO)<<arrTotalMultas[i];
                reporte<<setw(INTERLINEADO)<<arrTotalPagadas[i];
                reporte<<setw(INTERLINEADO)<<arrTotalPendientes[i]<<endl;
                totalMultas+=arrTotalMultas[i];
                totalPagadas+=arrTotalPagadas[i];
                totalPendientes+=arrTotalPendientes[i];
        }
}

void ImprimirEncabezadoReporte(ofstream &reporte) {
        reporte<<setw((MAX_CAR+25)/2)<<"MINISTERIO DE TRANSPORTES"<<endl;
        reporte<<setw((MAX_CAR+23)/2)<<"LISTADO DE INFRACCIONES"<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
        reporte<<setw(INTERLINEADO*5-9)<<"MULTA MAS"<<
                        setw(INTERLINEADO+1)<<"ULTIMA MULTA"<<
                        setw(INTERLINEADO-1)<<"TOTAL EN"<<
                        setw(INTERLINEADO-2)<<"MULTAS"<<
                        setw(INTERLINEADO)<<"MULTAS"<<endl;
        reporte<<"No."<<setw(INTERLINEADO/2)<<"DNI"<<
                        setw(INTERLINEADO-6)<<"PLACAS"<<
                        setw(INTERLINEADO*3+2)<<"ANTIGUA"<<
                        setw(INTERLINEADO-1)<<"PAGADA"<<
                        setw(INTERLINEADO+2)<<"MULTAS"<<
                        setw(INTERLINEADO)<<"PAGADA"<<
                        setw(INTERLINEADO+2)<<"PENDIENTES"<<endl;
        ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

void ImprimirFecha(ofstream &reporte,int fecha) {
        int dd,mm,aa;
        aa=fecha/10000;
        fecha=fecha%10000;
        mm=fecha/100;
        fecha=fecha%100;
        dd=fecha;
        reporte<<setw(2)<<setfill('0')<<dd<<'/';
        reporte<<setw(2)<<setfill('0')<<mm<<'/';
        reporte<<setw(4)<<setfill(' ')<<aa;
}

void BuscarImprimirPlacas(ofstream &reporte,ifstream &arch,
        int arrDni) {
        arch.clear();
        arch.seekg(0,ios::beg);
        int dniComp;
        char placa[SIZE_PLACAS],listaPlacas[SIZE_PLACAS*12]{};
        while (true) {
                arch>>dniComp;
                if (arch.eof())break;
                arch>>placa;
                if (dniComp==arrDni) {
                       agregarPlaca(listaPlacas,placa);
                }
        }
        reporte<<setw(2)<<' ';
        reporte<<left<<setw(INTERLINEADO*3)<<listaPlacas<<right;
}

void agregarPlaca(char *listaPlacas,const char *placa) {
        int nPlacas,k=0;
        int i;
        nPlacas=ContarPlacas(listaPlacas);
        if (!CompararPlacaLista(listaPlacas,nPlacas,placa)) {
                if (nPlacas>0) {
                        listaPlacas[nPlacas*(SIZE_PLACAS)-1]='/';
                }
                k=nPlacas*SIZE_PLACAS;
             for (i=0;placa[i]!=0;i++) {
                     listaPlacas[k]=placa[i];
                     k++;
             }
                listaPlacas[k+1]=0;
        }
}

bool CompararPlacaLista(char *listaPlacas,int nPlacas,const char *placa) {
        char placa1[SIZE_PLACAS];
        while (nPlacas>0) {
                obtenerPlaca(listaPlacas,nPlacas,placa1);
                if (CompararPlacas(placa,placa1)==true)return true;
                nPlacas--;
        }
        return false;
}

bool CompararPlacas(const char *placa,const char *placa1) {
        for (int i=0;placa[i]!=0;i++) {
                if (placa1[i]!=placa[i])return false;
        }
        return true;
}

void obtenerPlaca(const char *listaPlacas,int n,char *placa1) {
        int nPlacas,pos,i;
        nPlacas=ContarPlacas(listaPlacas);
        if (!(n>nPlacas or n<1)) {
                pos=((n-1)*(SIZE_PLACAS));
                for (i=0;i<SIZE_PLACAS-1;i++) {
                        placa1[i]=listaPlacas[pos];
                        pos++;
                }
                placa1[i]=0;
        }
}

int ContarPlacas(const char *listaPlacas) {
        int i=0,k=1,numPlacas=0;
        char car;
        while (true) {
                if (listaPlacas[i]=='\0') break;
                i++;
                k++;
                if (k==SIZE_PLACAS-1) {
                        numPlacas++;
                        k=1;
                        if (listaPlacas[i]=='\0') break;
                        i++;
                }
        }
        return numPlacas;
}

void EvaluarUltimaPagada(int &arrUltimaPendiente,int fechaPago) {
        if (arrUltimaPendiente==0 or arrUltimaPendiente<fechaPago) {
                arrUltimaPendiente=fechaPago;
        }
}
void EvaluarMultaAntigua(int &arrMasMultaAntigua,int fecha) {
        if (arrMasMultaAntigua==0) {
                arrMasMultaAntigua=fecha;
        }
        else {
                if (arrMasMultaAntigua>fecha) {
                        arrMasMultaAntigua=fecha;
                }
        }
}

int BusquedaBinariaInt(int *arr,int aBuscar,
        int numDatos) {
        int limiteInf=0,limiteSup=numDatos-1,puntoMedio;
        while (1) {
                if (limiteInf>limiteSup)return NO_ENCONTRADO;
                puntoMedio=(limiteInf+limiteSup)/2;
                if (aBuscar==arr[puntoMedio])return puntoMedio;
                if (aBuscar>arr[puntoMedio])limiteInf=puntoMedio+1;
                else limiteSup=puntoMedio-1;
        }
}

int busquedaInt(int *arr,int numDatos,int aBuscar) {
        if (numDatos!=0) {
                for (int i=0;i<numDatos;i++) {
                        if (arr[i]==aBuscar) return i;
                }
        }
        return NO_ENCONTRADO;
}

void ImprimirEnArchivo(ofstream &reportePlac,
        int dni,char letraPlaca,int placa) {
        reportePlac<<dni<<' '<<letraPlaca;
        ImprimirPlaca(reportePlac,placa);
        reportePlac<<endl;
}
void ImprimirPlaca(ofstream &reportePlac,int placa) {
        reportePlac<<placa/1000<<'-'<<placa%1000;
}
int LeerFecha(ifstream &arch) {
        int mm,aa,dd;
        char car;
        arch >>dd>>car>>mm>>car>>aa;
        return ComprimirFecha(dd,mm,aa);
}
int LeerPlaca(ifstream &arch) {
        int p1,p2;
        char car;
        arch>>p1>>car>>p2;
        return p1*1000+p2;
}
int LeerFechaIncompleta(ifstream &arch,int dd) {
        int mm,aa;
        char car;
        arch>>car>>mm>>car>>aa;
        return ComprimirFecha(dd,mm,aa);
}

int ComprimirFecha(int dd,int mm,int aa) {
        return aa*10000+mm*100+dd;
}

void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto) {
        for(int i=0;i<size;i++) {
                reporte<<car;
        }
        if(salto) reporte<<endl;
}

void DescarteDeTexto(ifstream &arch,char delimitador) {
        arch>>ws;
        while (arch.get()!=delimitador);
}

void InsertarOrdenado(int cod,double multa,
        int *arrCodInfrac,double *arrMultasInfrac,int &numInfracciones) {
        int i=numInfracciones-1;
        while (i>=0 and arrCodInfrac[i]>cod) {
                arrCodInfrac[i+1]=arrCodInfrac[i];
                arrMultasInfrac[i+1]=arrMultasInfrac[i];
                i--;
        }
        arrCodInfrac[i+1]=cod;
        arrMultasInfrac[i+1]=multa;
        numInfracciones++;
}