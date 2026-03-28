# Mapa de Hardware y Pines (ESP32)

Este documento centraliza la configuración física del sistema Superciclos para consulta rápida y repetibilidad del montaje.

## 🔌 Asignación de Pines (GPIO)

| Componente | Pin ESP32 | Función | Notas |
| :--- | :---: | :--- | :--- |
| **Relé LUZ** | 25 | Salida Digital | Actuador principal día |
| **Relé VENTILADOR** | 26 | Salida Digital | Circulación de aire |
| **Relé EXTRACTOR** | 27 | Salida Digital | Renovación de aire / Seguridad |
| **Relé HUMIDIFICADOR** | 14 | Salida Digital | Control de humedad |
| **Relé BOMBA 1** | 12 | Salida Digital | Riego / Nutrientes |
| **Relé BOMBA 2** | 13 | Salida Digital | Riego / Nutrientes |
| **Relé RESERVA 1** | 15 | Salida Digital | Disponible |
| **Relé RESERVA 2** | 2 | Salida Digital | Disponible (Led Interno en algunos modelos) |
| **Sensor DHT22** | 4 | Entrada Digital | Datos de Temp y Humedad |

## 📡 Buses de Comunicación

### I2C (Libre)
- **SDA:** GPIO 21
- **SCL:** GPIO 22
*Ideal para pantallas OLED o sensores de pH/EC con módulos I2C.*

### SPI (Reservado para Datalogger SD)
- **SCK:** GPIO 18
- **MISO:** GPIO 19
- **MOSI:** GPIO 23
- **CS (Chip Select):** GPIO 5

---

## ⚠️ Notas Eléctricas Importantes

> [!IMPORTANT]
> **Voltaje de Señal:** La ESP32 funciona a **3.3V**. Asegúrate de que tus módulos de relés sean compatibles con este voltaje de disparo o usa un desplazador de nivel si es necesario.

> [!WARNING]
> **Consumo de Corriente:** No alimentes los 8 relés directamente desde el pin de 5V (Vin) de la ESP32 si planeas activarlos todos a la vez. Usa una fuente de poder externa de 5V para los relés y une las tierras (GND).

---
**Superciclos Firmware Team**
