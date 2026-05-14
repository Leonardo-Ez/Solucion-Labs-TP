//
// Created by CompuCraft Lenovo i5 on 21/09/2025.
//

#ifndef L4_2024_1_FUNCIONESAUXILIARES_H
#define L4_2024_1_FUNCIONESAUXILIARES_H

//funciones Principles:
void ImprimirEncabezadoReporte(ofstream &reporte);
void ProcesarImprimirDatos(ofstream &reporte,ifstream &archCitas,
    ifstream &archMedicinas,ifstream &archMedicos,int &cod_Mayor,
    double &totalMayor);
void ImprimirResumenMasAporte(ofstream &reporte,
    int cod_Mayor,ifstream &archMedicos,double totalMayor);
//funciones Secundarias:
void buscarMedico(ifstream &archMedicos,int codigo);
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto);
void ProcesarMedico(ofstream &reporte,ifstream &archMedicos,
    int codigoMedico,double &tarifa);
void evaluarMayor(int codigoMedico,double TotalRecaudadoMedico,
    int &cod_Mayor,double &totalMayor);
void LeerImprimirTexto(ofstream &reporte,ifstream &archMedicos,
    char delimitador,int espaciosBlanco,char reemplazar);
void ProcesarPacientes(ofstream &reporte,ifstream &archCitas,ifstream &archMedicinas,
    int codigoMedico,double tarifa,int &cod_Mayor,double &totalMayor);
void ImprimirEncabezadoPaciente(ofstream &reporte);
int leerFechaIncompleta(ifstream &archCitas,int dd);
int ComprimiFecha(int dd,int mm,int aa);
int LeerHora(ifstream &archCitas);
int ComprimirHora(int hh,int mm,int ss);
void ImprimirDatos(ofstream &reporte,int fechaCita,int horaFin,
    int horaInicio,int duracionCita,int DNI_paciente,double descPaciente);
void ImprimirFecha(ofstream &reporte,int fechaCita);
void ImprimirHora(ofstream &reporte,int horaInicio);
void ImprimirMedicinas(ofstream &reporte,ifstream &archCitas,ifstream &archMedicinas,
    double descuento,double &pagoTotalMedicinas);
void buscarImprimirMedicina(ofstream &reporte,ifstream &archMedicinas,int i,
    int codigo_Medicina,int cantidad_Med,double &precio);
void EncabezadoMedicinas(ofstream &reporte);


#endif //L4_2024_1_FUNCIONESAUXILIARES_H