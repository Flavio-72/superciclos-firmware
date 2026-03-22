🚀 9. Implementación del gestor de tiempo

Se implementa el módulo gestor_tiempo, encargado del control temporal del sistema.

Funcionalidades incorporadas:
Acumulación de tiempo usando millis()
Determinación de estado (día / noche)
Conteo de ciclos completos
Manejo de desbordes de tiempo de forma segura
Diseño importante:
Las duraciones de día y noche se definen como variables internas modificables
Se inicializan desde configuracion.h
Permiten futura configuración dinámica (Bluetooth, botones, etc.)

Esto evita depender de valores fijos y prepara el sistema para evolucionar.

Archivos creados:
gestor_tiempo.h
gestor_tiempo.cpp
🧠 10. Decisión de escalabilidad

Se establece como criterio que:

Ningún valor crítico del sistema debe quedar "hardcodeado"
Todo parámetro relevante debe poder modificarse en el futuro

Esto incluye:

duración de día
duración de noche
intervalos de operación
📦 Estado actual del proyecto
Sistema con estructura modular
Configuración centralizada
Gestión de tiempo implementada
Base preparada para interacción futura
🚀 Próximo paso

Implementación de la máquina de estados:

maquina_estados

Permitirá formalizar el comportamiento del sistema y desacoplar la lógica de control.
