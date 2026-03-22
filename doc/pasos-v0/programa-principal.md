# 🧠 Rol de `principal.cpp`

Es el **orquestador**:

👉 inicializa módulos
👉 ejecuta el loop
👉 conecta todo

---

# 📄 `src/principal.cpp`

```cpp
#include <Arduino.h>

// Módulos del sistema
#include "gestor_tiempo.h"
#include "maquina_estados.h"
#include "control_reles.h"


// ======================================================
// SETUP
// ======================================================

void setup() {

    // Inicializamos comunicación serial (opcional por ahora)
    Serial.begin(115200);

    // Inicialización de módulos
    inicializarTiempo();
    inicializarEstados();
    inicializarReles();
}


// ======================================================
// LOOP PRINCIPAL
// ======================================================

void loop() {

    // 1. Actualizar tiempo del sistema
    actualizarTiempo();

    // 2. Actualizar estado en función del tiempo
    actualizarEstados();

    // 3. Obtener estado actual
    EstadoSistema estado = obtenerEstadoActual();

    // 4. Actuar en base al estado
    actualizarReles(estado);

    // ⚠️ Sin delay → sistema no bloqueante
}
```

---

# 🧠 Flujo completo ahora

```text
loop()
  ↓
gestor_tiempo → acumula tiempo
  ↓
maquina_estados → decide estado
  ↓
control_reles → ejecuta acción
```

---

# ⚙️ Características importantes

## ✔ Sistema no bloqueante

👉 no usamos `delay()`
👉 todo funciona con `millis()`

---

## ✔ Arquitectura limpia

Cada módulo:

* hace una sola cosa
* no invade responsabilidades

---

## ✔ Escalable

Podés agregar:

* sensores
* serial
* bluetooth
* menús

sin romper lo existente

---

# 🔧 Prueba rápida recomendada

Para ver cambios sin esperar 27 horas 😄

👉 en `configuracion.h` cambiá temporalmente:

```cpp
const unsigned long DURACION_DIA = 10 * 1000;    // 10 segundos
const unsigned long DURACION_NOCHE = 5 * 1000;   // 5 segundos
```

---

# 👀 Qué deberías observar

* luz ON → 10s
* luz OFF → 5s
* ciclo repite

---

# 🧾 Commit recomendado

```bash
git add src/principal.cpp
git commit -m "feat: integra módulos principales en loop (tiempo, estado y control de relés) [educativo]"
git push
```

---

# 🧭 Estado del proyecto ahora

✔ sistema funcional completo
✔ ciclo automático operativo
✔ control físico activo
✔ arquitectura modular

---

# 🚀 Próximo paso lógico

👉 `reporte_serial`

Ahí vas a poder ver:

* estado actual
* ciclos
* tiempos
* temperatura (luego)

