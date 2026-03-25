#include <Arduino.h>

// Módulos del sistema
#include "control_reles.h"
#include "gestor_sensor_dht.h"
#include "gestor_tiempo.h"
#include "maquina_estados.h"
#include "reporte_serial.h"

// ======================================================
// SETUP
// ======================================================

void setup() {
  
  // Pequeña pausa de 2 segundos para estabilizar la energía y la conexión USB
  // antes de prender la antena de Bluetooth que consume mucha corriente.
  delay(2000);

  // Inicializamos comunicación serial (USB y Bluetooth)
  inicializarSerial();

  // Inicialización de módulos
  inicializarTiempo();
  inicializarEstados();
  inicializarReles();
  inicializarSensorDHT();
}

// ======================================================
// LOOP PRINCIPAL
// ======================================================

void loop() {

  // 1. Actualizar tiempo del sistema
  actualizarTiempo();

  // 2. Actualizar estado en función del tiempo
  actualizarEstados();

  // 3. Obtener estado actual
  EstadoSistema estado = obtenerEstadoActual();

  // 4. Actuar en base al estado
  actualizarReles(estado);

  // Llamar a la función de reporte serial
  actualizarReporteSerial(estado);

  // 5. Actualizar lecturas del sensor
  actualizarSensorDHT();
}
