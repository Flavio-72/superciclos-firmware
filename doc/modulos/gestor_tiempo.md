# Módulo: Gestor de Tiempo

Este módulo es el corazón temporal del sistema Superciclos. Se encarga de medir el paso del tiempo y determinar el ciclo actual (día/noche) sin utilizar funciones bloqueantes como `delay()`.

## 🧠 Características Principales

1. **Uso de `millis()`:** Acumula el tiempo transcurrido desde el inicio del sistema.
2. **Ciclos Día/Noche:** Determina el estado actual basándose en las duraciones configuradas.
3. **Conteo de Ciclos:** Mantiene un registro de cuántos ciclos completos (24h o pruebas) han pasado.
4. **Manejo de Desbordes:** Implementa aritmética de tiempo segura para evitar fallos cuando el contador de `millis()` reinicia (cada ~50 días).

## 📂 Archivos Involucrados
- `src/gestor_tiempo.cpp`
- `include/gestor_tiempo.h`

## ⚙️ Configuración Relacionada
Las duraciones se definen en `configuracion.h` mediante:
- `DURACION_DIA`
- `DURACION_NOCHE`

## 🧭 Lógica de Implementación
El módulo evita depender de valores fijos (hardcoding), permitiendo que en el futuro las duraciones se ajusten dinámicamente mediante Bluetooth o una interfaz de usuario.

---
**Superciclos Firmware Team**
