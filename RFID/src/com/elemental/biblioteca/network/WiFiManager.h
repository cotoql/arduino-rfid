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

namespace com
{
  namespace elemental
  {
    namespace biblioteca
    {
      namespace network
      {

        class WiFiManager
        {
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

          // Envía un comando AT y retorna la respuesta completa.
          // waitFor: si se especifica, termina en cuanto aparece esa cadena
          //          además de "OK" / "ERROR" / "FAIL".
          // CAMBIO: parámetro waitFor agregado para capturar ">" de AT+CIPSEND
          String sendAT(const String &cmd,
                        unsigned int timeoutMs = 2000,
                        const String &waitFor = "");

          // Acceso directo al serial para envío de datos crudos post-">"
          // CAMBIO: expuesto como público para que RestClient pueda escribir
          //         el payload HTTP directamente sin pasar por sendAT()
          HardwareSerial &getSerial() { return _esp; }

          // Limpia el buffer de Serial3
          // CAMBIO: movido a public para que RestClient pueda limpiar antes
          //         de leer la respuesta HTTP cruda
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
        // ── Time sync ────────────────────────────────────────────────
        void syncTime(const String &host, int port);
        unsigned long unixNow();

        private:
          unsigned long _unixOffset = 0;          HardwareSerial &_esp;

          // Espera hasta encontrar una cadena en la respuesta o timeout
          bool waitFor(const String &target, unsigned int timeoutMs);
        

        
        };

      } // namespace network
    } // namespace biblioteca
  } // namespace elemental
} // namespace com

#endif // WIFI_ENABLED
