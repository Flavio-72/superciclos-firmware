#pragma once

#include "maquina_estados.h"

// Inicialización
void inicializarSerial();

// Enviar reporte periódico
void actualizarReporteSerial(EstadoSistema estado);