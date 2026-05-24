// ============================================================
//  com::elemental::biblioteca::network::WiFiManager — Implementación
// ============================================================

#include "WiFiManager.h"

#ifdef WIFI_ENABLED

namespace com {
namespace elemental {
namespace biblioteca {
namespace network {

  using namespace com::elemental::principal;

  // ── Constructor ──────────────────────────────────────────────
  WiFiManager::WiFiManager(HardwareSerial &serial3Ref)
    : _esp(serial3Ref) {}

  // ── begin() ──────────────────────────────────────────────────
  bool WiFiManager::begin() {
    _esp.begin(ESP_SERIAL_BAUD);
    delay(500);
    flushESP();

    Serial.println(F("[WiFi] Iniciando ESP-01..."));

    // Verificar comunicación AT
    String resp = sendAT("AT");
    if (resp.indexOf("OK") == -1) {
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
  bool WiFiManager::reconnect() {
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

    if (resp.indexOf("WIFI CONNECTED") != -1) {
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
    if (resp.indexOf("ALREADY CONNECTED") != -1) {
      Serial.println(F("[WiFi] Ya estaba conectado"));
      return true;
    }

    Serial.println(F("[WiFi] ERROR: No se pudo conectar al AP"));
    return false;
  }

  // ── isConnected() ────────────────────────────────────────────
  bool WiFiManager::isConnected() {
    // CAMBIO: 5000 ms en lugar de 2000 ms. El ESP puede tardar más
    // de 2 s en responder AT+CWJAP? si está gestionando el WiFi
    // internamente, causando falsos negativos con el timeout corto.
    String resp = sendAT("AT+CWJAP?", 5000);
    return (resp.indexOf("No AP") == -1 && resp.indexOf("+CWJAP:") != -1);
  }

  // ── getIP() ──────────────────────────────────────────────────
  String WiFiManager::getIP() {
    String resp = sendAT("AT+CIFSR");
    // Buscar STAIP en la respuesta: +CIFSR:STAIP,"192.168.x.x"
    int start = resp.indexOf("STAIP,\"");
    if (start == -1) return "";
    start += 7;
    int end = resp.indexOf("\"", start);
    return resp.substring(start, end);
  }

  // ── sendAT() ─────────────────────────────────────────────────
  // CAMBIO: nuevo parámetro waitFor para capturar terminadores
  // distintos de OK/ERROR/FAIL (principalmente ">" de AT+CIPSEND)
  String WiFiManager::sendAT(const String &cmd,
                              unsigned int  timeoutMs,
                              const String &waitForStr) {
    flushESP();
    _esp.println(cmd);

    String response = "";
    unsigned long start = millis();

    while (millis() - start < timeoutMs) {
      while (_esp.available()) {
        char c = _esp.read();
        response += c;
      }

      // CAMBIO: terminador personalizado tiene prioridad
      if (waitForStr.length() > 0 &&
          response.indexOf(waitForStr) != -1) {
        break;
      }

      // Terminadores estándar AT
      if (response.indexOf("OK")    != -1 ||
          response.indexOf("ERROR") != -1 ||
          response.indexOf("FAIL")  != -1) {
        break;
      }
    }

    Serial.print(F("[AT] >> "));
    Serial.println(cmd);
    Serial.print(F("[AT] << "));
    Serial.println(response);

    return response;
  }

  // ── waitFor() ────────────────────────────────────────────────
  bool WiFiManager::waitFor(const String &target, unsigned int timeoutMs) {
    String buffer = "";
    unsigned long start = millis();
    while (millis() - start < timeoutMs) {
      while (_esp.available()) {
        buffer += (char)_esp.read();
        if (buffer.indexOf(target) != -1) return true;
      }
    }
    return false;
  }

  // ── flushESP() ───────────────────────────────────────────────
  void WiFiManager::flushESP() {
    while (_esp.available()) _esp.read();
  }

} // namespace network
} // namespace biblioteca
} // namespace elemental
} // namespace com

#endif // WIFI_ENABLED
