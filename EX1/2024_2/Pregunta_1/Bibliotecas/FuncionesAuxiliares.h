//
// Created by CompuCraft Lenovo i5 on 11/10/2025.
//

#ifndef PREGUNTA_1_FUNCIONESAUXILIARES_H
#define PREGUNTA_1_FUNCIONESAUXILIARES_H

//Funciones Principales:
void ImprimirEncabezadoReporte(ofstream &reporte);
void ProcesarDatos(ofstream &reporte,ifstream &archClientes,ifstream &archPlatos,
    ifstream &archRepartidores,ifstream &archRepartos);
//Funciones Secundarias:
void ProcesarImprimirRepartos(ofstream &reporte,ifstream &archPlatos,ifstream &archRepartidores,ifstream &archRepartos,
            int DNI,double descuento,char tipoVehic);
void ImprimirPedido(ofstream &reporte,int i,int codPedido);
void ProcesarPlatos(ofstream &reporte,ifstream &archRepartos,
    ifstream &archPlatos,double descuento,char tipoVehic);
void ImprimirTipoVehic(ofstream &reporte,char tipoVehic);
void buscarPlato(ofstream &reporte,ifstream &archPlatos,
    int codPlato,int cantidad,double &totalSinDescuento,
    double &descuentoTotalPlatos,int &i);
double procesarPagoRep(char tipoVehic,double totalSinDescuento);
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto);
void LeerImprimirTexto(ofstream &reporte,ifstream &arch,
    int EspaciosBlanco,char delimitador,char reemplazar);

#endif //PREGUNTA_1_FUNCIONESAUXILIARES_H