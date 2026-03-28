# Arquitectura: Lógica y Control del Sistema

Superciclos se basa en una arquitectura modular diseñada para desacoplar el tiempo de la acción física, facilitando el mantenimiento y la escalabilidad del sistema.

## 🧠 Flujo de Información
El sistema completa la cadena: **tiempo → estado → acción física**.

1. **Gestor de Tiempo:** Mide el paso del tiempo.
2. **Máquina de Estados:** Define el estado del sistema (`DIA` o `NOCHE`) basándose en el tiempo.
3. **Control de Relés:** Ejecuta acciones físicas basándose en el estado.

## 👥 Separación de Responsabilidades

| Módulo | Responsabilidad |
| :--- | :--- |
| **gestor_tiempo** | Mide el paso del tiempo y ciclos totales. |
| **maquina_estados** | Define el estado lógico del sistema. |
| **control_reles** | Traduce el estado lógico en señales para los actuadores. |

## ⚙️ Principios de Diseño
- **Independencia del Tiempo:** Los módulos de acción no consultan el reloj, sino el estado del sistema.
- **Acceso Global Controlado:** El estado del sistema es accesible mediante `obtenerEstadoActual()`.
- **Inicialización Segura:** Al iniciar, todos los relés se configuran como apagados para prevenir encendidos accidentales.

---
**Superciclos Firmware Team**
