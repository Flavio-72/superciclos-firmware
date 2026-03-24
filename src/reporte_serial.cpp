#include "reporte_serial.h"
#include "gestor_tiempo.h"
#include "configuracion.h"
#include "gestor_sensor_dht.h"
#include <Arduino.h>
#include <BluetoothSerial.h> // Librería oficial de ESP32 para Bluetooth Clásico

// Control de tiempo de reporte
static unsigned long ultimoReporte = 0;

// Objeto para manejar el Bluetooth
BluetoothSerial SerialBT;

void inicializarSerial() {
    // Inicializar el puerto serial USB
    Serial.begin(115200);

    // Inicializar el puerto Bluetooth clásico con el nombre "Superciclos_BT"
    // (Este es el nombre visible desde el celular)
    SerialBT.begin("Superciclos_BT"); 
    
    Serial.println("El dispositivo Bluetooth 'Superciclos_BT' ya está listo para emparejarse!");
}

void actualizarReporteSerial(EstadoSistema estado) {

    unsigned long ahora = millis();

    if (ahora - ultimoReporte >= INTERVALO_REPORTE_SERIAL) {

        ultimoReporte = ahora;

        // Texto de estado
        const char* textoEstado = (estado == ESTADO_DIA) ? "DIA" : "NOCHE";

        // Estado del ventilador
        const char* estadoVentilador = (digitalRead(PIN_VENTILADOR) == HIGH) ? "ENCENDIDO" : "APAGADO";

        // Construir el mensaje completo
        String mensaje = "Estado: " + String(textoEstado) + "  |  " +
                         "Ventilador: " + String(estadoVentilador) + "  |  " +
                         "Ciclos: " + String(obtenerCantidadCiclos()) + "  |  ";
        
        float temp = obtenerUltimaTemperaturaDHT();
        if (isnan(temp)) {
            mensaje += "Temp: Err  |  ";
        } else {
            mensaje += "Temp: " + String(temp, 1) + " °C  |  ";
        }

        float hum = obtenerUltimaHumedadDHT();
        if (isnan(hum)) {
            mensaje += "Humedad: Err %";
        } else {
            mensaje += "Humedad: " + String(hum, 1) + " %";
        }

        // Enviar el mensaje por el cable USB (Monitor Serial de la PC)
        Serial.println(mensaje);

        // Enviar el mismo mensaje exactamente al celular conectado por Bluetooth
        if (SerialBT.hasClient()) { 
            // hasClient() comprueba si alguien está conectado con la app en el celular
            SerialBT.println(mensaje);
        }
    }
}
