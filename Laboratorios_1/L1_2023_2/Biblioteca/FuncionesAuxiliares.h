//
// Created by CompuCraft Lenovo i5 on 08/09/2025.
//

#ifndef L1_2023_2_FUNCIONESAUXILIARES_H
#define L1_2023_2_FUNCIONESAUXILIARES_H

//funciones Principales:

void EmitirEncabezadoReporte();
void ProcesarDatos(int &TelevisoresReg,int &cantidadMenores,int &mujeresAdultas,int &hombresJovenes,
    int &PersonasCanalesEspecificos,double &TiempoPromedio,double &mujeresTvPUCP,
    double &jovenesTPVision,double &TotalAdultos,double &PromedioCanales);

void ImprimirEstadisticas (int TelevisoresReg,int cantidadMenores,int mujeresAdultas,int hombresJovenes,
    int PersonasCanalesEspecificos,double TiempoPromedio,double mujeresTvPUCP,
    double jovenesTPVision,double TotalAdultos,double PromedioCanales);
//funciones Secundarias:
void ImprimirNVecesCaracter(int size,char car,bool salto);
void Encabezado_2();
void procesarTelevidente(int DNI,int &cantidadMenores,int &mujeresAdultas,int &hombresJovenes);
int LeerFecha();
int comprimirFecha(int aa,int mm,int dd);
int LeerHora();
int comprimirHora(int hh,int mm,int ss);
void LeerCanales();
void ImprimirDatosTelevidente(int DNI,char sexo,int fechaNacimiento,
    int horaApagado,int horaPrendido,int canal_1,int canal_2,int canal_3,
    char compania);
void ProcesarSexo(char sexo);
void ProcesarCategoria(int fechaNacimiento);
void ImprimirHora(int hora) ;
void ImprimirCanales(int canal_1,int canal_2,int canal_3);
void ImprimirCompania(char compania);
void calcularCantidadDeMenores(int &cantidadMenores,int horaPrendido,int fechaNacimiento);
void calcularmujeresAdultasNO(char sexo,int fechaNacimiento,int horaPrendido,
    int &mujeresAdultas);
void calcularHombresJovenes(int &hombresJovenes,int horaPrendido,int horaApagado);
#endif //L1_2023_2_FUNCIONESAUXILIARES_H