#pragma once

#include "../../principal/config.h"
#ifdef WIFI_ENABLED

// ============================================================
//  com::elemental::biblioteca::network::WiFiManager
//  Maneja la conexión WiFi del ESP-01 soldado en la
//  Arduino Mega 2560 WiFi via comandos AT por Serial3.
//
//  CAMBIO (patrón Mediator): ahora extiende Colleague.
//  begin() ya coincidía en firma (bool, sin argumentos), así
//  que es un override directo sin cambios internos.
//  update() se deja con el default de Colleague (no-op):
//  sondear isConnected() en cada loop() sería costoso (implica
//  un comando AT+CWJAP? completo), así que la reconexión se
//  sigue manejando bajo demanda dentro de RestClient, como antes.
// ============================================================

#include <Arduino.h>
#include "../../principal/config.h"
#include "../mediator/Colleague.h"

namespace com
{
  namespace elemental
  {
    namespace biblioteca
    {
      namespace network
      {

        class WiFiManager : public com::elemental::biblioteca::mediator::Colleague
        {
        public:
          // serial3Ref: referencia a Serial3 (RX3/TX3 del Mega → ESP-01)
          WiFiManager(HardwareSerial &serial3Ref);

          // Inicializa el ESP-01 y conecta al AP definido en config.h
          bool begin() override;

          bool isConnected();
          bool reconnect();
          String getIP();

          String sendAT(const String &cmd,
                        unsigned int timeoutMs = 2000,
                        const String &waitFor = "");

          HardwareSerial &getSerial() { return _esp; }
          void flushESP();

          bool httpPost(const String &host,
                        int port,
                        const String &path,
                        const String &body,
                        const String &apiKey);

          String hmacSha256(const String &key, const String &data);
          String toHex(uint8_t *buf, uint8_t len);
          String buildHmacData(unsigned long ts,
                               const String &path,
                               const String &body);

          void syncTime(const String &host, int port);
          unsigned long unixNow();

        private:
          unsigned long _unixOffset = 0;
          HardwareSerial &_esp;

          bool waitFor(const String &target, unsigned int timeoutMs);
        };

      } // namespace network
    } // namespace biblioteca
  } // namespace elemental
} // namespace com

#endif // WIFI_ENABLED
