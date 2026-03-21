#pragma once

#include <Arduino.h>

// ======================================================
// GESTOR DE TIEMPO
// Maneja el ciclo día/noche y el conteo de ciclos
// ======================================================

// Inicialización del módulo
void inicializarTiempo();

// Actualización periódica (llamar en loop)
void actualizarTiempo();

// Estado actual
bool esDia();

// Información del sistema
unsigned long obtenerTiempoAcumulado();
uint32_t obtenerCantidadCiclos();

// Configuración dinámica (para futuro)
void configurarDuracionDia(unsigned long duracion);
void configurarDuracionNoche(unsigned long duracion);