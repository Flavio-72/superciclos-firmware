#pragma once

// ======================================================
// MÁQUINA DE ESTADOS
// Define el estado actual del sistema
// ======================================================

// Estados posibles
enum EstadoSistema {
    ESTADO_DIA,
    ESTADO_NOCHE
};

// Inicialización
void inicializarEstados();

// Actualización del estado (llamar en loop)
void actualizarEstados();

// Obtener estado actual
EstadoSistema obtenerEstadoActual();