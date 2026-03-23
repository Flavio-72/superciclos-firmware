# Implementación del Sensor DHT22 (v0.2 - Temperatura y Humedad)

Este capítulo documenta la integración exitosa del sensor DHT22 al proyecto **Superciclos** de manera asíncrona y no bloqueante.

## 1. Conexión de Hardware
El DHT22 es un sensor digital de humedad y temperatura relativo. Opera correctamente a 3.3V y se conecta de la siguiente forma a la placa ESP32 DevKit V1:

* **Pin 1 (VCC):** Asegurado a 3.3V del ESP32.
* **Pin 2 (DATA):** Conectado al GPIO 4 (`PIN_SENSOR_DHT` definido en `configuracion.h`).
* **Pin 3 (NC):** No conectado.
* **Pin 4 (GND):** Al GND general del sistema.

**Resistor Pull-Up:** Se instaló obligatoriamente una resistencia de 10kΩ haciendo un "puente" entre el **Pin 1 (VCC)** y el **Pin 2 (DATA)**. Esto asegura una lectura estable mediante el estado ALTO por defecto de la línea de datos. Si no se provee esta resistencia (o hay falso contacto), el sensor enviará información basura y la librería retornará valores iterativos `NaN` ("Not a Number"). 
*Importante no alimentar el Pull-Up o el VCC del sensor a 5V si el ESP32 no cuenta con un conversor lógico en su GPIO, para evitar el desgaste o quemado del pin físico en la ESP32.*

## 2. Refactorización de Arquitectura (Código)

Se implementó el patrón de diseño estandarizado del proyecto ("Gestores Módulares").

### Archivos Creados/Modificados:
* **`gestor_sensor_dht.h` / `.cpp`:** Encapsula toda la lógica cruda de la librería Adafruit para el DHT. Posee instancias dedicadas al control del tiempo usando `millis()` internamente, sin requerir `delay()`.
* **`principal.cpp`:** Mantuvimos el bucle (`loop`) extremadamente limpio invocando recurrentemente `actualizarSensorDHT()`. El gestor del sensor evalúa internamente (sin bloquear al ciclo del ventilador o días) si ya es el momento de leer físicamente el sensor según la configuración en milisegundos.
* **`reporte_serial.cpp`:** Agregado para imprimir las últimas variables estáticas leídas de temperatura y humedad en la misma frecuencia que los ciclos del programa, manejando el posible error con la función `isnan()` (imprimiendo "Err" si existe falla).

## 3. Comportamiento en Monitor Serial
El formato de reporte ha quedado integrado al control de estado sin perder la información anterior, logrando una vista panorámica:

`[ESTADO: DIA] [VENTILADOR: ENCENDIDO] [CICLOS: 1] [TEMP: 24.50 C] [HUM: 50.20 %]`

## 4. Notas para futuros sensores
Se optó deliberadamente por nombrar el módulo e interfaces como "_dht" explícitamente (`inicializarSensorDHT()`, `gestor_sensor_dht.h`), permitiendo a futuro agregar componentes de medición de la misma naturaleza (ej: luz ambiental con una fotorresistencia) en módulos segregados (`gestor_sensor_luz`).
