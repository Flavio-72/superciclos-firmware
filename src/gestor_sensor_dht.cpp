#include "gestor_sensor_dht.h"
#include "configuracion.h"
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
#include <Arduino.h>

// Instancia del sensor DHT22
static DHT dht(PIN_SENSOR_DHT, DHT22);

// Variables para almacenar las últimas lecturas
static float ultimaTemperatura = NAN;
static float ultimaHumedad = NAN;

// Control de tiempo para lectura del sensor
static unsigned long ultimaLecturaDHT = 0;

// Inicialización del sensor
void inicializarSensorDHT() {
    dht.begin();
}

// Lectura del sensor (controla su propio intervalo de manera no bloqueante)
void actualizarSensorDHT() {
    unsigned long ahora = millis();

    // Solo lee el sensor si pasó el intervalo de tiempo configurado
    if (ahora - ultimaLecturaDHT >= INTERVALO_LECTURA_SENSOR || ultimaLecturaDHT == 0) {
        float h = dht.readHumidity();
        float t = dht.readTemperature();

        // Validar lecturas
        if (!isnan(h)) ultimaHumedad = h;
        if (!isnan(t)) ultimaTemperatura = t;

        ultimaLecturaDHT = ahora;
    }
}

// Getters para acceder a las últimas lecturas
float obtenerUltimaTemperaturaDHT() {
    return ultimaTemperatura;
}

float obtenerUltimaHumedadDHT() {
    return ultimaHumedad;
}
