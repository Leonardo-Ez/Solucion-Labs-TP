//
// Created by CompuCraft Lenovo i5 on 26/09/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define MAX_CAR 170
#define INTERLINEADO 20
#define NO_ENCONTRADO -1
//funciones principales
void LecturaMedicos(ifstream &archMedicos,int *codMedicos,
    double *tarifaMedicos,int &numMedicos) {
    int codigo;
    char car;
    double tarifa;
    numMedicos = 0;
    while (true) {
        //lectura de variables:
        archMedicos >> codigo;
        if (archMedicos.eof()) break;
        archMedicos >> car;
        //descarte del nombre del medico
        descartarTexto(archMedicos,'/');
        //descarte de especialidad del medico
        descartarTexto(archMedicos,' ');
        archMedicos >> tarifa;
        //asignar a los arreglos:
        codMedicos[numMedicos] = codigo;
        tarifaMedicos[numMedicos] = tarifa;
        numMedicos++;
    }
}

void LecturaMedicinas(ifstream &archMedicinas,
    int *codMedicinas,double *precioMedicinas,int &numMedicinas) {
    int codigo;
    double precio;
    numMedicinas = 0;
    while (true) {
        //lectura de variables:
        archMedicinas >> codigo;
        if (archMedicinas.eof()) break;
        //descarte del nombre de la medicina
        descartarTexto(archMedicinas,' ');
        archMedicinas >> precio;
        //asignar a las variables
        codMedicinas[numMedicinas] = codigo;
        precioMedicinas[numMedicinas] = precio;
        numMedicinas++;
    }
}
void TestMedicos(int *codMedicos,double *tarifaMedicos,int numMedicos) {
    ofstream reporte("ArchivosDeReporte/TestMedicos.txt",ios::out);
    if (not reporte.is_open()) {
        cerr << "ERROR EN LA APERTURA DEL ARCHIVO: "<<" ArchivosDeReporte/TestMedicos.txt"<< endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    reporte<<setw((MAX_CAR+41)/2)<<"TEST DE LA LECTURA DEL ARCHIVO DE MEDICOS"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw(INTERLINEADO*2)<<"CODIGO"<<setw(INTERLINEADO)<<"TARIFA"<<endl;
    for (int i=0;i<numMedicos;i++) {
        reporte<<setw(INTERLINEADO*2)<<codMedicos[i]<<
            setw(INTERLINEADO)<<tarifaMedicos[i]<<endl;
    }

}

void TestMedicinas(int *codMedicinas,double *precioMedicinas,
    int numMedicinas) {
    ofstream reporte("ArchivosDeReporte/TestMedicinas.txt",ios::out);
    if (not reporte.is_open()) {
        cerr << "ERROR EN LA APERTURA DEL ARCHIVO: "<<" ArchivosDeReporte/TestMedicinas.txt"<< endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    reporte<<setw((MAX_CAR+41)/2)<<"TEST DE LA LECTURA DEL ARCHIVO DE MEDICINAS"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw(INTERLINEADO*2)<<"CODIGO"<<setw(INTERLINEADO)<<"PRECIO"<<endl;
    for (int i=0;i<numMedicinas;i++) {
        reporte<<setw(INTERLINEADO*2)<<codMedicinas[i]<<
            setw(INTERLINEADO)<<precioMedicinas[i]<<endl;
    }

}


void CompletarDatos(ifstream &archCitas,int *codMedicos,double *tarifaMedicos,int numMedicos,int *pacientesConMedic,
    int *pacientesSinMedic,int *totalPacientes,double *ingresosCitas,double *ingresosPorMedicamentos,
    double *totalIngresado,int *codMedicinas,double *precioMedicinas,int numMedicinas,int *cantidadVendidas,
    double *ingresossinDcto,double *descuentosSeg,double *totalIngresadoMedici) {
    int dd,codigoMedico;
    double dcto,tiempoHoras,totalMedicinasPaciente,dctoCita;
    bool medicinas;
    while (true) {
        archCitas>>dd;
        if (archCitas.eof()) break;
        descartarFechaDNI(archCitas);
        archCitas>>dcto;
        tiempoHoras=LeerAsignarDuracion(archCitas);
        archCitas>>codigoMedico;
        ProcesarMedicinas(archCitas,medicinas,totalMedicinasPaciente,dcto,
            codMedicinas,precioMedicinas,numMedicinas,cantidadVendidas,
            ingresossinDcto,descuentosSeg,totalIngresadoMedici);
        int pos;
        pos=BusquedaInt(codMedicos,numMedicos,codigoMedico);
        if (pos!=NO_ENCONTRADO) {
            dctoCita=(100-dcto);
            ingresosCitas[pos]+=tiempoHoras*tarifaMedicos[pos]*dctoCita/100;
            ingresosPorMedicamentos[pos]+=totalMedicinasPaciente;
            totalIngresado[pos]=ingresosCitas[pos]+ingresosPorMedicamentos[pos];
            if (medicinas) {
                pacientesConMedic[pos]++;
            }
            else {
                pacientesSinMedic[pos]++;
            }
            totalPacientes[pos]=pacientesConMedic[pos]+pacientesSinMedic[pos];
        }

    }
}


void EmitiReporteIngresos(ofstream & reporte, int * codMedicos, double *tarifa_medicos, int num_medicos,
                          int * pacientes_con_medic, int * pacientes_sin_medic,int * total_pacientes, double * ingresos_citas,
                          double * ingresos_por_medicamentos, double * total_ingresado, int * cod_medicinas,
                          double * precio_medicinas,int num_medicinas, int * cantidad_vendidas,
                          double * ingresossin_dcto, double * descuentos_seg,
                          double * total_ingresado_medici,bool *eliminado) {
    reporte<<fixed<<setprecision(2);
    ImprimirMedicos(reporte, codMedicos, tarifa_medicos, num_medicos, pacientes_con_medic, pacientes_sin_medic,
                    total_pacientes, ingresos_citas, ingresos_por_medicamentos, total_ingresado,eliminado);
    reporte<<endl;
    reporte<<endl;
    ImprimirMedicinas(reporte, total_ingresado_medici, cod_medicinas, precio_medicinas, num_medicinas, cantidad_vendidas,
                      ingresossin_dcto, descuentos_seg);
}

void EliminarMedicos(int num_medicos,
    double * total_ingresado,bool *eliminado) {
    //recorrido para hallar el promedio
    double promedio;
    promedio=EncontrarPromedio(total_ingresado,num_medicos);
    for (int i=0;i<num_medicos;i++) {
        if (total_ingresado[i]<promedio) {
            //hacemos que el estado de eliminado del  medico pase a ser true
            eliminado[i]=true;
        }
    }
}


//funciones secundarias
double EncontrarPromedio(double *total_ingresado,int num_medicos) {
    double suma=0;
    for (int i=0;i<num_medicos;i++) {
        suma+=total_ingresado[i];
    }
    return suma/num_medicos;
}

void ImprimirMedicinas(ofstream &reporte, double *total_ingresado,
    int *cod_medicinas, double *precio_medicinas, int num_medicinas,
    int *cantidad_vendidas, double *ingresossin_dcto, double *descuentos_seg) {
    ImprimirEncabezadoMedicamentos(reporte);
    int cantidadVendidas=0;
    double sinDcto=0,dctoSeg=0,total=0;
    for (int i=0;i<num_medicinas;i++) {
        reporte<<setw(3)<<setfill('0')<<i+1<<setfill(' ');
        reporte<<setw(INTERLINEADO)<<cod_medicinas[i]
                <<setw(INTERLINEADO)<<precio_medicinas[i]
                <<setw(INTERLINEADO)<<cantidad_vendidas[i]
                <<setw(INTERLINEADO)<<ingresossin_dcto[i]
                <<setw(INTERLINEADO)<<descuentos_seg[i]
                <<setw(INTERLINEADO)<<total_ingresado[i]<<endl;
        cantidadVendidas+=cantidad_vendidas[i];
        sinDcto+=ingresossin_dcto[i];
        dctoSeg+=descuentos_seg[i];
        total+=total_ingresado[i];
    }
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    reporte<<"Totales: "<<setw(INTERLINEADO)<<cantidadVendidas
            <<setw(INTERLINEADO)<<sinDcto
            <<setw(INTERLINEADO)<<dctoSeg
            <<setw(INTERLINEADO)<<total<<endl;
}
void ImprimirEncabezadoMedicamentos(ofstream &reporte) {
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw((MAX_CAR+21)/2)<<"EMPRESA DE SALUD S.A."<<endl;
    reporte<<setw((MAX_CAR+31)/2)<<"REGISTRO DE INGRESOS POR MEDICAMENTO"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<"No."<<setw(INTERLINEADO)<<"Codigo del"<<
            setw(INTERLINEADO)<<"Precio"
            <<setw(INTERLINEADO)<<"Cantidad de unidades"
            <<setw(INTERLINEADO)<<"Ingresos sin"
            <<setw(INTERLINEADO)<<"Descuentos por"
            <<setw(INTERLINEADO)<<"Total"<<endl;
    reporte<<"   "<<setw(INTERLINEADO)<<"Medicamento"
            <<setw(INTERLINEADO*2)<<"vendidas"
            <<setw(INTERLINEADO)<<"descuento"
            <<setw(INTERLINEADO)<<"los seguros"
            <<setw(INTERLINEADO)<<"ingresado"<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
}
void ImprimirMedicos(ofstream &reporte, int *codMedicos,
    double *tarifa_medicos, int num_medicos, int *pacientes_con_medic,
    int *pacientes_sin_medic, int *total_pacientes,
    double *ingresos_citas, double *ingresos_por_medicamentos,
    double *total_ingresado,const bool *eliminado) {
    ImprimirEncabezadoMedicos(reporte);
    double totalIngCitas=0,totalMedicamentos=0,total=0;
    int sinMed=0,conMed=0,totalPac=0,j=0;
    for (int i=0;i<num_medicos;i++) {
        if (not eliminado[i]) {
            reporte<<setw(3)<<setfill('0')<<j+1<<setfill(' ');
            reporte<<setw(INTERLINEADO)<<codMedicos[i]
                    <<setw(INTERLINEADO)<<tarifa_medicos[i]
                    <<setw(INTERLINEADO)<<ingresos_citas[i]
                    <<setw(INTERLINEADO)<<ingresos_por_medicamentos[i]
                    <<setw(INTERLINEADO)<<total_ingresado[i]
                    <<setw(INTERLINEADO)<<pacientes_con_medic[i]
                    <<setw(INTERLINEADO)<<pacientes_sin_medic[i]
                    <<setw(INTERLINEADO)<<total_pacientes[i]<<endl;
            totalIngCitas+=ingresos_citas[i];
            totalMedicamentos+=ingresos_por_medicamentos[i];
            total+=total_ingresado[i];
            sinMed+=pacientes_sin_medic[i];
            conMed+=pacientes_con_medic[i];
            totalPac+=total_pacientes[i];
            j++;
        }
    }
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    reporte<<"Totales: "<<setw(INTERLINEADO*3 -6)<<totalIngCitas
            <<setw(INTERLINEADO)<<totalMedicamentos
            <<setw(INTERLINEADO)<<total
            <<setw(INTERLINEADO)<<sinMed
            <<setw(INTERLINEADO)<<conMed
            <<setw(INTERLINEADO)<<totalPac<<endl;
}
void ImprimirEncabezadoMedicos(ofstream &reporte) {
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw((MAX_CAR+21)/2)<<"EMPRESA DE SALUD S.A."<<endl;
    reporte<<setw((MAX_CAR+31)/2)<<"REGISTRO DE INGRESOS POR MEDICO"<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<"No."<<setw(INTERLINEADO)<<"Codigo del"<<
            setw(INTERLINEADO)<<"Tarifa"
            <<setw(INTERLINEADO)<<"Ingresos por"
            <<setw(INTERLINEADO)<<"Ingresos por"
            <<setw(INTERLINEADO)<<"Total"
            <<setw(INTERLINEADO)<<"Pacientes atendidos"
            <<setw(INTERLINEADO)<<"Pacientes atendidos"
            <<setw(INTERLINEADO)<<"Total de "<<endl;
    reporte<<"   "<<setw(INTERLINEADO)<<"Medico"
            <<setw(INTERLINEADO*2)<<"las citas"
            <<setw(INTERLINEADO)<<"medicamentos"
            <<setw(INTERLINEADO)<<"ingresado"
            <<setw(INTERLINEADO)<<"con medicinas"
            <<setw(INTERLINEADO)<<"sin medicinas"
            <<setw(INTERLINEADO)<<"pacientes "<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
}
void ProcesarMedicinas(ifstream &archCitas,bool &medicinas,double &totalMedicinasPaciente,
    double dcto,int *codMedicinas,double *precioMedicinas,int numMedicinas,
    int *cantidadVendidas,double *ingresossinDcto,double *descuentosSeg,
    double *totalIngresadoMedici) {
    int codigo,cantidad,i=0;
    double pagar,dctopagar;
    totalMedicinasPaciente=0;
    while (true) {
        if (archCitas.get()=='\n')break;
        archCitas>>codigo;
        archCitas>>cantidad;
        int pos;
        pos=BusquedaInt(codMedicinas,numMedicinas,codigo);
        if (pos!=NO_ENCONTRADO) {
            pagar=(precioMedicinas[pos]*cantidad);
            dctopagar=(pagar*(dcto/200));
            totalMedicinasPaciente+=pagar;
            cantidadVendidas[pos]+=cantidad;
            ingresossinDcto[pos]+=pagar;
            descuentosSeg[pos]+=dctopagar;
            totalIngresadoMedici[pos]+=pagar-dctopagar;
        }
        i++;
    }
    if (i==0)medicinas=false;
    else medicinas=true;
}

int BusquedaInt(int *arrBusqueda,int size,int aEncontrar) {
    for (int i=0;i<size;i++) {
        if (arrBusqueda[i]==aEncontrar) return i;
    }
    return NO_ENCONTRADO;
}

double LeerAsignarDuracion(ifstream &archCitas) {
    int hora1,hora2;
    hora1=LeerHora(archCitas);
    hora2=LeerHora(archCitas);
    return (double)(hora2-hora1)/3600;
}

int LeerHora(ifstream &archCitas) {
    int hh,mm,ss;
    char car;
    archCitas>>hh>>car>>mm>>car>>ss;
    return hh*3600+mm*60+ss;
}

void descartarFechaDNI(ifstream &archCitas) {
    int num;
    char car;
    archCitas>>car>>num>>car>>num>>num;
}

void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto) {
    for (int i=0;i<size;i++) {
        reporte<<car;
    }
    if (salto) reporte<<endl;
}

void descartarTexto(ifstream &arch,char limite) {
    arch>>ws;
    while (arch.get()!=limite);
}