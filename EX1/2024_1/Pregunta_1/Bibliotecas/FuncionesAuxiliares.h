//
// Created by CompuCraft Lenovo i5 on 13/10/2025.
//

#ifndef PREGUNTA_1_FUNCIONESAUXILIARES_H
#define PREGUNTA_1_FUNCIONESAUXILIARES_H


//funciones principales:
void ImprimirEncabezado(ofstream &reporte);
void ProcesarDatos(ofstream &reporte,ifstream &archPacientes,
    ifstream &archMedicos,ifstream &archMedicinas,
    ifstream &archCitas);


//funciones secundarias:

void LeerImprimirNombre(ofstream &reporte,ifstream &arch,
    char delimitador,int EspaciosBlanco,char reemplazar);
void ProcesarMedicinas(ofstream &reporte,
    ifstream &archCitas, ifstream &archMedicinas,double &totalMedicinas);

void ProcesarCitas(ofstream &reporte,ifstream &archCitas,ifstream &archMedicinas,
    ifstream &archMedicos,int DNI,double descuento);
void buscarImprimirMedico(ofstream &reporte,ifstream &archMedicos,
    int codMedico,double &tarifaMedico,int duracion);
void ImprimirMedicinas(ofstream &reporte,
    ifstream &archMedicinas,int codMedicamento,
    int cantidad, int &i,double &totalMedicinas);
void ImprimirEncabezadoCitas(ofstream &reporte);

//funciones de impresion/Lectura:
int CalcularDuracion(ifstream &archCitas);
int LeerTiempo(ifstream &archCitas);
int ComprimirHora(int hh,int mm,int ss);
void ImprimirFecha(ofstream &reporte,int fecha);
void ImprimirDuracion(ofstream &reporte,int duracion);
void DescarteDeTexto(ifstream &arch,char delimitador);
void ImprimirNvecesCar(ofstream &reporte,char car,int size,bool salto);
int LeerFechaIncompleta(ifstream &archCitas,int dd);
int ComprimirFecha(int dd,int mm,int aa);

#endif //PREGUNTA_1_FUNCIONESAUXILIARES_H