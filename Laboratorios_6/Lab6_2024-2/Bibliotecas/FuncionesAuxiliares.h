//
// Created by CompuCraft Lenovo i5 on 21/10/2025.
//

#ifndef LAB6_2024_2_FUNCIONESAUXILIARES_H
#define LAB6_2024_2_FUNCIONESAUXILIARES_H
//funciones principales
void LeerDatosReparto(const char *NombArch,
        int *arrCodigoPlatos,int *arrNumPlatosVendidos,int &numPlatos);
void CompletarCantidades(const char *NombArch,
        double *arrPrecio,double *arrIngresoBruto,double *arrDescuento,double *arrTotal,
        bool *arrTieneDescuento,int *arrCodigoPlatos,int *arrNumPlatosVendidos,
        int numPlatos);
void verificarLectura(const char *NombArch,
                 double *arrPrecio,double *arrIngresoBruto,double *arrDescuento,double *arrTotal,
                 bool *arrTieneDescuento,int *arrCodigoPlatos,int *arrNumPlatosVendidos,
                 int numPlatos);
void ImprimirReporteFinal(const char *NombArch,const char *NombRep,
        double *arrPrecio,double *arrIngresoBruto,double *arrDescuento,double *arrTotal,
        bool *arrTieneDescuento,int *arrCodigoPlatos,int *arrNumPlatosVendidos,
        int numPlatos);

void ModificarCadena(char *nombrePlato,char *categoria,bool arrTieneDescuento);


//funciones secundarias
void ImprimirEncabezado(ofstream &reporte);
void ConcatenarTexto(char *nombrePlato,char *categoria);
void ModificarNombrePlato(char *nombrePlato);
void ImprimirNVecesCat(ofstream &reporte,char car,int size,bool salto);
void DescarteDeTexto(ifstream &arch,char delimitador);
double LeerDescuento(ifstream &arch);
int BusquedaBinariaInt(int *arrInt,int numDatos,int aBuscar);
void InsertarOrdenado(int *arrCodigoPlatos,int *arrNumPlatosVendidos,int &numPlatos,
                    int cantidadPla,int codPlato);

#endif //LAB6_2024_2_FUNCIONESAUXILIARES_H