# Módulo: Sensor DHT22 (Temperatura y Humedad)

Este módulo integra el sensor digital DHT22 para medir las condiciones ambientales de manera asíncrona y no bloqueante.

## 🧠 Características Principales

1. **Lectura No Bloqueante:** Utiliza `millis()` para evaluar cuándo realizar la siguiente lectura (por defecto cada 5 minutos), evitando detener el resto del sistema.
2. **Encapsulamiento:** Toda la lógica de la librería `Adafruit_DHT` se maneja dentro del módulo, exponiendo solo funciones de alto nivel.
3. **Manejo de Errores:** Utiliza la función `isnan()` para detectar fallas en el sensor (como desconexiones o falta de resistencia pull-up) e informa el error por Serial.

## 🔌 Conexión de Hardware

| Pin DHT22 | Conexión ESP32 | Función |
| :--- | :--- | :--- |
| **Pin 1 (VCC)** | 3.3V | Alimentación |
| **Pin 2 (DATA)** | GPIO 4 | Línea de datos digital |
| **Pin 3 (NC)** | - | No conectado |
| **Pin 4 (GND)** | GND | Tierra |

> [!IMPORTANT]
> **Resistencia Pull-Up:** Es obligatorio instalar una resistencia de **10kΩ** entre el Pin 1 (VCC) y el Pin 2 (DATA) para asegurar lecturas estables. Sin ella, el sensor enviará valores erróneos (`NaN`).

## 📂 Archivos Involucrados
- `src/gestor_sensor_dht.cpp`
- `include/gestor_sensor_dht.h`

## ⚙️ Configuración Relacionada
- `PIN_SENSOR_DHT`: Definido en `configuracion.h` (GPIO 4 por defecto).
- `INTERVALO_LECTURA_SENSOR`: Tiempo entre lecturas consecutivas.

---
**Superciclos Firmware Team**
