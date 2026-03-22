#include "control_reles.h"
#include "configuracion.h"
#include <Arduino.h>

// Variables internas para el control del ventilador
static unsigned long ultimoCambioVentilador = 0;
static bool estadoVentilador = false;

void inicializarReles() {
    pinMode(PIN_LUZ, OUTPUT);
    pinMode(PIN_VENTILADOR, OUTPUT);
    digitalWrite(PIN_LUZ, LOW);
    digitalWrite(PIN_VENTILADOR, LOW);
}

void actualizarReles(EstadoSistema estado) {
    unsigned long ahora = millis();

    switch (estado) {
        case ESTADO_DIA:
            digitalWrite(PIN_LUZ, HIGH); // Luz encendida durante el día

            // Ventilador: encendido 2 seg cada 5 seg
            if (ahora - ultimoCambioVentilador >= 5000) {
                estadoVentilador = !estadoVentilador;
                digitalWrite(PIN_VENTILADOR, estadoVentilador ? HIGH : LOW);
                ultimoCambioVentilador = ahora;
            }
            break;

        case ESTADO_NOCHE:
            digitalWrite(PIN_LUZ, LOW); // Luz apagada durante la noche

            // Ventilador: encendido 2 seg cada 10 seg
            if (ahora - ultimoCambioVentilador >= (estadoVentilador ? 2000 : 10000)) {
                estadoVentilador = !estadoVentilador;
                digitalWrite(PIN_VENTILADOR, estadoVentilador ? HIGH : LOW);
                ultimoCambioVentilador = ahora;
            }
            break;
    }
}
