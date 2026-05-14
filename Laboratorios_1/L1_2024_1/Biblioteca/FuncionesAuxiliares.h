//
// Created by aml on 8/09/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H
void EmitirEncabezado();
void ImprimirNcaracteres(int size,char car,bool salto );
void Encabezado_2();
void LeerProcesarDatos();
int leerFechaIncompleta(int dd);
int comprimirfecha(int dd,int mm,int aa);
void procesarPaiente(int dd);
int leerHora();
int ComprimirHora(int hh,int mm,int ss);
void imprimirDatosPaciente(int fecha,int DNI_PACIENTE,int hora_Inicio,
    int hora_fin,char Especialidad,double tarifa_Hora,
    double pago_Medicamentos);
void ImprimirFecha(int fecha);
void ImprimirHora(int hora);
void ProcesarEspecialidad(char Especialidad);
#endif //FUNCIONESAUXILIARES_H
