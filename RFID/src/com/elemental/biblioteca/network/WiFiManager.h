#pragma once

#include "../../principal/config.h"
#ifdef WIFI_ENABLED

// ============================================================
//  com::elemental::biblioteca::network::WiFiManager
//  Maneja la conexión WiFi del ESP-01 soldado en la
//  Arduino Mega 2560 WiFi via comandos AT por Serial3.
//
//  Flujo AT:
//    AT               → verifica comunicación
//    AT+CWMODE=1      → modo estación (cliente)
//    AT+CWJAP         → conectar al AP
//    AT+CIFSR         → obtener IP asignada
// ============================================================

#include <Arduino.h>
#include "../../principal/config.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace network {

  class WiFiManager {
  public:
    // serial3Ref: referencia a Serial3 (RX3/TX3 del Mega → ESP-01)
    WiFiManager(HardwareSerial &serial3Ref);

    // Inicializa el ESP-01 y conecta al AP definido en config.h
    // Retorna true si la conexión fue exitosa
    bool begin();

    // Retorna true si el ESP-01 reporta conexión activa (AT+CWJAP?)
    bool isConnected();

    // Intenta reconectar si se perdió la conexión
    bool reconnect();

    // Retorna la IP asignada como String (vacío si no hay conexión)
    String getIP();

    // Envía un comando AT y retorna la respuesta completa
    String sendAT(const String &cmd, unsigned int timeoutMs = 2000);

  private:
    HardwareSerial &_esp;

    // Espera hasta encontrar una cadena en la respuesta o timeout
    bool waitFor(const String &target, unsigned int timeoutMs);

    // Limpia el buffer de Serial3
    void flushESP();
  };

} // namespace network
} // namespace biblioteca
} // namespace elemental
} // namespace com

#endif // WIFI_ENABLED
