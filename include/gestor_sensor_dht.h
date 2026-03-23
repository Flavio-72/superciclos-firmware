#pragma once

// Inicializa el sensor DHT22
void inicializarSensorDHT();

// Actualiza las lecturas del sensor (controla su propio intervalo)
void actualizarSensorDHT();

// Devuelve la última temperatura leída (°C)
float obtenerUltimaTemperaturaDHT();

// Devuelve la última humedad leída (%)
float obtenerUltimaHumedadDHT();
