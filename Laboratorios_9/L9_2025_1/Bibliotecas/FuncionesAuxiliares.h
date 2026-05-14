//
// Created by CompuCraft Lenovo i5 on 15/11/2025.
//

#ifndef FUNCIONESAUXILIARES_H
#define FUNCIONESAUXILIARES_H
//funciones Principales:
void LeerDatosDelArchivoInfracciones(const char*NombArch,
       struct TablaDeInfracciones *arrTablaDeInfracciones,
       int &numInfracciones);
void LeerDatosArchivoEmpresasRegistradas(const char *NombArch,
       struct EmpresasRegistradas *arrEmpresasRegistradas,
       int &numEmpresas);
void LeerDatosArchivoPlacas(const char *NombArch,
       struct EmpresasRegistradas *arrEmpresasRegistradas,
       int numEmpresas);
void LeerDatosArchivoInfracciones(const char*NombArch,
       struct TablaDeInfracciones *arrTablaDeInfracciones, int numInfracciones,
       struct EmpresasRegistradas *arrEmpresasRegistradas,int numEmpresas);
void CalcularTotales(struct EmpresasRegistradas *arrEmpresasRegistradas,int numEmpresas);
void OrdenarArregloDeEmpresas(struct EmpresasRegistradas *arrEmpresasRegistradas,int numEmpresas);
void ImprimirReporte(const char *NombArch,
       struct EmpresasRegistradas *arrEmpresasRegistradas,
       int numEmpresas);
//funciones Secundarias:
void CopiarInfraccion(char *&Copiadescripcion,char *Origendescripcion);
void IntercambiarInfraccion(struct InfracionCometida &infraccion1,
                            struct InfracionCometida &infraccion2);
void ImprirEncabezado(ofstream &reporte);
void ImprimirNvecesCar(ofstream &reporte,char car,int size);
void ImprimirEncabezadoEmpresa(ofstream &reporte,int i,
       struct EmpresasRegistradas Empresa);
void ImprimirEncabezadoMultas(ofstream &reporte,
       bool pagado);
void ImprimirFecha(ofstream &reporte,struct Fecha fecha);
void ImprimirMultas(ofstream &reporte,
       struct EmpresasRegistradas Empresa,bool pagado);
void IntercambiarEmpres(struct EmpresasRegistradas &Empresa1,struct EmpresasRegistradas &Empresa2);
void InicializarInfracciones(struct EmpresasRegistradas *arrEmpresasRegistradas,
       int numEmpresas);
bool BuscarPlaca(char *ptrPlaca,char *placas);
int BusquedaPlacaEmpresa(struct EmpresasRegistradas *arrEmpresasRegistradas,
       int numEmpresas,char *ptrPlaca);
struct Fecha LeerStructFecha(ifstream &arch);
int BuscarInfraccion(struct TablaDeInfracciones *arrTablaDeInfracciones,
       int numInfracciones,char *ptrCodigo);
int LeerFecha(ifstream &arch,int fecha);
int LeerFechaIncompleta(ifstream &arch,int dd);
int BusquedaEmpresa(struct EmpresasRegistradas *arrEmpresasRegistradas,
       int numEmpresas,int dniComp);
void ConvertirMayusculas(char *ptrNombre);
char *LeerCadenaExacta(ifstream &arch,char delimitador);
#endif //FUNCIONESAUXILIARES_H
