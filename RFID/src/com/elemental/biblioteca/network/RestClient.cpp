// ============================================================
//  com::elemental::biblioteca::network::RestClient — Implementación
// ============================================================

#include "RestClient.h"
#include "../utils/SerialUtils.h"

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

    String connErr = ensureConnection();
    if (connErr.length()) {
      result.body = "{\"error\":\"" + connErr + "\"}";
      return result;
    }

    // Construir request HTTP/1.1
    // unsigned long ts = millis() / 1000; 
    unsigned long ts = _wifi.unixNow();  // reemplazar con NTP a futuro
    String apiKey    = String(_cfg::API_KEY);
    String hmacData  = String(ts) + path + "";  // body vacío en GET
    String signature = _wifi.hmacSha256(apiKey, hmacData);

    String request = "GET " + path + " HTTP/1.1\r\n";
    request += "Host: ";
    request += _cfg::SERVER_HOST;
    request += "\r\n";
    request += "Accept: application/json\r\n";
    request += "X-Timestamp: " + String(ts) + "\r\n";
    request += "X-Signature: " + signature  + "\r\n";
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

  JsonResponse RestClient::post(const String &path, const String &jsonBody) {
  unsigned long t0 = millis();
  JsonResponse result = { false, 0, "" };

  com::elemental::biblioteca::utils::printFreeRam(); // <- DEBUG temporal

  Serial.print(F("[HTTP] POST "));
  Serial.println(path);

  unsigned long tConnect = millis();
  String connErr = ensureConnection();
  if (connErr.length()) {
    Serial.print(F("[T] ensureConnection FALLÓ en: "));
    Serial.println(millis() - tConnect);
    result.body = "{\"error\":\"" + connErr + "\"}";
    return result;
  }
  Serial.print(F("[T] ensureConnection OK en: "));
  Serial.println(millis() - tConnect);

  // ── HMAC ────────────────────────────────────────────────────
  unsigned long tHmac = millis();
  unsigned long ts  = _wifi.unixNow();
  String apiKey     = String(_cfg::API_KEY);
  String hmacData   = String(ts) + path + jsonBody;
  String signature  = _wifi.hmacSha256(apiKey, hmacData);
  Serial.print(F("[T] HMAC: "));
  Serial.println(millis() - tHmac);

  String request = "POST " + path + " HTTP/1.1\r\n";
  request += "Host: ";
  request += _cfg::SERVER_HOST;
  request += "\r\n";
  request += "Content-Type: application/json\r\n";
  request += "Accept: application/json\r\n";
  request += "X-Timestamp: " + String(ts) + "\r\n";
  request += "X-Signature: " + signature  + "\r\n";
  request += "Content-Length: ";
  request += String(jsonBody.length());
  request += "\r\n";
  request += "Connection: close\r\n\r\n";
  request += jsonBody;

  unsigned long tSend = millis();
  String response = sendRequest(request);
  Serial.print(F("[T] sendRequest: "));
  Serial.println(millis() - tSend);

  unsigned long tClose = millis();
  closeConnection();
  Serial.print(F("[T] closeConnection: "));
  Serial.println(millis() - tClose);

  result.httpCode = parseHttpCode(response);
  result.body     = parseBody(response);
  result.ok       = (result.httpCode == 200 || result.httpCode == 201);

  Serial.print(F("[T] TOTAL post(): "));
  Serial.println(millis() - t0);

  com::elemental::biblioteca::utils::printFreeRam(); // <- DEBUG temporal

  Serial.print(F("[HTTP] Code: "));
  Serial.println(result.httpCode);
  Serial.print(F("[HTTP] Body: "));
  Serial.println(result.body);

  return result;
}

  // ════════════════════════════════════════════════════════════
  //  MÉTODOS PRIVADOS
  // ════════════════════════════════════════════════════════════

  // ── ensureConnection() ───────────────────────────────────────
  // Un solo punto de verdad para "abrir TCP, y si falla, verificar/
  // reconectar WiFi y reintentar UNA vez". Antes get() y post() tenían
  // cada uno su propia copia de esta lógica (y la de post() reintentaba
  // una tercera vez de forma incondicional incluso si el 2do intento ya
  // había funcionado, cerrando y reabriendo la conexión sin necesidad).
  String RestClient::ensureConnection() {
    // Intento directo: AT+CWJAP? es lento y propenso a falsos negativos
    // (buffer vacío si el ESP está ocupado), así que no se verifica el
    // WiFi de entrada, solo si el primer intento de TCP falla.
    if (openConnection()) {
      return "";
    }

    Serial.println(F("[HTTP] TCP fallido, verificando WiFi..."));

    if (!_wifi.isConnected()) {
      Serial.println(F("[HTTP] WiFi caido, reconectando..."));
      if (!_wifi.reconnect()) {
        return "wifi_disconnected";
      }
    }

    // Un único reintento de TCP tras confirmar/restablecer el WiFi.
    if (!openConnection()) {
      return "tcp_connect_failed";
    }

    return "";
  }

  // ── openConnection() ─────────────────────────────────────────
  bool RestClient::openConnection() {
    // CAMBIO: cerrar conexión anterior antes de abrir una nueva.
    // Si quedó una sesión TCP colgada (ej: timeout previo), el ESP
    // responde "ALREADY CONNECTED" y falla el CIPSTART.
    _wifi.sendAT("AT+CIPCLOSE", 1000);
    delay(200);

    String cmd = "AT+CIPSTART=\"TCP\",\"";
    cmd += _cfg::SERVER_HOST;
    cmd += "\",";
    cmd += String(_cfg::SERVER_PORT);

    String resp = _wifi.sendAT(cmd, 8000);

    // FIX: "CONNECT FAIL" contiene la palabra "CONNECT" como substring,
    // así que el chequeo anterior (resp.indexOf("CONNECT") != -1)
    // interpretaba un fallo real de conexión como si hubiera sido
    // exitosa. Hay que descartar explícitamente la respuesta de fallo
    // ANTES de aceptar cualquier variante de "CONNECT" como éxito.
    bool fallo = resp.indexOf("FAIL") != -1 || resp.indexOf("ERROR") != -1;
    bool exito = !fallo && (resp.indexOf("CONNECT") != -1 || resp.indexOf("OK") != -1);

    if (exito) {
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

    // CAMBIO PRINCIPAL: waitFor=">" para capturar el prompt del ESP.
    // Antes, sendAT() salía al ver "OK"/"ERROR"/"FAIL" y nunca
    // llegaba a leer el ">" → siempre caía en "ESP no listo".
    String resp = _wifi.sendAT(sendCmd, 5000, ">");
    if (resp.indexOf(">") == -1) {
      Serial.println(F("[TCP] ESP no listo para recibir datos"));
      // CAMBIO: cerrar la conexión colgada para no bloquear el próximo intento
      _wifi.sendAT("AT+CIPCLOSE", 2000);
      return "";
    }

    // CAMBIO: enviar el payload HTTP con print() directo al serial,
    // NO con sendAT(). Razón: después del ">" el ESP espera bytes
    // crudos; sendAT() añade "\r\n" extra que corrompería el request
    // y podría causar que el servidor rechace la petición.
    _wifi.flushESP();
    _wifi.sendRaw(httpRequest);

    // Leer la respuesta HTTP hasta que el ESP cierre la conexión
    // o llegue el separador de headers, o se agote el timeout
    String response = "";
    unsigned long start = millis();
    while (millis() - start < (unsigned long)_cfg::HTTP_TIMEOUT_MS) {
      /*while (_wifi.getSerial().available()) {
        response += (char)_wifi.getSerial().read();
      }*/

      _wifi.readRaw(response);



      // El ESP indica fin de sesión TCP con "CLOSED"
      if (response.indexOf("CLOSED")     != -1 ) {  // fallback fin de headers

        break;
      }
    }

    // Quitar cualquier "+IPD,<len>:" que el firmware haya intercalado
    // en el flujo (puede pasar si la respuesta llegó repartida en más
    // de un paquete TCP). Sin esto, ese encabezado podría quedar
    // incrustado a la mitad de los headers HTTP o del body JSON.
    return stripIpdHeaders(response);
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

  // ── stripIpdHeaders() ────────────────────────────────────────
  // Elimina ocurrencias de "+IPD,<len>:" (single connection, CIPMUX=0)
  // o "+IPD,<link>,<len>:" (multi conexión, CIPMUX=1) de un string
  // crudo, dejando solo los datos reales. No nos interesa el valor de
  // <len>/<link> en sí -- solo sacar el encabezado del medio del flujo,
  // ya que aquí no armamos framing por longitud, solo concatenamos bytes.
  String RestClient::stripIpdHeaders(const String &raw) {
    String out;
    out.reserve(raw.length());

    int i = 0;
    int len = raw.length();

    while (i < len) {

      if (raw.startsWith("+IPD,", i)) {

        int j = i + 5; // justo después de "+IPD,"

        int firstStart = j;
        while (j < len && isDigit(raw[j])) j++;

        if (j > firstStart) {

          // ¿Viene un segundo número? ("+IPD,<link>,<len>:")
          if (j < len && raw[j] == ',') {
            int afterComma = j + 1;
            int secondStart = afterComma;
            int k = afterComma;
            while (k < len && isDigit(raw[k])) k++;

            if (k > secondStart) {
              j = k; // el segundo número también es válido
            }
            // si no había un segundo número válido, dejamos j como
            // estaba (apuntando a la coma) y probamos igual el ':'
            // más abajo -- si no calza, se trata como texto normal.
          }

          if (j < len && raw[j] == ':') {
            // Header completo y válido: se descarta, seguimos justo
            // después del ':'.
            i = j + 1;
            continue;
          }
        }
      }

      out += raw[i];
      i++;
    }

    return out;
  }

} // namespace network
} // namespace biblioteca
} // namespace elemental
} // namespace com

#endif // WIFI_ENABLED