//
// Created by CompuCraft Lenovo i5 on 14/09/2025.
//

#ifndef L3_2024_1_FUNCIONESAUXILIARES_H
#define L3_2024_1_FUNCIONESAUXILIARES_H

//funciones Principales:
void imprimirEncabezado(ofstream &reporte);
void procesarImprimirPacientes(ofstream &reporte,ifstream &archivoCitas,
    ifstream &archivoMedicos);


//funciones Secundarias:
void ImprimirResumen(ofstream &reporte,double totalIngresos,int Dni_Mayor,
    double Mayor_gasto);
void LeerImprimirTexto(ofstream &reporte,ifstream &archivoMedicos,
    int EspaciosBlanco,char delimitador,char reemplazo,bool mayuscula);
void buscarMedico(ofstream &reporte,ifstream &archivoMedicos,
    double &pagoMedico,int duracion,int codigoMedico);
void ImprimirDatosCitas(ofstream &reporte, int fechaCita,
    int DNIpaciente, double descuento,
    int horaInicio, int horaFin, int duracion);
void ImprimirHora(ofstream &reporte,int horaInicio);
void ImprimirFecha(ofstream &reporte,int fechaCita);
void evaluarMayor(int &Dni_Mayor,int DNIpaciente,double &Mayor_gasto,
    double pago);
void ImprimirDatos(ofstream &reporte,int fechaCita,int DNIpaciente,
    double descuento,int horaInicio,int horaFin,int codigoMedico,
    double costoMedicamento,double &pago,ifstream &archivoMedicos);
int ComprimirHora(int hh,int mm,int ss);
int LeerHora(ifstream &archivoCitas);
int LeerFechaIncompleta(ifstream &archivoCitas,int dd);
int comprimirFecha(int dd,int mm,int aa);
void ImprimirEncabezadoPacientes(ofstream &reporte);
void ImprimirNVecesCaracter(ofstream &reporte,char car,int size,bool salto);

#endif //L3_2024_1_FUNCIONESAUXILIARES_H