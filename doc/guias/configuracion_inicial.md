# Guía: Configuración Inicial del Proyecto

Este documento describe los pasos para preparar el entorno de desarrollo y la base del firmware de Superciclos.

## 🧱 1. Entorno de Desarrollo
- **VS Code:** Editor principal recomendado.
- **PlatformIO:** Extensión para el desarrollo embebido.
- **Placa:** ESP32 DevKit V1 (Framework: Arduino).

## 🧩 2. Estructura del Proyecto
El proyecto se organiza de forma modular para separar responsabilidades.

| Directorio | Contenido |
| :--- | :--- |
| `src/` | Archivos fuente `.cpp` (Lógica e implementación). |
| `include/` | Cabeceras `.h` (Declaraciones y constantes). |
| `lib/` | Librerías externas (Opcional). |
| `platformio.ini` | Configuración del entorno, dependencias y monitor serial. |

## ⚙️ 3. Configuración Central (`configuracion.h`)
Todas las constantes críticas del sistema se centralizan en este archivo:
- Asignación de **pines GPIO**.
- **Tiempos de ciclo** (Duración de día/noche en milisegundos).
- **Intervalos** de lectura y reporte.
- Umbrales de temperatura y humedad.

## ☁️ 4. Control de Versiones (Git)
- **Repositorio:** Sincronizado local ↔ GitHub.
- **Ramas:** Uso de ramas `feature/` para nuevas funcionalidades y `main` para código estable.
- **Convención de Commits:** Formato de commits educativos para documentar cada paso relevante.

---
**Superciclos Firmware Team**
