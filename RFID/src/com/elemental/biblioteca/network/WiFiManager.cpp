// ============================================================
//  com::elemental::biblioteca::network::WiFiManager — Implementación
// ============================================================

#include "WiFiManager.h"
#include <sha/sha256.h> 

#ifdef WIFI_ENABLED

namespace com
{
  namespace elemental
  {
    namespace biblioteca
    {
      namespace network
      {

        using namespace com::elemental::principal;

        // ── Constructor ──────────────────────────────────────────────
        WiFiManager::WiFiManager(HardwareSerial &serial3Ref)
            : _esp(serial3Ref) {}

        // ── begin() ──────────────────────────────────────────────────
        bool WiFiManager::begin()
        {
          _esp.begin(ESP_SERIAL_BAUD);
          delay(500);
          flushESP();

          Serial.println(F("[WiFi] Iniciando ESP-01..."));

          // Verificar comunicación AT
          String resp = sendAT("AT");
          if (resp.indexOf("OK") == -1)
          {
            Serial.println(F("[WiFi] ERROR: ESP-01 no responde"));
            return false;
          }
          Serial.println(F("[WiFi] ESP-01 detectado"));

          // Modo estación
          sendAT("AT+CWMODE=1");
          delay(500);

          // Desconectar AP anterior
          sendAT("AT+CWQAP");
          delay(500);

          // CAMBIO: flushESP() extra para descartar el "OK" del CWQAP
          // que podría contaminar la verificación de CWJAP en reconnect()
          flushESP();

          return reconnect();
        }

        // ── reconnect() ──────────────────────────────────────────────
        bool WiFiManager::reconnect()
        {
          Serial.print(F("[WiFi] Conectando a: "));
          Serial.println(WIFI_SSID);

          String cmd = "AT+CWJAP=\"";
          cmd += WIFI_SSID;
          cmd += "\",\"";
          cmd += WIFI_PASSWORD;
          cmd += "\"";

          // CAMBIO: esperamos explícitamente "WIFI CONNECTED" o "FAIL"
          // en lugar de "OK" genérico que podía venir de comandos anteriores
          String resp = sendAT(cmd, 20000, "WIFI CONNECTED");

          if (resp.indexOf("WIFI CONNECTED") != -1)
          {
            // Esperar a que el DHCP asigne IP (llega como "WIFI GOT IP")
            waitFor("GOT IP", 5000);
            Serial.println(F("[WiFi] Conectado!"));
            Serial.print(F("[WiFi] IP: "));
            Serial.println(getIP());
            return true;
          }

          // CAMBIO: detectar "ALREADY CONNECTED" — ocurre cuando isConnected()
          // dio falso negativo pero el ESP sí estaba conectado, y entonces
          // reconnect() lanza AT+CWJAP sobre una conexión ya activa.
          if (resp.indexOf("ALREADY CONNECTED") != -1)
          {
            Serial.println(F("[WiFi] Ya estaba conectado"));
            return true;
          }

          Serial.println(F("[WiFi] ERROR: No se pudo conectar al AP"));
          return false;
        }

        // ── isConnected() ────────────────────────────────────────────
        bool WiFiManager::isConnected()
        {
          // CAMBIO: 5000 ms en lugar de 2000 ms. El ESP puede tardar más
          // de 2 s en responder AT+CWJAP? si está gestionando el WiFi
          // internamente, causando falsos negativos con el timeout corto.
          String resp = sendAT("AT+CWJAP?", 5000);
          return (resp.indexOf("No AP") == -1 && resp.indexOf("+CWJAP:") != -1);
        }

        // ── getIP() ──────────────────────────────────────────────────
        String WiFiManager::getIP()
        {
          String resp = sendAT("AT+CIFSR");
          // Buscar STAIP en la respuesta: +CIFSR:STAIP,"192.168.x.x"
          int start = resp.indexOf("STAIP,\"");
          if (start == -1)
            return "";
          start += 7;
          int end = resp.indexOf("\"", start);
          return resp.substring(start, end);
        }

        // ── sendAT() ─────────────────────────────────────────────────
        // CAMBIO: nuevo parámetro waitFor para capturar terminadores
        // distintos de OK/ERROR/FAIL (principalmente ">" de AT+CIPSEND)
        String WiFiManager::sendAT(const String &cmd,
                                   unsigned int timeoutMs,
                                   const String &waitForStr)
        {
          flushESP();
          _esp.println(cmd);

          String response = "";
          unsigned long start = millis();

          while (millis() - start < timeoutMs)
          {
            while (_esp.available())
            {
              char c = _esp.read();
              response += c;
            }

          // Terminadores estándar AT — solo si no hay waitForStr específico
          if (waitForStr.length() == 0) {
            if (response.indexOf("OK")    != -1 ||
                response.indexOf("ERROR") != -1 ||
                response.indexOf("FAIL")  != -1) {
              break;
            }
          } else {
            // Con waitForStr, solo salir cuando aparece el target
            if (response.indexOf(waitForStr) != -1) {
              break;
            }
          }
          }

          Serial.print(F("[AT] >> "));
          Serial.println(cmd);
          Serial.print(F("[AT] << "));
          Serial.println(response);

          return response;
        }

        // ── waitFor() ────────────────────────────────────────────────
        bool WiFiManager::waitFor(const String &target, unsigned int timeoutMs)
        {
          String buffer = "";
          unsigned long start = millis();
          while (millis() - start < timeoutMs)
          {
            while (_esp.available())
            {
              buffer += (char)_esp.read();
              if (buffer.indexOf(target) != -1)
                return true;
            }
          }
          return false;
        }

        // ── flushESP() ───────────────────────────────────────────────
        void WiFiManager::flushESP()
        {
          while (_esp.available())
            _esp.read();
        }

        // ── toHex() ──────────────────────────────────────────────────
        String WiFiManager::toHex(uint8_t *buf, uint8_t len)
        {
          String result = "";
          for (uint8_t i = 0; i < len; i++)
          {
            if (buf[i] < 0x10)
              result += "0";
            result += String(buf[i], HEX);
          }
          return result;
        }

        // ── hmacSha256() ─────────────────────────────────────────────
        String WiFiManager::hmacSha256(const String &key, const String &data)
        {
          Sha256.initHmac((uint8_t *)key.c_str(), key.length());
          Sha256.print(data);
          return toHex(Sha256.resultHmac(), 32);
        }

        // ── buildHmacData() ──────────────────────────────────────────
        // Construye el string que firma Arduino y que el servidor reconstruye:
        // "<timestamp><path><body>"
        String WiFiManager::buildHmacData(unsigned long ts,
                                          const String &path,
                                          const String &body)
        {
          return String(ts) + path + body;
        }

        // ── httpPost() ───────────────────────────────────────────────
        bool WiFiManager::httpPost(const String &host,
                                   int port,
                                   const String &path,
                                   const String &body,
                                   const String &apiKey)
        {

          // 1. Timestamp — millis()/1000 es relativo, no Unix real.
          //    Suficiente por ahora; reemplazar con NTP más adelante.
          //unsigned long ts = millis() / 1000;
          unsigned long ts = unixNow();

          // 2. Firma HMAC
          String data = buildHmacData(ts, path, body);
          String signature = hmacSha256(apiKey, data);

          // 3. Abrir conexión TCP
          String openCmd = "AT+CIPSTART=\"TCP\",\"" + host + "\"," + String(port);
          String resp = sendAT(openCmd, 10000, "CONNECT");

          if (resp.indexOf("CONNECT") == -1 &&
              resp.indexOf("ALREADY CONNECT") == -1)
          {
            Serial.println(F("[HTTP] ERROR: no se pudo abrir TCP"));
            return false;
          }

          // 4. Construir request HTTP
          String request = "";
          request += "POST " + path + " HTTP/1.1\r\n";
          request += "Host: " + host + "\r\n";
          request += "Content-Type: application/json\r\n";
          request += "X-Timestamp: " + String(ts) + "\r\n";
          request += "X-Signature: " + signature + "\r\n";
          request += "Content-Length: " + String(body.length()) + "\r\n";
          request += "Connection: close\r\n";
          request += "\r\n";
          request += body;

          // 5. Enviar con AT+CIPSEND
          String sendCmd = "AT+CIPSEND=" + String(request.length());
          String prompt = sendAT(sendCmd, 3000, ">");

          if (prompt.indexOf(">") == -1)
          {
            Serial.println(F("[HTTP] ERROR: no llegó prompt '>'"));
            sendAT("AT+CIPCLOSE");
            return false;
          }

          _esp.print(request);

          // 6. Esperar respuesta HTTP
          String httpResp = "";
          unsigned long start = millis();
          while (millis() - start < 8000)
          {
            while (_esp.available())
            {
              httpResp += (char)_esp.read();
            }
            if (httpResp.indexOf("CLOSED") != -1)
              break;
          }

          Serial.print(F("[HTTP] Respuesta: "));
          Serial.println(httpResp);

          // 7. Verificar HTTP 200
          return httpResp.indexOf("200 OK") != -1;
        }

      // ── syncTime() ───────────────────────────────────────────────
      void WiFiManager::syncTime(const String &host, int port)
      {
        String openCmd = "AT+CIPSTART=\"TCP\",\"" + host + "\"," + String(port);
        String resp = sendAT(openCmd, 10000, "CONNECT");
        if (resp.indexOf("CONNECT") == -1) {
          Serial.println(F("[NTP] ERROR: no se pudo conectar"));
          return;
        }

        String request = "GET /api/time HTTP/1.1\r\n";
        request += "Host: " + host + "\r\n";
        request += "Connection: close\r\n\r\n";

        String sendCmd = "AT+CIPSEND=" + String(request.length());
        String prompt = sendAT(sendCmd, 3000, ">");
        if (prompt.indexOf(">") == -1) { sendAT("AT+CIPCLOSE"); return; }

        _esp.print(request);

        String httpResp = "";
        unsigned long start = millis();
        while (millis() - start < 5000) {
          while (_esp.available()) httpResp += (char)_esp.read();
          if (httpResp.indexOf("CLOSED") != -1) break;
        }

        // Parsear {"t":1750000000}
        int idx = httpResp.indexOf("\"t\":");
        if (idx != -1) {
          unsigned long serverTs = httpResp.substring(idx + 4).toInt();
          _unixOffset = serverTs - (millis() / 1000);
          Serial.print(F("[NTP] Sincronizado. Unix offset: "));
          Serial.println(_unixOffset);
        } else {
          Serial.println(F("[NTP] ERROR: no se pudo parsear timestamp"));
        }
      }

      // ── unixNow() ────────────────────────────────────────────────
      unsigned long WiFiManager::unixNow()
      {
        return _unixOffset + (millis() / 1000);
      }





      } // namespace network
    } // namespace biblioteca
  } // namespace elemental
} // namespace com

#endif // WIFI_ENABLED
