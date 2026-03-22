# Comunicación Serial y Tiempos de Prueba — Superciclos v0.1

## 🎯 Objetivo de esta etapa

Completar la funcionalidad básica del sistema con un canal de comunicación hacia el usuario y facilitar el desarrollo mediante tiempos reducidos.

---

## 🖥️ 1. Implementación del reporte serial

Se crea el módulo `reporte_serial` para informar el estado del sistema a través del puerto serie.

### Funcionalidades:

- Reporte periódico del estado (día/noche)
- Estado del ventilador
- Cantidad de ciclos completados
- Formato legible y didáctico

### Decisiones de diseño:

- El intervalo de reporte es configurable desde `configuracion.h`
- El reporte solo se envía si ha pasado el tiempo definido (no bloqueante)
- Se utiliza `Serial.print` para máxima compatibilidad

---

## ⏱️ 2. Tiempos de prueba para desarrollo

Para facilitar el testeo y la observación rápida de los ciclos, **los tiempos de día y noche, así como los intervalos de reporte, han sido reducidos temporalmente** en `configuracion.h`.

> **Nota:**  
> Para uso real, ajustar estos valores a los tiempos definitivos (por ejemplo, horas en vez de segundos).

---

## 📦 Estado final de la versión v0.1

- Sistema modular y escalable
- Control de dos relés principales
- Gestión de ciclos día/noche
- Comunicación serial funcional
- Tiempos adaptados para pruebas

---

## 🚀 Próximo paso

Integrar sensores ambientales y ampliar la lógica de control.
