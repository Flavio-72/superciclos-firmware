#include "control_reles.h"
#include "configuracion.h"
#include "gestor_sensor_dht.h"
#include <Arduino.h>

// Variables internas para el control del ventilador
// Variables internas para el control de ciclos
static unsigned long ultimoCambioVentilador = 0;
static bool estadoVentilador = false;

static unsigned long ultimoCambioExtractor = 0;
static bool estadoExtractor = false;

static bool estadoHumidificador = false;

// Variable global que contiene el estado de los 8 relés (Bits 0-7)
static uint8_t byteEstadoSalidas = 0;

void aplicarEstadoSalidas(uint8_t byteEstado) {
    byteEstadoSalidas = byteEstado;
    const int PINES[] = {
        PIN_LUZ, PIN_VENTILADOR, PIN_EXTRACTOR, PIN_HUMIDIFICADOR, 
        PIN_BOMBA_1, PIN_BOMBA_2, PIN_RESERVA_1, PIN_RESERVA_2
    };
    for (int i = 0; i < 8; i++) {
        bool prendido = (byteEstado & (1 << i));
        digitalWrite(PINES[i], prendido ? HIGH : LOW);
    }
}

void inicializarReles() {
    const int PINES_DE_RELE[] = {
        PIN_LUZ, PIN_VENTILADOR, PIN_EXTRACTOR, PIN_HUMIDIFICADOR, 
        PIN_BOMBA_1, PIN_BOMBA_2, PIN_RESERVA_1, PIN_RESERVA_2
    };
    for (int i = 0; i < 8; i++) {
        pinMode(PINES_DE_RELE[i], OUTPUT);
        digitalWrite(PINES_DE_RELE[i], LOW);
    }
}
void actualizarReles(EstadoSistema estado) {
    unsigned long ahora = millis();
    float temp = obtenerUltimaTemperaturaDHT();
    float hum = obtenerUltimaHumedadDHT();

    // Variable local para construir el nuevo estado
    uint8_t nuevoByteEstado = 0;

    // 1. LÓGICA DE LA LUZ (Bit 0)
    if (estado == ESTADO_DIA) {
        nuevoByteEstado |= (1 << BIT_LUZ);
    }

    // 2. LÓGICA DEL VENTILADOR (Bit 1) - Ciclos cortos y Seguridad
    unsigned long tVentOn  = (estado == ESTADO_DIA) ? VENT_ON_DIA : VENT_ON_NOCHE;
    unsigned long tVentOff = (estado == ESTADO_DIA) ? VENT_OFF_DIA : VENT_OFF_NOCHE;

    bool frioExtremo = (!isnan(temp) && temp < TEMP_LIMITE_BAJA);
    bool calorExtremo = (!isnan(temp) && temp > TEMP_LIMITE_ALTA);

    if (calorExtremo) {
        estadoVentilador = true; // Máximo movimiento
    } else if (frioExtremo && estado == ESTADO_NOCHE) {
        estadoVentilador = false; // Suspensión total en frío por la noche
    } else {
        // En frío de día, reducimos frecuencia a la mitad (ON/2)
        unsigned long duracionOnReal = (frioExtremo && estado == ESTADO_DIA) ? (tVentOn / 2) : tVentOn;
        unsigned long intVent = estadoVentilador ? duracionOnReal : tVentOff;
        
        if (ahora - ultimoCambioVentilador >= intVent) {
            estadoVentilador = !estadoVentilador;
            ultimoCambioVentilador = ahora;
        }
    }
    if (estadoVentilador) nuevoByteEstado |= (1 << BIT_VENTILADOR);

    // 3. LÓGICA DEL EXTRACTOR (Bit 2) - Ciclos largos y Seguridad
    bool condicionCritica = calorExtremo || (!isnan(hum) && hum > HUM_CRITICA_ALTA);

    if (condicionCritica) {
        estadoExtractor = true;
    } else if (frioExtremo) {
        estadoExtractor = false; // Suspensión total por frío (protección térmica)
    } else if (!isnan(temp) && temp < (TEMP_LIMITE_ALTA - TEMP_HISTERESIS)) {
        unsigned long intExt = estadoExtractor ? DURACION_ON_EXTRACTOR : DURACION_OFF_EXTRACTOR;
        if (ahora - ultimoCambioExtractor >= intExt) {
            estadoExtractor = !estadoExtractor;
            ultimoCambioExtractor = ahora;
        }
    }
    if (estadoExtractor) nuevoByteEstado |= (1 << BIT_EXTRACTOR);

    // 4. LÓGICA DEL HUMIDIFICADOR (Bit 3) - Umbrales CBD
    if (!isnan(hum)) {
        if (hum < HUM_MINIMA_VEGE) estadoHumidificador = true;
        if (hum > HUM_MAXIMA_VEGE) estadoHumidificador = false;
    }
    if (estadoHumidificador) nuevoByteEstado |= (1 << BIT_HUMIDIFICADOR);

    // 5. APLICAR TODO
    aplicarEstadoSalidas(nuevoByteEstado);
}
