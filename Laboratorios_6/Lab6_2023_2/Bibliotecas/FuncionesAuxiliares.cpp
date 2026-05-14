//
// Created by CompuCraft Lenovo i5 on 22/10/2025.
//
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
#include "FuncionesAuxiliares.h"
#define NO_ENCONTRADO -1
#define MAX_CAR 140
#define INTERLINEADO 20
//funciones principales:
int SolicitaraaCiclo() {
    int aa,ciclo;
    char car;
    cout<<"INGRESE EL AÑO Y EL CICLO PARA EL CUAL SE EMITIRÁ EL REPORTE:(aa-ciclo)"<<endl;
    cin>>aa>>car>>ciclo;
    return aa*10+ciclo;
}

void LeerDatosArchivoAlumnos(const char *NombArch,
        int *codigos,char *escalas,int &numAlumnos) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if (!arch.is_open()) {
        cout<<"Error al abrir el archivo "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares:
    int cod;
    char escala;
    numAlumnos=0;
    while (true) {
        arch>>cod;
        if (arch.eof()) break;
        arch>>escala;
        //asignar a los arreglos:
        InsertarOrdenadoAlumnos(codigos,escalas,numAlumnos,cod,escala);
    }
}

void LeerDatosArchivoCursos(const char *NombArch,
        int *codigoCursos,double *creditosCurso,int &numCursos) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if (!arch.is_open()) {
        cout<<"Error al abrir el archivo "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares:
    int codigo;
    double creditos;
    numCursos=0;
    while (true) {
        arch>>codigo;
        if (arch.eof()) break;
        DescarteDeTexto(arch,' ');
        arch>>creditos;
        //asignara los arreglos:
        InsertarOrdenadoCursos(codigoCursos,creditosCurso,numCursos,codigo,creditos);
    }
}

void LeerDatosArchivoEscalas(const char *NombArch,
        int *aaCiclos,char *escalas,double *costoCreditos,int &numEscalas) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if (!arch.is_open()) {
        cout<<"Error al abrir el archivo "<<NombArch<<endl;
        exit(1);
    }
    //variables auxiliares:
    int aa,ciclo;
    char escala,car;
    double costoCredito;
    numEscalas=0;
    while (true) {
        arch>>aa;
        if (arch.eof())break;
        arch>>car>>ciclo>>escala>>costoCredito;
        //asignar a los arreglos:
        aaCiclos[numEscalas]=aa*10+ciclo;
        escalas[numEscalas]=escala;
        costoCreditos[numEscalas]=costoCredito;
        numEscalas++;
    }
}

void CompletarDatosArcivoMatriculas(const char *NombArch,
        int *codigosAlumnos,char *escalasAlumnos,int numAlumnos,int *NCursos,
        double *creditosAlumnos,double *montosPagado,
        int *codigoCursos,double *creditosCurso,int numCursos,
        int *aaCiclos,char *escalas,double *costoCreditos,int numEscalas,
        int aaCiclo) {
    //apertura de archivos:
    ifstream arch(NombArch,ios::in);
    if (!arch.is_open()) {
        cout<<"Error al abrir el archivo "<<NombArch<<endl;
        exit(1);
    }
    int aa,ciclo;
    int codigoAlumno,posAlumno;
    while (true) {
        arch>>aa;
        if (arch.eof())break;
        arch.get();
        arch>>ciclo;
        if (aa*10+ciclo==aaCiclo) {
            arch>>codigoAlumno;
            posAlumno=BusquedaBinariaInt(codigosAlumnos,numAlumnos,codigoAlumno);
            if (posAlumno!=NO_ENCONTRADO) {
                double CostoCredito;
                int codCurso,posCurso;
                CostoCredito=CalcularCreditos(aaCiclo,escalasAlumnos[posAlumno],
                    aaCiclos,escalas,costoCreditos,numEscalas);
                while (true) {
                    arch>>codCurso;
                    posCurso=BusquedaBinariaInt(codigoCursos,numCursos,codCurso);
                    if (posCurso!=NO_ENCONTRADO) {
                        NCursos[posAlumno]++;
                        creditosAlumnos[posAlumno]+=creditosCurso[posCurso];
                        montosPagado[posAlumno]+=(CostoCredito*creditosCurso[posCurso]);
                    }
                    if (arch.get()=='\n')break;
                }
            }
            else {
                DescarteDeTexto(arch,'\n');
            }
        }
        else {
            DescarteDeTexto(arch,'\n');
        }
    }
}

void modificaTexto(char *NombreAlumno,char *ApellidoMaterno) {
    CopiarTexto(ApellidoMaterno,NombreAlumno);
    ReiniciarChar(NombreAlumno);
    CopiarTexto(NombreAlumno,ApellidoMaterno);
}


void EmitirReporte(const char *NombReporte,const char *NombNombres,const char *NombreApellidos,
        int *codigosAlumnos,int *NCursos,double *creditosAlumnos,
        char *escalasAlumnos,double *montosPagado,int numAlumnos,
        int aaCiclo) {
    //apertura de archivos:
    ifstream archNombres(NombNombres,ios::in);
    if (!archNombres.is_open()) {
        cout<<"Error al abrir el archivo "<<NombNombres<<endl;
        exit(1);
    }
    ifstream archApellidos(NombreApellidos,ios::in);
    if (!archApellidos.is_open()) {
        cout<<"Error al abrir el archivo "<<NombreApellidos<<endl;
        exit(1);
    }
    ofstream reporte(NombReporte,ios::out);
    if (!reporte.is_open()) {
        cout<<"Error al abrir el archivo "<<NombReporte<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    reporte<<setw((MAX_CAR+24)/2)<<"INSTITUCION EDUCATIVA_TP"<<endl;
    reporte<<setw((MAX_CAR+36)/2)<<"DETALLE DE PAGOS REALIZADO POR CICLO"<<endl;
    reporte<<setw((MAX_CAR+13)/2-3)<<"CICLO: "<<aaCiclo/10<<'-'<<aaCiclo%10<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw(INTERLINEADO/2)<<"ALUMNO"<<
        setw(INTERLINEADO*2+29)<<"No. DE Cursos"<<
        setw(INTERLINEADO-5)<<"CREDITOS"<<
        setw(INTERLINEADO)<<"ESCALA"<<
        setw(INTERLINEADO)<<"MONTO PAGADO"<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    double total=0;
    for (int i=0;i<numAlumnos;i++) {
        reporte<<codigosAlumnos[i]<<" - ";
        BuscarImprimirNombre(reporte,archApellidos,archNombres,codigosAlumnos[i]);
        reporte<<NCursos[i]<<
            setw(INTERLINEADO)<<creditosAlumnos[i]<<
            setw(INTERLINEADO)<<escalasAlumnos[i]<<
            setw(INTERLINEADO)<<montosPagado[i]<<endl;
        total+=montosPagado[i];
    }
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    reporte<<"MONTO TOTAL PAGADO: "<<setw(INTERLINEADO*7-28)<<total<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

void EmitirReporte2(const char *NombReporte,const char *NombNombres,const char *NombreApellidos,
        int *codigosAlumnos,int *NCursos,double *creditosAlumnos,
        char *escalasAlumnos,double *montosPagado,int numAlumnos,
        int aaCiclo) {
    //apertura de archivos:
    ifstream archNombres(NombNombres,ios::in);
    if (!archNombres.is_open()) {
        cout<<"Error al abrir el archivo "<<NombNombres<<endl;
        exit(1);
    }
    ifstream archApellidos(NombreApellidos,ios::in);
    if (!archApellidos.is_open()) {
        cout<<"Error al abrir el archivo "<<NombreApellidos<<endl;
        exit(1);
    }
    ofstream reporte(NombReporte,ios::out);
    if (!reporte.is_open()) {
        cout<<"Error al abrir el archivo "<<NombReporte<<endl;
        exit(1);
    }
    reporte<<fixed<<setprecision(2);
    reporte<<setw((MAX_CAR+24)/2)<<"INSTITUCION EDUCATIVA_TP"<<endl;
    reporte<<setw((MAX_CAR+36)/2)<<"DETALLE DE PAGOS REALIZADO POR CICLO"<<endl;
    reporte<<setw((MAX_CAR+13)/2-3)<<"CICLO: "<<aaCiclo/10<<'-'<<aaCiclo%10<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
    reporte<<setw(INTERLINEADO/2)<<"ALUMNO"<<
        setw(INTERLINEADO*2+29)<<"No. DE Cursos"<<
        setw(INTERLINEADO-5)<<"CREDITOS"<<
        setw(INTERLINEADO)<<"ESCALA"<<
        setw(INTERLINEADO)<<"MONTO PAGADO"<<endl;
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    int codigo,posCod;
    double total=0;
    while (true) {
        archNombres>>codigo;
        if (archNombres.eof()) break;
        reporte<<codigo<<" - ";
        ImprimirNombreApellido(reporte,archNombres,archApellidos);
        posCod=BusquedaBinariaInt(codigosAlumnos,numAlumnos,codigo);
        if (posCod!=NO_ENCONTRADO) {
            reporte<<NCursos[posCod]<<
            setw(INTERLINEADO)<<creditosAlumnos[posCod]<<
            setw(INTERLINEADO)<<escalasAlumnos[posCod]<<
            setw(INTERLINEADO)<<montosPagado[posCod]<<endl;
            total+=montosPagado[posCod];
        }
        else {
            reporte<<0<<
            setw(INTERLINEADO)<<0<<
            setw(INTERLINEADO)<<0<<
            setw(INTERLINEADO)<<0<<endl;
        }
    }
    ImprimirNVecesCar(reporte,'-',MAX_CAR,true);
    reporte<<"MONTO TOTAL PAGADO: "<<setw(INTERLINEADO*7-28)<<total<<endl;
    ImprimirNVecesCar(reporte,'=',MAX_CAR,true);
}

//funciones secundarias

void ImprimirNombreApellido(ofstream &reporte,
    ifstream &archNombres,ifstream &archApellidos) {
    char Nombre[60]{},Apellido[60]{};
    archNombres>>Nombre;
    archApellidos>>Apellido;
    modificaTexto(Nombre,Apellido);
    reporte<<left<<setw(INTERLINEADO*3)<<Nombre<<right;
}

void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto) {
    for (int i=0;i<size;i++) {
        reporte<<car;
    }
    if (salto)reporte<<endl;
}

void BuscarImprimirNombre(ofstream &reporte,ifstream &archApellidos,
    ifstream &archNombres,int codigosAlumno) {

    //reiniciar nombres:(archivo)
    archNombres.clear();
    archNombres.seekg(0,ios::beg);

    int i=0,codComp;
    char Nombre[60],Apellido[60]{};
    while (true) {
        archNombres>>codComp;
        if (archNombres.eof()) break;
        archNombres>>Nombre;
        if (codComp==codigosAlumno) {
            DescarteApellido(archApellidos,i);
            archApellidos>>Apellido;
            modificaTexto(Nombre,Apellido);
            reporte<<left<<setw(INTERLINEADO*3)<<Nombre<<right;
            break;
        }
        i++;
    }
}

void DescarteApellido(ifstream &archApellidos,int numDescarte) {
    //reiniciar apellidos: (archivo)
    char Apellido[60];
    archApellidos.clear();
    archApellidos.seekg(0,ios::beg);
    for (int i=0;i<numDescarte;i++) {
        archApellidos>>Apellido;
    }
}

void ReiniciarChar(char *NombreAlumno) {
    for (int i=0;i<60;i++) {
        NombreAlumno[i]=0;
    }
}

void CopiarTexto(char *Nombre1,char *Nombre2) {
    int i,k;
    for (k=0;Nombre1[k]!='\0';k++) {
        if (Nombre1[k]=='_') {
            Nombre1[k]=' ';
        }
    }
    if (k>0) {
        Nombre1[k]=' ';
        k++;
    }
    for (i=0;Nombre2[i]!='\0';i++) {
        if (Nombre2[i]=='_') {
            Nombre1[k]=' ';
        }
        else {
            Nombre1[k]=Nombre2[i];
        }
        k++;
    }
}

double CalcularCreditos(int aaCiclo,char escala,
                    int *aaCiclos,char *escalas,
                    double *costoCreditos,int numEscalas) {
    int i;
    for (i=0;i<numEscalas;i++) {
        if (aaCiclos[i]==aaCiclo and escala==escalas[i]) break;
    }
    return costoCreditos[i];
}

void InsertarOrdenadoCursos(int *codigoCursos,double *creditosCurso,
    int &numCursos,int codigo,double creditos) {
    int i=numCursos-1;
    while (i>=0 and codigoCursos[i]>codigo) {
        creditosCurso[i+1]=creditosCurso[i];
        codigoCursos[i+1]=codigoCursos[i];
        i--;
    }
    creditosCurso[i+1]=creditos;
    codigoCursos[i+1]=codigo;
    numCursos++;
}

void InsertarOrdenadoAlumnos(int *codigos,char *escalas,
    int &numAlumnos,int cod,char escala) {
    int i=numAlumnos-1;
    while (i>=0 and codigos[i]>cod) {
        codigos[i+1]=codigos[i];
        escalas[i+1]=escalas[i];
        i--;
    }
    codigos[i+1]=cod;
    escalas[i+1]=escala;
    numAlumnos++;
}

int BusquedaBinariaInt(int *arrInt,int numDatos,int aBuscar) {
    int limiteInf=0,limiteSup=numDatos-1,puntoMedio;
    while (true) {
        if (limiteSup<limiteInf) return NO_ENCONTRADO;
        puntoMedio=(limiteSup+limiteInf)/2;
        if (arrInt[puntoMedio]==aBuscar) return puntoMedio;
        if (aBuscar>arrInt[puntoMedio]) limiteInf=puntoMedio+1;
        else limiteSup=puntoMedio-1;
    }
}

void DescarteDeTexto(ifstream &arch,char delimitador) {
    arch>>ws;
    while (arch.get()!=delimitador);
}
