#pragma once

#include <Arduino.h>
#include "maquina_estados.h"

// ======================================================
// CONTROL DE RELÉS
// Maneja el encendido/apagado de actuadores
// ======================================================

// Inicialización de pines
void inicializarReles();

// Actualización según estado del sistema
void actualizarReles(EstadoSistema estado);

// ======================================================
// ESTRUCTURA DE 8 BITS PARA CONTROL TOTAL (v0.3.0)
// ======================================================
enum BitsSalida {
    BIT_LUZ           = 0,
    BIT_VENTILADOR    = 1,
    BIT_EXTRACTOR     = 2,
    BIT_HUMIDIFICADOR = 3,
    BIT_BOMBA_1       = 4,
    BIT_BOMBA_2       = 5,
    BIT_RESERVA_1     = 6,
    BIT_RESERVA_2     = 7
};

// Función maestra: aplica el byte de estado a los pines físicos
void aplicarEstadoSalidas(uint8_t byteEstado);