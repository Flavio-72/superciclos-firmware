#include "reporte_serial.h"
#include "configuracion.h"
#include "gestor_sensor_dht.h"
#include "gestor_tiempo.h"
#include <Arduino.h>

// Librerías oficiales para BLE (Bluetooth Low Energy)
#include <BLE2902.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

// Control de tiempo de reporte
static unsigned long ultimoReporte = 0;

// Variables globales para BLE
BLEServer *pServer = NULL;
BLECharacteristic *pTxCharacteristic;
bool deviceConnected = false;
bool oldDeviceConnected = false;

// UUIDs estándar de la industria (Nordic UART Service) para terminales seriales
#define SERVICE_UUID "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

// Clase que detecta cuando el celular se conecta o se desconecta
class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) { deviceConnected = true; };
  void onDisconnect(BLEServer *pServer) { deviceConnected = false; }
};

void inicializarSerial() {
  Serial.begin(115200);

  Serial.println("El dispositivo está iniciando...");

  /*
  // !! BLE DESACTIVADO POR ESTABILIDAD ELÉCTRICA (BROWNOUT) !!
  // Se reactivará cuando tengamos una fuente de alimentación de 2A (Cargador
  Celular).

  // Inicializar la antena BLE
  BLEDevice::init("Superciclos_BLE");
  BLEDevice::setPower(ESP_PWR_LVL_N12);

  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());
  BLEService *pService = pServer->createService(SERVICE_UUID);
  pTxCharacteristic = pService->createCharacteristic(
                    CHARACTERISTIC_UUID_TX,
                    BLECharacteristic::PROPERTY_NOTIFY
                  );
  pTxCharacteristic->addDescriptor(new BLE2902());
  BLECharacteristic * pRxCharacteristic = pService->createCharacteristic(
                     CHARACTERISTIC_UUID_RX,
                    BLECharacteristic::PROPERTY_WRITE
                  );
  pService->start();
  pServer->getAdvertising()->start();
  Serial.println("El dispositivo BLE 'Superciclos_BLE' esta activo...");
  */

  Serial.println("SISTEMA OPERANDO POR MONITOR SERIAL (Muestreo a 1s)");
}

void actualizarReporteSerial(EstadoSistema estado) {

  // Manejar re-conexiones de forma limpia
  if (!deviceConnected && oldDeviceConnected) {
    delay(500);                  // Darle tiempo al Bluetooth para apagarse
    pServer->startAdvertising(); // Reiniciar el anuncio del WiFi para que
                                 // puedas reconectar
    Serial.println("Dispositivo desconectado. Reiniciando antena BLE...");
    oldDeviceConnected = deviceConnected;
  }
  // Si recién se conectó a un nuevo celular
  if (deviceConnected && !oldDeviceConnected) {
    oldDeviceConnected = deviceConnected;
    Serial.println("¡Celular conectado exitosamente por BLE!");
  }

  unsigned long ahora = millis();

  // Entramos al ciclo natural cada 15 segundos
  if (ahora - ultimoReporte >= INTERVALO_REPORTE_SERIAL) {

    ultimoReporte = ahora;

    const char *textoEstado = (estado == ESTADO_DIA) ? "DIA" : "NOCHE";

    // Atrapamos estado de pines
    bool lz = (digitalRead(PIN_LUZ) == HIGH);
    bool vn = (digitalRead(PIN_VENTILADOR) == HIGH);
    bool ex = (digitalRead(PIN_EXTRACTOR) == HIGH);
    bool hm = (digitalRead(PIN_HUMIDIFICADOR) == HIGH);
    bool b1 = (digitalRead(PIN_BOMBA_1) == HIGH);
    bool b2 = (digitalRead(PIN_BOMBA_2) == HIGH);

    float horasApp = (float)ahora / (1000.0 * 60.0 * 60.0);
    float temp = obtenerUltimaTemperaturaDHT();
    float hum = obtenerUltimaHumedadDHT();

    int ciclosCerrados = obtenerCantidadCiclos();
    int diaCultivo = ciclosCerrados + 1;
    int semanaCultivo = (ciclosCerrados / 7) + 1;

    // Re-añadir cálculo de horas para el reporte
    float hDiaProg = (float)DURACION_DIA / (1000.0 * 60.0 * 60.0);
    float hNocProg = (float)DURACION_NOCHE / (1000.0 * 60.0 * 60.0);

    String mensaje = "\n\n\n\n";
    mensaje += "================================================\n";
    mensaje += "   🌿 SUPERCICLOS MICROCLIMA v0.3.1\n";
    mensaje += "================================================\n\n";

    mensaje += " 📅 RANGOS PROGRAMADOS (MODO CRECIMIENTO):\n";
    mensaje += "    Ciclo: " + String(hDiaProg, 1) + "h Día / " +
               String(hNocProg, 1) + "h Noche\n";
    mensaje += "    Límites Temp: " + String(TEMP_LIMITE_BAJA, 0) + " - " +
               String(TEMP_LIMITE_ALTA, 0) + " °C\n";
    mensaje += "    Humedad Obj:  " + String(HUM_MINIMA_VEGE, 0) + " - " +
               String(HUM_MAXIMA_VEGE, 0) + " %\n\n";

    mensaje += " ⏱️ ESTADO DEL CULTIVO:\n";
    mensaje += "    CICLOS COMPLETOS: " + String(ciclosCerrados) +
               " | SEMANA: " + String(semanaCultivo) + "\n";
    mensaje += "    Iluminación: " +
               String(estado == ESTADO_DIA ? "ENCENDIDA" : "APAGADA  ") +
               " | hace: " + String(horasApp, 2) + "h\n";
    mensaje += "    Temperatura: " + (isnan(temp) ? "Error" : String(temp, 1)) +
               " °C\n";
    mensaje += "    Humedad:     " + (isnan(hum) ? "Error" : String(hum, 1)) +
               " %\n\n";

    mensaje += " ⚙️ ESTADO SALIDAS (RELES):\n";
    mensaje += "    Iluminación:    [" +
               String(lz ? "ENCENDIDA" : "APAGADA  ") + "]\n";
    mensaje += "    Ventilación:    [" +
               String(vn ? "ENCENDIDA" : "APAGADA  ") + "]\n";
    mensaje += "    Extracción:     [" +
               String(ex ? "ENCENDIDA" : "APAGADA  ") + "]\n";
    mensaje += "    Humidificación: [" +
               String(hm ? "ENCENDIDA" : "APAGADA  ") + "]\n";
    mensaje += "    Riego 1:        [" +
               String(b1 ? "ENCENDIDO" : "APAGADO  ") + "]\n";
    mensaje += "    Riego 2:        [" +
               String(b2 ? "ENCENDIDO" : "APAGADO  ") + "]\n\n";

    mensaje += "================================================\n\n";

    // 1. Enviar el mensaje por el cable USB
    Serial.print(mensaje);

    // 2. Enviar el mensaje al celular por BLE si hay uno conectado
    if (deviceConnected) {
      // Las librerías BLE exigen enviar el texto crudo en pequeños paquetes
      pTxCharacteristic->setValue(mensaje.c_str());
      pTxCharacteristic->notify();
    }
  }
}
