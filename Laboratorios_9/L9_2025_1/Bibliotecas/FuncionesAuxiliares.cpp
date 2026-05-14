//
// Created by CompuCraft Lenovo i5 on 15/11/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include <cstring>
#include "FuncionesAuxiliares.h"
#include "EmpresasRegistradas.h"
#include "InfraccionCometida.h"
#include "TablaDeInfracciones.h"
#define MAX_TEXTO 200
#define MAX_PLACA 9
#define MAX_CAR 258
#define INTERLINEADO 20
#define NO_ENCONTRADO -1
//funciones Principales:
void LeerDatosDelArchivoInfracciones(const char*NombArch,
       struct TablaDeInfracciones *arrTablaDeInfracciones,
       int &numInfracciones) {
       //apertura del archivo:
       ifstream arch(NombArch,ios::in);
       if (!arch.is_open()) {
              cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
              exit(1);
       }
       //variables auxiliares de lectura:
       char *ptrCodigo,*ptrDescripcion;
       double multa;
       numInfracciones=0;
       while (true) {
              ptrCodigo=LeerCadenaExacta(arch,',');
              if (arch.eof()) break;
              arch>>multa;
              arch.get();
              ptrDescripcion=LeerCadenaExacta(arch,'\n');
              //asignar al arreglo:
              arrTablaDeInfracciones[numInfracciones].codigo=ptrCodigo;
              arrTablaDeInfracciones[numInfracciones].descripcion=ptrDescripcion;
              arrTablaDeInfracciones[numInfracciones].multa=multa;
              numInfracciones++;
       }
}

void LeerDatosArchivoEmpresasRegistradas(const char *NombArch,
       struct EmpresasRegistradas *arrEmpresasRegistradas,
       int &numEmpresas) {
       ifstream arch(NombArch,ios::in);
       if (!arch.is_open()) {
              cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
              exit(1);
       }
       //variables axiliares:
       int codigo;
       char *ptrNombre,*ptrDistrito;
       numEmpresas=0;
       //lectura:
       while (true) {
              arch>>codigo;
              if (arch.eof()) break;
              arch.get();
              ptrNombre=LeerCadenaExacta(arch,',');
              ConvertirMayusculas(ptrNombre);
              ptrDistrito=LeerCadenaExacta(arch,'\n');
              ConvertirMayusculas(ptrDistrito);
              //asginar a los arreglos:
              arrEmpresasRegistradas[numEmpresas].dni=codigo;
              arrEmpresasRegistradas[numEmpresas].nombre=ptrNombre;
              arrEmpresasRegistradas[numEmpresas].distrito=ptrDistrito;
              numEmpresas++;
       }
}

void LeerDatosArchivoPlacas(const char *NombArch,
       struct EmpresasRegistradas *arrEmpresasRegistradas,
       int numEmpresas) {
       //apertura de archivos:
       ifstream arch(NombArch,ios::in);
       if (!arch.is_open()) {
              cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
              exit(1);
       }
       //variables auxiliares
       int dniComp,posEmpresa;
       char *ptrPlaca;
       while (true) {
              arch>>dniComp;
              if (arch.eof()) break;
              arch.get();
              ptrPlaca=LeerCadenaExacta(arch,'\n');
              posEmpresa=BusquedaEmpresa(arrEmpresasRegistradas,numEmpresas,dniComp);
              if (posEmpresa!=NO_ENCONTRADO) {
                     if (arrEmpresasRegistradas[posEmpresa].numPlacas==0) {
                            arrEmpresasRegistradas[posEmpresa].placas=new char[10*MAX_PLACA];
                            strcpy(arrEmpresasRegistradas[posEmpresa].placas,ptrPlaca);
                            arrEmpresasRegistradas[posEmpresa].numPlacas++;
                     }
                     else {
                            strcat(arrEmpresasRegistradas[posEmpresa].placas,"/");
                            strcat(arrEmpresasRegistradas[posEmpresa].placas,ptrPlaca);
                            arrEmpresasRegistradas[posEmpresa].numPlacas++;
                     }
              }
       }
}

void LeerDatosArchivoInfracciones(const char*NombArch,
       struct TablaDeInfracciones *arrTablaDeInfracciones, int numInfracciones,
       struct EmpresasRegistradas *arrEmpresasRegistradas,int numEmpresas) {
       //apertura de archivos:
       ifstream arch(NombArch,ios::in);
       if (!arch.is_open()) {
              cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
              exit(1);
       }
       //variables auxiliares:
       struct Fecha fechaDePago;
       struct Fecha fechaInfraccion;
       struct InfracionCometida infraccionCometida;
       int posInfraccion,posEmpresa,pos;
       char *ptrPlaca,*ptrCodigo,pagado;
       InicializarInfracciones(arrEmpresasRegistradas,numEmpresas);
       while (true) {
              fechaInfraccion=LeerStructFecha(arch);
              if (arch.eof()) break;
              arch.get();
              ptrPlaca=LeerCadenaExacta(arch,',');
              ptrCodigo=LeerCadenaExacta(arch,',');
              arch.get(pagado);
              if (pagado=='P') {
                     arch.get();
                     fechaDePago=LeerStructFecha(arch);
              }
              posInfraccion=BuscarInfraccion(arrTablaDeInfracciones,numInfracciones,ptrCodigo);
              posEmpresa=BusquedaPlacaEmpresa(arrEmpresasRegistradas,numEmpresas,ptrPlaca);
              if (posInfraccion!=NO_ENCONTRADO and posEmpresa!=NO_ENCONTRADO) {
                     pos=arrEmpresasRegistradas[posEmpresa].cantidadDeInfracciones;
                     infraccionCometida.fechaDePago=fechaDePago;
                     CopiarInfraccion(infraccionCometida.descripcion,
                            arrTablaDeInfracciones[posInfraccion].descripcion);
                     infraccionCometida.codigoDeLaInfraccion=ptrCodigo;
                     infraccionCometida.fechaDeInfraccion=fechaInfraccion;
                     infraccionCometida.placa=ptrPlaca;
                     infraccionCometida.multa=arrTablaDeInfracciones[posInfraccion].multa;
                     infraccionCometida.multaPagada=false;
                     if (pagado=='P') {
                            infraccionCometida.multaPagada=true;
                     }
                     arrEmpresasRegistradas[posEmpresa].infraccion[pos]=infraccionCometida;
                     arrEmpresasRegistradas[posEmpresa].cantidadDeInfracciones++;
              }
       }
}
void CalcularTotales(struct EmpresasRegistradas *arrEmpresasRegistradas,int numEmpresas) {
       for (int i=0;i<numEmpresas;i++) {
              for (int j=0;j<arrEmpresasRegistradas[i].cantidadDeInfracciones;j++) {
                     if (arrEmpresasRegistradas[i].infraccion[j].multaPagada) {
                            arrEmpresasRegistradas[i].totalPagado+=
                            arrEmpresasRegistradas[i].infraccion[j].multa;
                     }
                     else {
                            arrEmpresasRegistradas[i].totalAdeudado+=
                            arrEmpresasRegistradas[i].infraccion[j].multa;
                     }
              }
       }
}

void OrdenarArregloDeEmpresas(struct EmpresasRegistradas *arrEmpresasRegistradas,int numEmpresas) {
       for(int i=0;i<numEmpresas-1;i++) {
              for(int j=i+1;j<numEmpresas;j++) {
                     if (strcmp(arrEmpresasRegistradas[i].distrito,arrEmpresasRegistradas[j].distrito)>0) {
                            IntercambiarEmpres(arrEmpresasRegistradas[i],arrEmpresasRegistradas[j]);
                     }
              }
       }
       //Ordenar Pagados:
       for(int i=0;i<numEmpresas;i++) {
              for(int j=0;j<arrEmpresasRegistradas[i].cantidadDeInfracciones-1;j++) {
                     for(int k=j+1;k<arrEmpresasRegistradas[i].cantidadDeInfracciones;k++) {
                            if (arrEmpresasRegistradas[i].infraccion[k].multaPagada) {
                                   IntercambiarInfraccion(arrEmpresasRegistradas[i].infraccion[j],
                                          arrEmpresasRegistradas[i].infraccion[k]);
                            }
                     }
              }
       }

}

void IntercambiarInfraccion(struct InfracionCometida &infraccion1,
                                          struct InfracionCometida &infraccion2) {
       struct InfracionCometida aux;
       aux=infraccion1;
       infraccion1=infraccion2;
       infraccion2=aux;
}

void ImprimirReporte(const char *NombArch,
       struct EmpresasRegistradas *arrEmpresasRegistradas,
       int numEmpresas) {
       //apertura de archivo:
       ofstream reporte(NombArch,ios::out);
       if (!reporte.is_open()) {
              cout<<"ERROR EN LA APERTURA DEL ARCHIVO: "<<NombArch<<endl;
              exit(1);
       }
       reporte<<fixed<<setprecision(2);
       ImprirEncabezado(reporte);
       for(int i=0;i<numEmpresas;i++) {
              ImprimirEncabezadoEmpresa(reporte,i,arrEmpresasRegistradas[i]);
              ImprimirNvecesCar(reporte,'=',MAX_CAR);
              ImprimirMultas(reporte,arrEmpresasRegistradas[i],true);
              ImprimirNvecesCar(reporte,'=',MAX_CAR);
              ImprimirMultas(reporte,arrEmpresasRegistradas[i],false);
              ImprimirNvecesCar(reporte,'=',MAX_CAR);
       }
}
//funciones Secundarias:

void CopiarInfraccion(char *&Copiadescripcion,char *Origendescripcion) {
       Copiadescripcion=new char[strlen(Origendescripcion)+1];
       strcpy(Copiadescripcion,Origendescripcion);
}

void ImprimirMultas(ofstream &reporte,
       struct EmpresasRegistradas Empresa,bool pagado) {
       ImprimirEncabezadoMultas(reporte,pagado);
       ImprimirNvecesCar(reporte,'-',MAX_CAR);
       int numDato=0;
       for (int i=0;i<Empresa.cantidadDeInfracciones;i++) {
              if (pagado==Empresa.infraccion[i].multaPagada) {
                     reporte<<setw(3)<<' ';
                    reporte<<setfill('0')<<setw(2)<<numDato+1<<')'<<setfill(' ');
                     reporte<<setw(INTERLINEADO/10)<<' ';
                     ImprimirFecha(reporte,Empresa.infraccion[i].fechaDeInfraccion);
                     reporte<<setw(INTERLINEADO/2-5)<<' ';
                     reporte<<setw(INTERLINEADO/10)<<Empresa.infraccion[i].placa;
                     reporte<<setw(INTERLINEADO-5)<<Empresa.infraccion[i].codigoDeLaInfraccion;
                     reporte<<setw(INTERLINEADO-8)<<' ';
                     reporte<<left<<setw(INTERLINEADO*8)<<Empresa.infraccion[i].descripcion<<right;
                     reporte<<setw(INTERLINEADO-5)<<Empresa.infraccion[i].multa;
                     if (pagado) {
                            reporte<<setw(INTERLINEADO/2)<<' ';
                            ImprimirFecha(reporte,Empresa.infraccion[i].fechaDePago);
                     }
                     reporte<<endl;
                     numDato++;
              }
       }
       ImprimirNvecesCar(reporte,'-',MAX_CAR);
       reporte<<"TOTAL ";
       if (pagado) {
              reporte<<"PAGADO:";
              reporte<<setw(INTERLINEADO)<<Empresa.totalPagado<<endl;
       }
       else {
              reporte<<"ADEUDADO:";
              reporte<<setw(INTERLINEADO)<<Empresa.totalAdeudado<<endl;
       }
}

void ImprimirFecha(ofstream &reporte,struct Fecha fecha) {
       reporte<<setw(2)<<setfill('0')<<fecha.dd<<'/';
       reporte<<setw(2)<<setfill('0')<<fecha.mm<<'/';
       reporte<<setw(4)<<setfill(' ')<<fecha.aa;
}

void ImprimirEncabezadoMultas(ofstream &reporte,
       bool pagado) {
       reporte<<"MULTAS ";
       if (pagado) {
              reporte<<"PAGADAS:"<<endl;
       }
       else {
              reporte<<"ADEUDADAS"<<endl;
       }
       reporte<<setw(INTERLINEADO-5)<<"FECHA"<<
              setw(INTERLINEADO-5)<<"PLACA"<<
              setw(INTERLINEADO+4)<<"CODIGO DE INFRACCION"<<
              setw(INTERLINEADO-5)<<"DESCRIPCION"<<
              setw(INTERLINEADO*8+3)<<"MULTA";
       if (pagado) {
              reporte<<setw(INTERLINEADO+4)<<"FECHA DE PAGO";
       }
       reporte<<endl;

}

void ImprimirEncabezadoEmpresa(ofstream &reporte,int i,
       struct EmpresasRegistradas Empresa) {
       //imprimir Numero:
       reporte<<setw(2)<<setfill('0')<<i+1<<')'<<setfill(' ');
       //ImprimirDatos:
       reporte<<setw(INTERLINEADO/2-4)<<"DNI: "<<Empresa.dni;
       reporte<<setw(INTERLINEADO)<<"NOMBRE: "<<
              left<<setw(INTERLINEADO*2)<<Empresa.nombre;
       reporte<<"DISTRITO: "<<
              left<<setw(INTERLINEADO+10)<<Empresa.distrito;
       reporte<<"PLACAS: "<<
              Empresa.placas<<right<<endl;
}

void ImprirEncabezado(ofstream &reporte) {
       reporte<<setw((MAX_CAR+25)/2)<<"MINISTERIO DE TRANSPORTES"<<endl;
       reporte<<setw((MAX_CAR+35)/2)<<"LISTADO DE INFRACCIONES POR EMPRESA"<<endl;
       ImprimirNvecesCar(reporte,'=',MAX_CAR);
}

void ImprimirNvecesCar(ofstream &reporte,char car,int size) {
       for(int i=0;i<size;i++) {
              reporte<<car;
       }
       reporte<<endl;
}

void IntercambiarEmpres(struct EmpresasRegistradas &Empresa1,struct EmpresasRegistradas &Empresa2) {
       struct EmpresasRegistradas aux;
       aux=Empresa1;
       Empresa1=Empresa2;
       Empresa2=aux;
}

void InicializarInfracciones(struct EmpresasRegistradas *arrEmpresasRegistradas,
       int numEmpresas) {
       for (int i = 0; i < numEmpresas; i++) {
              arrEmpresasRegistradas[i].infraccion=new struct InfracionCometida[40]{};
       }
}

struct Fecha LeerStructFecha(ifstream &arch) {
       struct Fecha fecha{};
       int dd,mm,aa;
       char car;
       arch>>dd>>car>>mm>>car>>aa;
       if (arch.eof())return fecha;
       fecha.fecha=aa*10000+mm*100+dd;
       fecha.dd=dd;
       fecha.aa=aa;
       fecha.mm=mm;
       return fecha;
}

int BusquedaPlacaEmpresa(struct EmpresasRegistradas *arrEmpresasRegistradas,
       int numEmpresas,char *ptrPlaca) {
       bool Encontrado;
       for (int i=0;i<numEmpresas;i++) {
              Encontrado=BuscarPlaca(ptrPlaca,arrEmpresasRegistradas[i].placas);
              if (Encontrado) return i;
       }
       return NO_ENCONTRADO;
}

bool BuscarPlaca(char *ptrPlaca,char *placas) {
       return strstr(placas, ptrPlaca) != nullptr;
}
int BuscarInfraccion(struct TablaDeInfracciones *arrTablaDeInfracciones,
       int numInfracciones,char *ptrCodigo) {
       for (int i=0;i<numInfracciones;i++) {
              if (strcmp(arrTablaDeInfracciones[i].codigo,ptrCodigo)==0) return i;
       }
       return NO_ENCONTRADO;
}

int LeerFecha(ifstream &arch,int fecha) {
       int dd,mm,aa;
       char car;
       arch>>dd>>car>>mm>>car>>aa;
       return aa*10000+mm*100+dd;
}

int LeerFechaIncompleta(ifstream &arch,int dd) {
       int mm,aa;
       char car;
       arch>>car>>mm>>car>>aa;
       return aa*10000+mm*100+dd;
}

int BusquedaEmpresa(struct EmpresasRegistradas *arrEmpresasRegistradas,
       int numEmpresas,int dniComp) {
       for (int i=0;i<numEmpresas;i++) {
              if (arrEmpresasRegistradas[i].dni==dniComp) return i;
       }
       return NO_ENCONTRADO;
}

void ConvertirMayusculas(char *ptrNombre) {
       for (int i=0;ptrNombre[i];i++) {
              if (ptrNombre[i]>='a' and ptrNombre[i]<='z') ptrNombre[i]-='a'-'A';
       }
}

char *LeerCadenaExacta(ifstream &arch,char delimitador) {
       char *ptr,aux[MAX_TEXTO];
       arch.getline(aux,MAX_TEXTO,delimitador);
       if (arch.eof())return nullptr;
       ptr=new char[strlen(aux)+1];
       strcpy(ptr,aux);
       return ptr;
}