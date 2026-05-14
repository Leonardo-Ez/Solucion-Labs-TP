//
// Created by CompuCraft Lenovo i5 on 13/09/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 150
#define INTERLINEADO 20
#define NO_ENCONTRADO -1

//funciones principales:
void  ImprimirEncabezado(ofstream &reporte) {
    reporte<<setw((MAX_CAR+24)/2) <<"MINISTERIO DE TRANSPORTE"<<endl;
    reporte<<setw((MAX_CAR+32)/2) <<"MULTAS IMPUESTAS A LAS COMAPNIAS"<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);

}




void ProcesarCompanias(ofstream &reporte,ifstream &archCometidas,ifstream &archInfrac,int &n_faltasLeves,
                       int &n_faltasGraves,int &n_faltasMuyGraves,double &montoLeves,double &montoGraves,
                       double &montoMuyGraves,int &dni_Mayor,int &dni_Menor,double &pago_mayor,double &pago_menor) {
    int DNI_rep,i=1,placa,fechaCometida,cod_infrac;
    int N_leves,N_graves,N_muyGraves;
    char tipoPlaca,tipo_infrac;
    double multa_leves,multa_graves,multa_muyGraves,total=0;
    while (true) {
        archCometidas>>DNI_rep;
        if (archCometidas.eof())break;

        Inicializarvariables(N_leves, N_graves, N_muyGraves, multa_leves, multa_graves, multa_muyGraves);

        ImprimirEncabezadoCompania(reporte, archCometidas, DNI_rep, i);

        ImprimirVehiculosInfraccionados(reporte,archCometidas,archInfrac,
        placa,fechaCometida,cod_infrac,tipoPlaca,tipo_infrac,total,N_leves,N_graves,
        N_muyGraves,multa_leves,multa_graves,multa_muyGraves);

        ProcesarMayorMenor(dni_Mayor,dni_Menor,pago_mayor,pago_menor,total,DNI_rep);

        ImprimirNvecesCar(reporte,'=',MAX_CAR,true);

        ImprimirResumenCompania(reporte,N_leves,N_graves,N_muyGraves,multa_leves,
            multa_graves,multa_muyGraves);
        n_faltasLeves+=N_leves;
        n_faltasGraves+=N_graves;
        n_faltasMuyGraves+=N_muyGraves;
        montoLeves+=multa_leves;
        montoGraves+=multa_graves;
        montoMuyGraves+=multa_muyGraves;
        i++;
    }

}
/*
*ImprimirVehiculosInfraccionados(reporte,archCometidas,archInfrac,
        placa,fechaCometida,cod_infrac,tipoPlaca,tipo_infrac,total,N_leves,N_graves,
        N_muyGraves,multa_leves,multa_graves,multa_muyGraves)
 *
 */


void ImprimirResumen(ofstream &reporte,int n_faltasLeves,int n_faltasGraves,int n_faltasMuyGraves,double montoLeves,double montoGraves,
                     double montoMuyGraves,int dni_Mayor,int dni_Menor,double pago_mayor,
                     double pago_menor,double montoTotal) {
    imprimirRecaudadoTotal(reporte, n_faltasLeves, n_faltasGraves, n_faltasMuyGraves, montoLeves, montoGraves,
                           montoMuyGraves, montoTotal);
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);
    ImprimirMayorMenorResumen(reporte, dni_Mayor, dni_Menor, pago_mayor, pago_menor);
}


//funciones secundarias:

void Inicializarvariables(int &N_leves, int &N_graves, int &N_muyGraves,
    double &multa_leves, double &multa_graves, double &multa_muyGraves) {
    //inicializamos variables:
    N_leves=0;
    N_graves=0;
    N_muyGraves=0;
    multa_leves=0;
    multa_graves=0;
    multa_muyGraves=0;
}

void ImprimirMayorMenorResumen(ofstream &reporte, int dni_Mayor,
    int dni_Menor, double pago_mayor, double pago_menor) {
    ImprimirNvecesCar(reporte,'/',INTERLINEADO*3,true);
    reporte<<left<<setw(INTERLINEADO*2)<<"//COMPANIA CON MAYOR PAGO POR INFRACCIONES:"<<
            right<<setw(INTERLINEADO-2)<<"//"<<endl;
    reporte<<setw(INTERLINEADO)<<left<<"//DNI:"<<right
            <<setw(INTERLINEADO)<<dni_Mayor<<setw(INTERLINEADO)<<"//"<<endl;
    reporte<<setw(INTERLINEADO)<<left<<"//TOTAL PAGADO:"<<right
            <<setw(INTERLINEADO)<<pago_mayor<<setw(INTERLINEADO)<<"//"<<endl;
    ImprimirNvecesCar(reporte,'/',INTERLINEADO*3,true);
    reporte<<left<<setw(INTERLINEADO*2)<<"//COMPANIA CON MENOR PAGO POR INFRACCIONES:"<<
            right<<setw(INTERLINEADO-2)<<"//"<<endl;
    reporte<<setw(INTERLINEADO)<<left<<"//DNI:"<<right
            <<setw(INTERLINEADO)<<dni_Menor<<setw(INTERLINEADO)<<"//"<<endl;
    reporte<<setw(INTERLINEADO)<<left<<"//TOTAL PAGADO:"<<right
            <<setw(INTERLINEADO)<<pago_menor<<setw(INTERLINEADO)<<"//"<<endl;
    ImprimirNvecesCar(reporte,'/',INTERLINEADO*3,true);
}

void imprimirRecaudadoTotal(ofstream &reporte, int n_faltasLeves, int n_faltasGraves,
    int n_faltasMuyGraves, double montoLeves, double montoGraves,
    double montoMuyGraves, double montoTotal) {
    reporte<<"TOTAL RECAUDADO POR INFRACCIONES"<<endl;
    reporte<<setw(INTERLINEADO*2+15)<<"CANTIDAD"<<setw(INTERLINEADO)
            <<"MONTO PAGADO"<<endl;
    reporte<<left<<setw(INTERLINEADO+10)<<"TOTAL DE FALTAS LEVES:"<<right<<
            setw(INTERLINEADO)<<n_faltasLeves<<setw(INTERLINEADO)<<montoLeves<<endl;

    reporte<<left<<setw(INTERLINEADO+10)<<"TOTAL DE FALTAS GRAVES:"<<right<<
            setw(INTERLINEADO)<<n_faltasGraves<<setw(INTERLINEADO)<<montoGraves<<endl;

    reporte<<left<<setw(INTERLINEADO+10)<<"TOTAL DE FALTAS MUY GRAVES:"<<right<<
            setw(INTERLINEADO)<<n_faltasMuyGraves<<setw(INTERLINEADO)<<montoMuyGraves<<endl;

    reporte<<"TOTAL: "<<setw(INTERLINEADO)<<montoTotal<<endl;
    reporte<<endl;
}

void ProcesarMayorMenor(int &dni_Mayor,int &dni_Menor,double &pago_mayor,
    double &pago_menor,double total,int DNI_rep) {
    if (total>pago_mayor) {
        pago_mayor=total;
        dni_Mayor=DNI_rep;
    }

    if (total<pago_menor) {
            pago_menor=total;
            dni_Menor=DNI_rep;
    }

}

void ImprimirResumenCompania(ofstream &reporte,int N_leves,int N_graves,int N_muyGraves,
    double multa_leves,double multa_graves,double multa_muyGraves) {
    double pagoTotal;
    reporte<<setw(INTERLINEADO*2)<<"CANTIDAD"<<setw(INTERLINEADO)<<"MONTO PAGADO"<<endl;
    reporte<<left<<setw(INTERLINEADO)<<"FALTAS LEVES:"<<right<<
        setw(INTERLINEADO)<<N_leves
        <<setw(INTERLINEADO)<<multa_leves<<endl;
    reporte<<left<<setw(INTERLINEADO)<<"FALTAS GRAVES:"<<right<<
        setw(INTERLINEADO)<<N_graves
        <<setw(INTERLINEADO)<<multa_graves<<endl;
    reporte<<left<<setw(INTERLINEADO)<<"FALTAS MUY GRAVES:"<<right<<
        setw(INTERLINEADO)<<N_muyGraves
        <<setw(INTERLINEADO)<<multa_muyGraves<<endl;
    ImprimirNvecesCar(reporte,'-',INTERLINEADO*3,true);
    pagoTotal=multa_graves+multa_leves+multa_muyGraves;
    reporte<<"PAGO TOTAL: "<<setw(INTERLINEADO*2)<<pagoTotal<<endl;
    ImprimirNvecesCar(reporte,'=',MAX_CAR,true);

}

void ProcesarCantidadFaltas(char tipo_infrac,int &N_leves,int &N_graves,int &N_muyGraves,
    double multa,double &multa_leves,double &multa_graves,double &multa_muyGraves) {

    if (tipo_infrac=='G') {
        N_graves++;
        multa_graves+=multa;
    }
    else {
        if (tipo_infrac=='L') {
            N_leves++;
            multa_leves+=multa;
        }
        else {
            if (tipo_infrac=='M') {
                N_muyGraves++;
                multa_muyGraves+=multa;
            }
        }
    }
}

/*
*,int &N_leves,int &N_graves,int &N_muyGraves,
    double multa,double &multa_leves,double &multa_graves,double &multa_muyGraves
 *
 */


void ImprimirVehiculosInfraccionados(ofstream &reporte,ifstream &archCometidas,ifstream &archInfrac,
        int &placa, int &fechaCometida,int &cod_infrac,char &tipoPlaca,char &tipo_infrac,double &total,int &N_leves,int &N_graves,int &N_muyGraves,
        double &multa_leves,double &multa_graves,double &multa_muyGraves) {
    int placa1,placa2;
    char car;
    double multa;
    while (true) {
        archCometidas>>tipoPlaca;
        archCometidas>>placa1>>car>>placa2;
        placa=placa1*1000+placa2;
        fechaCometida=LeerFecha(archCometidas);
        archCometidas>>cod_infrac;
        ImprimirDatos(reporte,placa,tipoPlaca,fechaCometida,cod_infrac);
        multa=buscarImprimirInfraccion(reporte,archInfrac,cod_infrac,tipo_infrac);
        ProcesarCantidadFaltas(tipo_infrac,N_leves,N_graves,N_muyGraves,multa,multa_leves,
            multa_graves,multa_muyGraves);
        total+=multa;
        if (archCometidas.get()=='\n') break;
    }

}
void ImprimirDatos(ofstream &reporte,int placa,int tipoPlaca,
    int fechaCometida,int cod_infrac) {

    reporte<<" -  "<<placa<<tipoPlaca;
    procesarTamano(reporte,tipoPlaca);
    reporte<<setw(INTERLINEADO-9)<<" ";
    ImprimirFecha(reporte,fechaCometida);
    reporte<<setw(INTERLINEADO-5)<<cod_infrac;


}

void ImprimirFecha(ofstream &reporte,int fechaCometida) {
    int dd,mm,aa;
    aa=fechaCometida/10000;
    fechaCometida=fechaCometida%10000;
    mm=fechaCometida/100;
    fechaCometida=fechaCometida%100;
    dd=fechaCometida;
    reporte<<setw(2)<<setfill('0')<<dd<<'/';
    reporte<<setw(2)<<setfill('0')<<mm<<'/';
    reporte<<aa<<setfill(' ');
}

void procesarTamano(ofstream &reporte ,char tipoPlaca) {
    if (tipoPlaca=='P') {
        reporte<<setw(INTERLINEADO-6)<<"PEQUENO";
    }
    else {
        if (tipoPlaca=='M') {
            reporte<<setw(INTERLINEADO-6)<<"MEDIANO";
        }
        else {
            if (tipoPlaca=='G') {
                reporte<<setw(INTERLINEADO-6)<<"GRANDE";
            }
        }
    }
}


double buscarImprimirInfraccion(ofstream &reporte,ifstream &archInfrac,
    int cod_infrac,char &tipo_infrac) {
    int codigo;
    double multa;
    archInfrac.clear();
    archInfrac.seekg(0,ios::beg);
    while (true) {
        archInfrac>>tipo_infrac>>codigo;
        if (archInfrac.eof())return NO_ENCONTRADO;
        if (codigo==cod_infrac) {
            imprimirGravedad(reporte,tipo_infrac);
            archInfrac>>multa;
            reporte<<setw(INTERLINEADO+2)<<multa;
            reporte<<setw(INTERLINEADO-10)<<" ";
            LeerImprimirNombre(reporte,archInfrac,160,'\n');
            reporte<<endl;
            break;
        }
        else {
            //descarte de linea
            while (archInfrac.get()!='\n');
        }
    }
    return multa;
}

void imprimirGravedad(ofstream &reporte,char tipo) {
    if (tipo=='G') {
        reporte<<setw(INTERLINEADO+1)<<"GRAVE";
    }
    else {
        if (tipo=='L') {
            reporte<<setw(INTERLINEADO+1)<<"LEVE";
        }
        else {
            if (tipo=='M') {
                reporte<<setw(INTERLINEADO+1)<<"MUY GRAVE";
            }
        }
    }
}

int LeerFecha(ifstream &archCometidas) {
    int dd,mm,aa;
    char car;
    archCometidas>>dd>>car>>mm>>car>>aa;
    return comprimirFecha(dd,mm,aa);
}

int comprimirFecha(int dd,int mm,int aa) {
    return aa*10000+mm*100+dd;
}
void ImprimirEncabezadoCompania(ofstream &reporte, ifstream &archCometidas, int DNI_rep, int i) {
    reporte<<"COMPANIA No."<<setw(4)<<i<<endl;
    reporte<<"REPRESENTANTE LEGALL: ";
    LeerImprimirNombre(reporte,archCometidas,60,' ');
    reporte<<"DNI: "<<setw(14)<<DNI_rep<<endl;
    ImprimirNvecesCar(reporte,'-',MAX_CAR,true);
    reporte<<"VEHICULOS INFRACCIONADOS:"<<endl;
    reporte<<"PLACA";
    reporte<<setw(INTERLINEADO)<<"TIPO";
    reporte<<setw(INTERLINEADO)<<"FECHA";
    reporte<<setw(INTERLINEADO)<<"INFRACCION";
    reporte<<setw(INTERLINEADO)<<"GRAVEDAD";
    reporte<<setw(INTERLINEADO)<<"MULTA";
    reporte<<setw(INTERLINEADO)<<"DESCRIPTION"<<endl;
}

void LeerImprimirNombre(ofstream &reporte,ifstream &archCometidas,
    int espacios,char delimitador) {
    int i=0,imprimir;
    char car;
    archCometidas>>ws;
    while (true) {
        archCometidas.get(car);
        if (car==delimitador) break;
        if ((not (car>='A' and car<='Z')) and
            (not (car>='a' and car<='z'))) car=' ';
        reporte.put(car);
        car='2';
        i++;
    }
    imprimir=espacios-i;
    for (int j=0; j<imprimir; j++) {
        reporte.put(' ');
    }
}

void ImprimirNvecesCar(ofstream &reporte,char car,int size,bool salto) {
    for(int i=0;i<=size;i++) {
        reporte<< car;
    }
    if (salto) reporte<<endl;
}
