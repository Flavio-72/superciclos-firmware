#include "reporte_serial.h"
#include "gestor_tiempo.h"
#include "configuracion.h"
#include "gestor_sensor_dht.h"
#include <Arduino.h>

// Control de tiempo de reporte
static unsigned long ultimoReporte = 0;

void inicializarSerial() {
    Serial.begin(115200);
}

void actualizarReporteSerial(EstadoSistema estado) {

    unsigned long ahora = millis();

    if (ahora - ultimoReporte >= INTERVALO_REPORTE_SERIAL) {

        ultimoReporte = ahora;

        // Texto de estado
        const char* textoEstado = (estado == ESTADO_DIA) ? "DIA" : "NOCHE";

        // Estado del ventilador
        const char* estadoVentilador = (digitalRead(PIN_VENTILADOR) == HIGH) ? "ENCENDIDO" : "APAGADO";

        Serial.print("Estado: ");
        Serial.print(textoEstado);
        Serial.print("  |  ");

        Serial.print("Ventilador: ");
        Serial.print(estadoVentilador);
        Serial.print("  |  ");

        Serial.print("Ciclos: ");
        Serial.print(obtenerCantidadCiclos());
        Serial.print("  |  ");
        
        Serial.print("Temp: ");
        float temp = obtenerUltimaTemperaturaDHT();
        if (isnan(temp)) {
            Serial.print("Err");
        } else {
            Serial.print(temp, 1); // 1 decimal para que sea más limpio
        }
        Serial.print(" °C  |  ");

        Serial.print("Humedad: ");
        float hum = obtenerUltimaHumedadDHT();
        if (isnan(hum)) {
            Serial.print("Err");
        } else {
            Serial.print(hum, 1);
        }
        Serial.println(" %");
    }
}
