#pragma once

#include "maquina_estados.h"

// ======================================================
// CONTROL DE RELÉS
// Maneja el encendido/apagado de actuadores
// ======================================================

// Inicialización de pines
void inicializarReles();

// Actualización según estado del sistema
void actualizarReles(EstadoSistema estado);