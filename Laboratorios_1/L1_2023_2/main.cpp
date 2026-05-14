
#include <iostream>
#include <iomanip>
using namespace std;
#include "Biblioteca/FuncionesAuxiliares.h"
int main() {
    int TelevisoresReg=0,cantidadMenores=0,mujeresAdultas=0,hombresJovenes=0,PersonasCanalesEspecificos=0;
    double TiempoPromedio=0,mujeresTvPUCP=0,jovenesTPVision=0,TotalAdultos=0,PromedioCanales=0;
    EmitirEncabezadoReporte();
    ProcesarDatos(TelevisoresReg,cantidadMenores,
        mujeresAdultas,hombresJovenes,PersonasCanalesEspecificos,
        TiempoPromedio,mujeresTvPUCP,jovenesTPVision,TotalAdultos,PromedioCanales);
    ImprimirEstadisticas(TelevisoresReg,cantidadMenores,
        mujeresAdultas,hombresJovenes,PersonasCanalesEspecificos,
        TiempoPromedio,mujeresTvPUCP,jovenesTPVision,TotalAdultos,PromedioCanales);

}

/*
 * double &TiempoPromedio,double &mujeresTvPUCP,double &jovenesTPVision,double &TotalAdultos,double &PromedioCanales
 */