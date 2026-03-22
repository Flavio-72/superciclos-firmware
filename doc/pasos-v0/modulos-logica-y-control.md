Perfecto. Te dejo el contenido listo para copiar.

---

### 📄 Nombre sugerido del archivo

```bash
doc/pasos-v0/02-modulos-logica-y-control.md
```

---

### 📘 Contenido

# Módulos de lógica y control — Superciclos v0

## 🎯 Objetivo de esta etapa

A partir del gestor de tiempo, se incorporan los módulos que transforman el paso del tiempo en comportamiento del sistema.

Se completa la cadena:

**tiempo → estado → acción física**

---

## 🧠 1. Implementación de la máquina de estados

Se crea el módulo `maquina_estados` para desacoplar la lógica del sistema del manejo directo del tiempo.

### Responsabilidad

* Interpretar el tiempo actual
* Definir el estado del sistema

### Estados definidos

* `ESTADO_DIA`
* `ESTADO_NOCHE`

### Funcionamiento

* Consulta al `gestor_tiempo` mediante `esDia()`
* Actualiza el estado solo si hay cambios
* Mantiene el estado actual accesible al resto del sistema

### Decisión importante

Se evita que otros módulos consulten directamente el tiempo.

👉 El sistema debe depender del **estado**, no del tiempo.

---

## 🧩 2. Separación de responsabilidades

Se establece una arquitectura clara:

| Módulo          | Responsabilidad              |
| --------------- | ---------------------------- |
| gestor_tiempo   | mide el paso del tiempo      |
| maquina_estados | define el estado del sistema |
| control_reles   | ejecuta acciones físicas     |

Esta separación permite escalar el sistema sin acoplamientos innecesarios.

---

## 🔌 3. Implementación de control de relés

Se crea el módulo `control_reles`.

### Responsabilidad

* Controlar actuadores físicos
* Traducir estado → acción

### Comportamiento actual

| Estado | Luz | Ventilador |
| ------ | --- | ---------- |
| Día    | ON  | ON         |
| Noche  | OFF | OFF        |

---

## ⚙️ 4. Inicialización segura

Al iniciar el sistema:

* Los pines se configuran como salida
* Todos los relés comienzan en estado apagado

Esto evita activaciones inesperadas.

---

## 🧠 5. Simplificación de nombres

Se adopta convención clara y didáctica para pines:

* `PIN_LUZ`
* `PIN_VENTILADOR`

### Criterio

Los nombres deben indicar **qué representan técnicamente**, no solo el concepto.

---

## ⚠️ 6. Consideración de hardware

Se tiene en cuenta que algunos módulos de relé funcionan en lógica invertida:

* LOW → encendido
* HIGH → apagado

La implementación actual asume lógica estándar (HIGH = encendido), pero queda preparado para ajuste futuro.

---

## 🧭 7. Decisión arquitectónica clave

Se evita mezclar tipos de estado en un mismo `enum`.

Se distinguen conceptualmente:

* Estado del sistema (día/noche)
* Modo del sistema (futuro)
* Estados de error (futuro)

Esto previene complejidad innecesaria.

---

## 📦 Estado actual del sistema

El firmware ya puede:

* Medir el tiempo del ciclo
* Determinar si es día o noche
* Mantener un estado coherente
* Controlar relés en función de ese estado

---

## 🚀 Resultado

Se completa el flujo funcional básico:

```
gestor_tiempo → maquina_estados → control_reles
```

El sistema pasa de ser temporal a ser **reactivo y físico**.

