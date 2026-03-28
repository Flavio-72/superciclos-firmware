# Módulo: Reporte Serial

Este módulo proporciona una interfaz de salida de datos a través del puerto serie USB para supervisar el funcionamiento del sistema en tiempo real.

## 🧠 Características Principales

1. **Monitoreo Local:** Informa el estado del sistema, el ventilador, los ciclos y los parámetros ambientales.
2. **Intervalo Configurable:** El reporte se envía periódicamente según un intervalo definido sin interrumpir la ejecución del loop.
3. **Formato Panorámico:** Los datos se presentan en una sola línea para facilitar su lectura en el monitor serial.

   Ejemplo: `[ESTADO: DIA] [VENTILADOR: ENCENDIDO] [CICLOS: 1] [TEMP: 24.50 C] [HUM: 50.20 %]`

## 📂 Archivos Involucrados
- `src/reporte_serial.cpp`
- `include/reporte_serial.h`

## ⚙️ Configuración Relacionada
- `monitor_speed = 115200` (En `platformio.ini`).
- `INTERVALO_REPORTE_SERIAL`: Definido en `configuracion.h` (10 segundos por defecto).

---
**Superciclos Firmware Team**
