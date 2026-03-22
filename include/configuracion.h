#pragma once

// ======================================================
// CONFIGURACIÓN GENERAL DEL SISTEMA
// Proyecto: Superciclos (Firmware educativo)
// ======================================================


// ======================================================
// 🔌 DEFINICIÓN DE PINES (ESP32)
// ======================================================

// Pines de relés
// Pines de relés
const int PIN_LUZ = 25;
const int PIN_VENTILADOR = 26;

// Pin del sensor DHT22
const int PIN_SENSOR_DHT = 4;


// ======================================================
// ⏱️ TIEMPOS DEL CICLO (en milisegundos)
// ======================================================

// Duración del día: 14 horas
const unsigned long DURACION_DIA = 14UL * 60 * 60 * 1000;

// Duración de la noche: 13 horas
const unsigned long DURACION_NOCHE = 13UL * 60 * 60 * 1000;

// Duración total del ciclo
const unsigned long DURACION_TOTAL_CICLO = DURACION_DIA + DURACION_NOCHE;


// ======================================================
// 🌡️ CONFIGURACIÓN DEL SENSOR
// ======================================================

// Intervalo de lectura del DHT22: 5 minutos
const unsigned long INTERVALO_LECTURA_SENSOR = 5UL * 60 * 1000;


// ======================================================
// 🖥️ CONFIGURACIÓN DE REPORTE SERIAL
// ======================================================

// Intervalo de reporte por Serial: 15 segundos
const unsigned long INTERVALO_REPORTE_SERIAL = 15UL * 1000;


// ======================================================
// 🐕 WATCHDOG
// ======================================================

// Tiempo máximo sin respuesta antes de reinicio (segundos)
const int WATCHDOG_TIMEOUT = 10;
