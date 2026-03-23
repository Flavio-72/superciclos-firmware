#include <Arduino.h>

// Módulos del sistema
#include "gestor_tiempo.h"
#include "maquina_estados.h"
#include "control_reles.h"
#include "reporte_serial.h"
  #include "gestor_sensor_dht.h"


// ======================================================
// SETUP
// ======================================================

void setup() {

    // Inicializamos comunicación serial (opcional por ahora)
    Serial.begin(115200);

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
