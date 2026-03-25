#pragma once

// ======================================================
// CONFIGURACIÓN GENERAL DEL SISTEMA
// Proyecto: Superciclos v0.3.0
// ======================================================


// ======================================================
// 🔌 DEFINICIÓN DE PINES (ESP32)
// ======================================================

// Pines de relés (8 salidas digitales) - I2C libre en pines 21 y 22
const int PIN_LUZ           = 25; // Bit 0
const int PIN_VENTILADOR    = 26; // Bit 1
const int PIN_EXTRACTOR     = 27; // Bit 2
const int PIN_HUMIDIFICADOR = 14; // Bit 3
const int PIN_BOMBA_1       = 12; // Bit 4
const int PIN_BOMBA_2       = 13; // Bit 5
const int PIN_RESERVA_1     = 15; // Bit 6
const int PIN_RESERVA_2     = 2;  // Bit 7

// Pin del sensor DHT22
const int PIN_SENSOR_DHT = 4;


// ======================================================
// ⏱️ TIEMPOS DEL CICLO (en milisegundos)
// ======================================================

// Duración del día: 14 horas
const unsigned long DURACION_DIA = 30 * 1000 ;
//14UL * 60 * 60 * 1000;

// Duración de la noche: 13 horas
const unsigned long DURACION_NOCHE = 30 * 1000 ;
//13UL * 60 * 60 * 1000;

// Duración total del ciclo
const unsigned long DURACION_TOTAL_CICLO = DURACION_DIA + DURACION_NOCHE;


// ======================================================
// 🌡️ CONFIGURACIÓN DEL SENSOR
// ======================================================

// Intervalo de lectura del DHT22: 5 minutos
// Intervalo de lectura del DHT22: 1 segundo (para pruebas)
const unsigned long INTERVALO_LECTURA_SENSOR = 1000;

// ======================================================
// 🌡️ UMBRALES DE CLIMA (v0.3.1 - Perfil CBD)
// ======================================================

// Temperatura (Límites y Seguridad)
const float TEMP_LIMITE_ALTA  = 27.0;
const float TEMP_LIMITE_BAJA  = 12.0; // Umbral de frío extremo
const float TEMP_HISTERESIS    = 2.0; // Se apaga a los 25°C / reactiva a los 14°C

// Humedad (Humidificador y Seguridad Extra)
const float HUM_MINIMA_VEGE = 60.0;
const float HUM_MAXIMA_VEGE = 70.0;
const float HUM_CRITICA_ALTA = 75.0; // Disparo de extractor para deshumidificar

// ======================================================
// 🔄 CICLOS DE ACTUADORES (en milisegundos)
// ======================================================

// Extractor (Renovación de aire periódica) - TIEMPOS ACELERADOS PARA PRUEBA
const unsigned long DURACION_ON_EXTRACTOR  = 10 * 1000; // 10 seg
const unsigned long DURACION_OFF_EXTRACTOR = 30 * 1000; // 30 seg

// Ventiladores (Ciclos cortos día/noche)
const unsigned long VENT_ON_DIA    = 5 * 1000; 
const unsigned long VENT_OFF_DIA   = 5 * 1000;
const unsigned long VENT_ON_NOCHE  = 2 * 1000;
const unsigned long VENT_OFF_NOCHE = 10 * 1000;

// ======================================================
// 🖥️ CONFIGURACIÓN DE REPORTE SERIAL
// ======================================================

// Intervalo de reporte por Serial: 10 segundos
const unsigned long INTERVALO_REPORTE_SERIAL = 10000;


// ======================================================
// 🐕 WATCHDOG
// ======================================================

// Tiempo máximo sin respuesta antes de reinicio (segundos)
const int WATCHDOG_TIMEOUT = 10;
