//
// Created by CompuCraft Lenovo i5 on 14/09/2025.
//

#ifndef L3_2023_1_FUNCIONESAUXILIARES_H
#define L3_2023_1_FUNCIONESAUXILIARES_H


//funciones Principales

void ImprimirEncabezado(ofstream &reporte);
void ProcesarCartelera(ofstream &reporte,
    ifstream &archCartelera,ifstream &archClientes);


//funciones Secundarias

void ImprimirNvecesCaracter(ofstream &reporte,char car,int size,bool salto);
void ImprimirEncabezadoDistrito(ofstream &reporte,ifstream &archCartelera,
    int cod_distrito);
void leerImprimirTexto(ofstream &reporte,ifstream &archCartelera,
    int espaciosBlanco,char delimitador,char reemplazar) ;
void ProcesarSalas(ofstream &reporte,ifstream &archCartelera,
    ifstream &archClientes,int cod_distrito);
int LeerVerificarHora(ifstream &archClientes,int horaInicio);
int leerHora(ifstream &arch);
int ComprimirHora(int hh,int mm,int ss);
void descartarNombre(ifstream &archCartelera,char delimitador,bool &fin);
void ImprimirDatos(ofstream &reporte,int codigo_Sala,double costo_Entrada,char permiso,
            int horaInicio,int horaFin);
void ImprimirEncabezadoSalas(ofstream &reporte);
void ImprimirHora(ofstream &reporte,int horaInicio);
void ProcesarAsistentes(ofstream &reporte,ifstream &archClientes,
    int cod_distrito,int duracion,int cantidad,char permiso);
void ImprimirCliente(ofstream &reporte,ifstream &archClientes,int horaInicio,
    int duracion,char permiso_cli) ;
void EncabezadoClientes(ofstream &reporte);

#endif //L3_2023_1_FUNCIONESAUXILIARES_H