#include "maquina_estados.h"
#include "gestor_tiempo.h"

// ======================================================
// VARIABLE INTERNA
// ======================================================

static EstadoSistema estadoActual;


// ======================================================
// INICIALIZACIÓN
// ======================================================

void inicializarEstados() {

    // Definimos estado inicial según el tiempo
    if (esDia()) {
        estadoActual = ESTADO_DIA;
    } else {
        estadoActual = ESTADO_NOCHE;
    }
}


// ======================================================
// ACTUALIZACIÓN
// ======================================================

void actualizarEstados() {

    EstadoSistema nuevoEstado;

    // Determinamos el estado según el tiempo
    if (esDia()) {
        nuevoEstado = ESTADO_DIA;
    } else {
        nuevoEstado = ESTADO_NOCHE;
    }

    // Solo actualizamos si hay cambio
    if (nuevoEstado != estadoActual) {
        estadoActual = nuevoEstado;

        // Acá en el futuro podemos:
        // - loggear transición
        // - disparar eventos
        // - ajustar comportamiento
    }
}


// ======================================================
// GETTER
// ======================================================

EstadoSistema obtenerEstadoActual() {
    return estadoActual;
}