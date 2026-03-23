#include "control_reles.h"
#include "configuracion.h"
#include "gestor_sensor_dht.h"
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
    float temp = obtenerUltimaTemperaturaDHT();

    // Determinar umbrales de seguridad (validando que la lectura no sea NaN)
    bool calorExtremo = (!isnan(temp) && temp > 27.0);
    bool frioExtremo = (!isnan(temp) && temp < 12.0);

    // Si hace calor extremo, el ventilador se enciende fijo (override total)
    if (calorExtremo) {
        if (!estadoVentilador) {
            estadoVentilador = true;
            digitalWrite(PIN_VENTILADOR, HIGH);
        }
        ultimoCambioVentilador = ahora; // Reseteamos el reloj para cuando la temp baje
    } 
    // Comportamiento cíclico habitual (cuando la temp <= 27)
    else {
        // Tiempos por defecto (asumimos pruebas por ahora, luego los mudaremos a configuracion.h)
        unsigned long tiempoOnDia = 5000;
        unsigned long tiempoOffDia = 5000;
        unsigned long tiempoOnNoche = 2000;
        unsigned long tiempoOffNoche = 10000;

        // Si la temp < 12, reducimos la duración de encendido a la mitad
        if (frioExtremo) {
            tiempoOnDia /= 2;
            tiempoOnNoche /= 2;
        }

        switch (estado) {
            case ESTADO_DIA:
                digitalWrite(PIN_LUZ, HIGH);

                // Alternancia de ventilador en el DÍA
                if (ahora - ultimoCambioVentilador >= (estadoVentilador ? tiempoOnDia : tiempoOffDia)) {
                    estadoVentilador = !estadoVentilador;
                    digitalWrite(PIN_VENTILADOR, estadoVentilador ? HIGH : LOW);
                    ultimoCambioVentilador = ahora;
                }
                break;

            case ESTADO_NOCHE:
                digitalWrite(PIN_LUZ, LOW);

                // Alternancia de ventilador en la NOCHE
                if (ahora - ultimoCambioVentilador >= (estadoVentilador ? tiempoOnNoche : tiempoOffNoche)) {
                    estadoVentilador = !estadoVentilador;
                    digitalWrite(PIN_VENTILADOR, estadoVentilador ? HIGH : LOW);
                    ultimoCambioVentilador = ahora;
                }
                break;
        }
    }
}
