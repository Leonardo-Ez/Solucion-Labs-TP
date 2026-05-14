//
// Created by CompuCraft Lenovo i5 on 13/09/2025.
//

#ifndef L2_2025_1_FUNCIONESAUXILIARES_H
#define L2_2025_1_FUNCIONESAUXILIARES_H

//funciones principales:
void  ImprimirEncabezado(ofstream &reporte);
void ProcesarCompanias(ofstream &reporte,ifstream &archCometidas,ifstream &archInfrac,int &n_faltasLeves,
                int &n_faltasGraves,int &n_faltasMuyGraves,double &montoLeves,double &montoGraves,
                double &montoMuyGraves,int &dni_Mayor,int &dni_Menor,double &pago_mayor,double &pago_menor);
void ImprimirResumen(ofstream &reporte,int n_faltasLeves,int n_faltasGraves,int n_faltasMuyGraves,double montoLeves,double montoGraves,
                double montoMuyGraves,int dni_Mayor,int dni_Menor,double pago_mayor,
                double pago_menor,double montoTotal);


//funciones secundarias:
void imprimirRecaudadoTotal(ofstream &reporte, int n_faltasLeves, int n_faltasGraves,
    int n_faltasMuyGraves, double montoLeves, double montoGraves,
    double montoMuyGraves, double montoTotal);
void ImprimirNvecesCar(ofstream &reporte,char car,int size,bool salto);
void LeerImprimirNombre(ofstream &reporte,ifstream &archCometidas,
    int espacios,char delimitador);
void ImprimirEncabezadoCompania(ofstream &reporte, ifstream &archCometidas,
    int DNI_rep, int i);
void ImprimirVehiculosInfraccionados(ofstream &reporte,ifstream &archCometidas,ifstream &archInfrac,
        int &placa, int &fechaCometida,int &cod_infrac,char &tipoPlaca,char &tipo_infrac,double &total,int &N_leves,int &N_graves,int &N_muyGraves,
        double &multa_leves,double &multa_graves,double &multa_muyGraves);
int LeerFecha(ifstream &archCometidas);
int comprimirFecha(int dd,int mm,int aa);
double buscarImprimirInfraccion(ofstream &reporte,ifstream &archInfrac,
    int cod_infrac,char &tipo_infrac);
void imprimirGravedad(ofstream &reporte,char tipo);
void ImprimirDatos(ofstream &reporte,int placa,int tipoPlaca,
    int fechaCometida,int cod_infrac);
void procesarTamano(ofstream &reporte ,char tipoPlaca) ;
void ImprimirFecha(ofstream &reporte,int fechaCometida);
void Inicializarvariables(int &N_leves, int &N_graves, int &N_muyGraves,
    double &multa_leves, double &multa_graves, double &multa_muyGraves) ;
void ProcesarCantidadFaltas(char tipo_infrac,int &N_leves,int &N_graves,int &N_muyGraves,
    double multa,double &multa_leves,double &multa_graves,double &multa_muyGraves);
void ImprimirResumenCompania(ofstream &reporte,int N_leves,int N_graves,int N_muyGraves,
    double multa_leves,double multa_graves,double multa_muyGraves);
void ProcesarMayorMenor(int &dni_Mayor,int &dni_Menor,double &pago_mayor,
    double &pago_menor,double total,int DNI_rep);
void ImprimirMayorMenorResumen(ofstream &reporte, int dni_Mayor,
    int dni_Menor, double pago_mayor, double pago_menor) ;
#endif //L2_2025_1_FUNCIONESAUXILIARES_H

/*
*void ImprimirVehiculosInfraccionados(ofstream &reporte,ifstream &archCometidas,ifstream &archInfrac,
        int &placa, int &fechaCometida,int &cod_infrac,
        char &tipoPlaca,double &multa,char &tipo_infrac);
 *
 */