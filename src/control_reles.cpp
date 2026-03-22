#include "control_reles.h"
#include "configuracion.h"
#include <Arduino.h>

// ======================================================
// INICIALIZACIÓN
// ======================================================

void inicializarReles() {

    // Configuramos los pines como salida
    pinMode(PIN_LUZ, OUTPUT);
    pinMode(PIN_VENTILADOR, OUTPUT);

    // Estado inicial seguro (apagado)
    digitalWrite(PIN_LUZ, LOW);
    digitalWrite(PIN_VENTILADOR, LOW);
}


// ======================================================
// ACTUALIZACIÓN SEGÚN ESTADO
// ======================================================

void actualizarReles(EstadoSistema estado) {

    switch (estado) {

        case ESTADO_DIA:
            // Durante el día:
            // - Luz encendida
            // - Ventilador encendido
            digitalWrite(PIN_LUZ, HIGH);
            digitalWrite(PIN_VENTILADOR, HIGH);
            break;

        case ESTADO_NOCHE:
            // Durante la noche:
            // - Luz apagada
            // - Ventilador apagado (ajustable en el futuro)
            digitalWrite(PIN_LUZ, LOW);
            digitalWrite(PIN_VENTILADOR, LOW);
            break;
    }
}