#include "gestor_tiempo.h"
#include "configuracion.h"

// ======================================================
// VARIABLES INTERNAS
// ======================================================

// Tiempo acumulado del ciclo actual
static unsigned long tiempoAcumulado = 0;

// Última marca de tiempo
static unsigned long ultimoMillis = 0;

// Contador de ciclos completos
static uint32_t cantidadCiclos = 0;

// Duraciones configurables (NO constantes)
static unsigned long duracionDia;
static unsigned long duracionNoche;
static unsigned long duracionTotal;


// ======================================================
// INICIALIZACIÓN
// ======================================================

void inicializarTiempo() {

    // Inicializamos con valores por defecto (configuración)
    duracionDia = DURACION_DIA;
    duracionNoche = DURACION_NOCHE;
    duracionTotal = duracionDia + duracionNoche;

    ultimoMillis = millis();
}


// ======================================================
// ACTUALIZACIÓN PRINCIPAL
// ======================================================

void actualizarTiempo() {

    unsigned long ahora = millis();

    // Calculamos cuánto tiempo pasó desde la última actualización
    unsigned long delta = ahora - ultimoMillis;

    // Actualizamos referencia temporal
    ultimoMillis = ahora;

    // Acumulamos tiempo
    tiempoAcumulado += delta;

    // Verificamos si se completó un ciclo
    if (tiempoAcumulado >= duracionTotal) {
        tiempoAcumulado -= duracionTotal;
        cantidadCiclos++;
    }
}


// ======================================================
// ESTADO DEL SISTEMA
// ======================================================

bool esDia() {
    return (tiempoAcumulado < duracionDia);
}


// ======================================================
// GETTERS
// ======================================================

unsigned long obtenerTiempoAcumulado() {
    return tiempoAcumulado;
}

uint32_t obtenerCantidadCiclos() {
    return cantidadCiclos;
}


// ======================================================
// CONFIGURACIÓN DINÁMICA (FUTURO)
// ======================================================

void configurarDuracionDia(unsigned long duracion) {
    duracionDia = duracion;
    duracionTotal = duracionDia + duracionNoche;
}

void configurarDuracionNoche(unsigned long duracion) {
    duracionNoche = duracion;
    duracionTotal = duracionDia + duracionNoche;
}