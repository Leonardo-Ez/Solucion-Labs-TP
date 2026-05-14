//
// Created by CompuCraft Lenovo i5 on 26/09/2025.
//

#ifndef L4_2024_1_FUNCIONESAUXILIARES_H
#define L4_2024_1_FUNCIONESAUXILIARES_H
//funciones principales
void LecturaMedicos(ifstream &archMedicos,int *codMedicos,
    double *tarifaMedicos,int &numMedicos);
void LecturaMedicinas(ifstream &archMedicinas,
    int *codMedicinas,double *precioMedicinas,int &numMedicinas);
void TestMedicos(int *codMedicos,double *tarifaMedicos,int numMedicos);
void TestMedicinas(int *codMedicinas,double *precioMedicinas,
    int numMedicinas);
void CompletarDatos(ifstream &archCitas,int *codMedicos,double *tarifaMedicos,int numMedicos,int *pacientesConMedic,
    int *pacientesSinMedic,int *totalPacientes,double *ingresosCitas,double *ingresosPorMedicamentos,
    double *totalIngresado,int *codMedicinas,double *precioMedicinas,int numMedicinas,int *cantidadVendidas,
    double *ingresossinDcto,double *descuentosSeg,double *totalIngresadoMedici);
void EmitiReporteIngresos(ofstream & reporte, int * codMedicos, double *tarifa_medicos, int num_medicos,
                          int * pacientes_con_medic, int * pacientes_sin_medic,int * total_pacientes, double * ingresos_citas,
                          double * ingresos_por_medicamentos, double * total_ingresado, int * cod_medicinas,
                          double * precio_medicinas,int num_medicinas, int * cantidad_vendidas,
                          double * ingresossin_dcto, double * descuentos_seg,
                          double * total_ingresado_medici,bool *eliminado);
void EliminarMedicos(int num_medicos,
    double * total_ingresado,bool *eliminado) ;
void ImprimirMedicos(ofstream &reporte, int *codMedicos,
    double *tarifa_medicos, int num_medicos, int *pacientes_con_medic,
    int *pacientes_sin_medic, int *total_pacientes,
    double *ingresos_citas, double *ingresos_por_medicamentos,
    double *total_ingresado,const bool *eliminado);
//funciones secundarias
double EncontrarPromedio(double *total_ingresado,int num_medicos);
void ImprimirEncabezadoMedicos(ofstream &reporte);
void ProcesarMedicinas(ifstream &archCitas,bool &medicinas,double &totalMedicinasPaciente,
    double dcto,int *codMedicinas,double *precioMedicinas,int numMedicinas,
    int *cantidadVendidas,double *ingresossinDcto,double *descuentosSeg,
    double *totalIngresadoMedici);
void ImprimirEncabezadoMedicamentos(ofstream &reporte);
void ImprimirMedicinas(ofstream &reporte, double *total_ingresado,
    int *cod_medicinas, double *precio_medicinas, int num_medicinas,
    int *cantidad_vendidas, double *ingresossin_dcto, double *descuentos_seg);
void descartarFechaDNI(ifstream &archCitas);
int LeerHora(ifstream &archCitas);
double LeerAsignarDuracion(ifstream &archCitas);
int BusquedaInt(int *arrBusqueda,int size,int aEncontrar);
void ImprimirNVecesCar(ofstream &reporte,char car,int size,bool salto);
void descartarTexto(ifstream &arch,char limite);
#endif //L4_2024_1_FUNCIONESAUXILIARES_H