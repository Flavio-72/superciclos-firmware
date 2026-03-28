# Arquitectura: Flujo Principal (`principal.cpp`)

El archivo `principal.cpp` actúa como el **orquestador central** del sistema, inicializando los módulos y ejecutando el bucle de control no bloqueante.

## 🧠 Rol del Programa Principal
1. **Inicialización:** En el `setup()`, configura la comunicación serial y llama a las funciones de inicio de cada módulo.
2. **Ejecución del Loop:** En el `loop()`, invoca recurrentemente las funciones de actualización de cada módulo.

## 🧭 Flujo Operativo

```text
loop()
  ↓
gestor_tiempo → Acumula tiempo y ciclos.
  ↓
maquina_estados → Decide si es día o noche.
  ↓
control_reles → Ejecuta acciones físicas (luz, ventilación, riego).
  ↓
gestor_sensor_dht → Evalúa y lee temperatura y humedad.
  ↓
reporte_serial → Envía datos al monitor USB.
```

## ⚙️ Características Importantes
- **Sistema No Bloqueante:** No se utiliza `delay()`. Todo el control temporal depende de `millis()`.
- **Interacción entre Módulos:** El `loop()` obtiene el estado actual mediante `obtenerEstadoActual()` y lo pasa como argumento a otros módulos, asegurando una toma de decisiones coherente.
- **Escalabilidad:** La estructura modular permite agregar nuevos sensores o actuadores (como el Datalogger) sin romper el flujo existente.

---
**Superciclos Firmware Team**
