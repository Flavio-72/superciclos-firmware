# Registro de Cambios Recientes

Este documento resume los últimos ajustes de configuración y mejoras visuales aplicadas al proyecto.

## 1. Configuración del editor local (`platformio.ini`)
- Se han incorporado banderas de compilación (`build_flags` con `-D PRODUCTION_BUILD`) preparadas para un entorno de producción.
- Se añadió la configuración `compilation_db_includes_toolchain = yes` para ayudar al autocompletado y análisis de código (IntelliSense) del editor VS Code, generando el archivo `compile_commands.json`. Estas configuraciones no afectan el código final grabado en el ESP32.

## 2. Refactorización Menor (`src/principal.cpp`)
- Los `#include` se ordenaron alfabéticamente para mantener el código más organizado y legible.
- Se ajustó la indentación estándar de 4 espacios a 2 espacios dentro de las funciones principales `setup()` y `loop()`.

## 3. Mejoras en Log Serial (`src/reporte_serial.cpp`)
- Se rediseñó el formato de salida por el Monitor Serial para que la lectura de datos sea más amigable.
- Formato anterior: `[ESTADO: DIA] [VENTILADOR: APAGADO] ...`
- Formato actual: `Estado: DIA | Ventilador: APAGADO | ...`
- La visualización de los valores de temperatura y humedad ahora se redondean a **solo 1 decimal**, y se añade el sufijo de unidad correspondiente (`°C` y `%`).

## 4. Archivos ignorados en Git (`.gitignore`)
- Se registraron en el archivo `.gitignore` la carpeta autogenerada `.cache/` y el archivo `compile_commands.json`, ya que son propios del entorno de desarrollo local y no deben compartirse en el repositorio.
- **Seguridad**: Se eliminó un token personal de GitHub (Classic) expuesto por error al final del `.gitignore`.
