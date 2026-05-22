// ============================================================
//  com::elemental::biblioteca::network::RestClient — Implementación
// ============================================================

#include "RestClient.h"

#ifdef WIFI_ENABLED

// Alias explícito para evitar problemas de resolución en AVR-GCC
namespace _cfg = com::elemental::principal;

namespace com {
namespace elemental {
namespace biblioteca {
namespace network {

  // ════════════════════════════════════════════════════════════
  //  JsonResponse::getValue
  // ════════════════════════════════════════════════════════════
  String JsonResponse::getValue(const String &key) const {
    // Busca "key": en el JSON (con o sin espacios)
    String search = "\"" + key + "\"";
    int keyIdx = body.indexOf(search);
    if (keyIdx == -1) return "";

    int colonIdx = body.indexOf(":", keyIdx + search.length());
    if (colonIdx == -1) return "";

    // Saltar espacios tras el ':'
    int valueStart = colonIdx + 1;
    while (valueStart < (int)body.length() && body[valueStart] == ' ') {
      valueStart++;
    }

    // Valor String entre comillas
    if (body[valueStart] == '"') {
      int valueEnd = body.indexOf("\"", valueStart + 1);
      return body.substring(valueStart + 1, valueEnd);
    }

    // Valor numérico o booleano (hasta , } o fin)
    int valueEnd = valueStart;
    while (valueEnd < (int)body.length() &&
           body[valueEnd] != ',' &&
           body[valueEnd] != '}' &&
           body[valueEnd] != '\n') {
      valueEnd++;
    }
    return body.substring(valueStart, valueEnd);
  }

  // ════════════════════════════════════════════════════════════
  //  RestClient
  // ════════════════════════════════════════════════════════════

  // ── Constructor ──────────────────────────────────────────────
  RestClient::RestClient(WiFiManager &wifi)
    : _wifi(wifi) {}

  // ── get() ────────────────────────────────────────────────────
  JsonResponse RestClient::get(const String &path) {
    JsonResponse result = { false, 0, "" };

    Serial.print(F("[HTTP] GET "));
    Serial.println(path);

    // Reconectar WiFi si se perdió
    if (!_wifi.isConnected()) {
      Serial.println(F("[HTTP] WiFi caido, reconectando..."));
      if (!_wifi.reconnect()) {
        result.body = "{\"error\":\"wifi_disconnected\"}";
        return result;
      }
    }

    if (!openConnection()) {
      result.body = "{\"error\":\"tcp_connect_failed\"}";
      return result;
    }

    // Construir request HTTP/1.1
    String request = "GET " + path + " HTTP/1.1\r\n";
    request += "Host: ";
    request += _cfg::SERVER_HOST;
    request += "\r\n";
    request += "Accept: application/json\r\n";
    request += "Connection: close\r\n\r\n";

    String response = sendRequest(request);
    closeConnection();

    result.httpCode = parseHttpCode(response);
    result.body     = parseBody(response);
    result.ok       = (result.httpCode == 200);

    Serial.print(F("[HTTP] Code: "));
    Serial.println(result.httpCode);
    Serial.print(F("[HTTP] Body: "));
    Serial.println(result.body);

    return result;
  }

  // ── post() ───────────────────────────────────────────────────
  JsonResponse RestClient::post(const String &path, const String &jsonBody) {
    JsonResponse result = { false, 0, "" };

    Serial.print(F("[HTTP] POST "));
    Serial.println(path);

    if (!_wifi.isConnected()) {
      Serial.println(F("[HTTP] WiFi caido, reconectando..."));
      if (!_wifi.reconnect()) {
        result.body = "{\"error\":\"wifi_disconnected\"}";
        return result;
      }
    }

    if (!openConnection()) {
      result.body = "{\"error\":\"tcp_connect_failed\"}";
      return result;
    }

    // Construir request HTTP/1.1
    String request = "POST " + path + " HTTP/1.1\r\n";
    request += "Host: ";
    request += _cfg::SERVER_HOST;
    request += "\r\n";
    request += "Content-Type: application/json\r\n";
    request += "Accept: application/json\r\n";
    request += "Content-Length: ";
    request += String(jsonBody.length());
    request += "\r\n";
    request += "Connection: close\r\n\r\n";
    request += jsonBody;

    String response = sendRequest(request);
    closeConnection();

    result.httpCode = parseHttpCode(response);
    result.body     = parseBody(response);
    result.ok       = (result.httpCode == 200 || result.httpCode == 201);

    Serial.print(F("[HTTP] Code: "));
    Serial.println(result.httpCode);
    Serial.print(F("[HTTP] Body: "));
    Serial.println(result.body);

    return result;
  }

  // ════════════════════════════════════════════════════════════
  //  MÉTODOS PRIVADOS
  // ════════════════════════════════════════════════════════════

  // ── openConnection() ─────────────────────────────────────────
  bool RestClient::openConnection() {
    String cmd = "AT+CIPSTART=\"TCP\",\"";
    cmd += _cfg::SERVER_HOST;
    cmd += "\",";
    cmd += String(_cfg::SERVER_PORT);

    String resp = _wifi.sendAT(cmd, 8000);

    if (resp.indexOf("CONNECT") != -1 || resp.indexOf("OK") != -1) {
      Serial.println(F("[TCP] Conexion abierta"));
      return true;
    }

    Serial.println(F("[TCP] ERROR al conectar"));
    return false;
  }

  // ── closeConnection() ────────────────────────────────────────
  void RestClient::closeConnection() {
    _wifi.sendAT("AT+CIPCLOSE", 2000);
    Serial.println(F("[TCP] Conexion cerrada"));
  }

  // ── sendRequest() ────────────────────────────────────────────
  String RestClient::sendRequest(const String &httpRequest) {
    // Indicar al ESP cuántos bytes se enviarán
    String sendCmd = "AT+CIPSEND=";
    sendCmd += String(httpRequest.length());

    String resp = _wifi.sendAT(sendCmd, 3000);
    if (resp.indexOf(">") == -1) {
      Serial.println(F("[TCP] ESP no listo para recibir datos"));
      return "";
    }

    // Enviar el HTTP request real
    return _wifi.sendAT(httpRequest, _cfg::HTTP_TIMEOUT_MS);
  }

  // ── parseHttpCode() ──────────────────────────────────────────
  int RestClient::parseHttpCode(const String &response) {
    // Buscar "HTTP/1.1 200" o "HTTP/1.0 200"
    int idx = response.indexOf("HTTP/1.");
    if (idx == -1) return 0;

    idx += 9;  // saltar "HTTP/1.X "
    String code = response.substring(idx, idx + 3);
    return code.toInt();
  }

  // ── parseBody() ──────────────────────────────────────────────
  String RestClient::parseBody(const String &response) {
    // El body JSON comienza después del doble \r\n de los headers
    int sep = response.indexOf("\r\n\r\n");
    if (sep == -1) {
      // Intentar con \n\n como fallback
      sep = response.indexOf("\n\n");
      if (sep == -1) return "";
      return response.substring(sep + 2);
    }
    String body = response.substring(sep + 4);

    // Limpiar caracteres de control del ESP ("+IPD,N:")
    int jsonStart = body.indexOf('{');
    if (jsonStart == -1) jsonStart = body.indexOf('[');
    if (jsonStart > 0) body = body.substring(jsonStart);

    body.trim();
    return body;
  }

} // namespace network
} // namespace biblioteca
} // namespace elemental
} // namespace com

#endif // WIFI_ENABLED
