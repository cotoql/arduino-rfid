#pragma once

#include "../../principal/config.h"
#ifdef WIFI_ENABLED

// ============================================================
//  com::elemental::biblioteca::network::RestClient
//  Cliente HTTP liviano sobre AT commands del ESP-01.
//  Soporta GET y POST, retorna respuesta JSON como String.
//
//  Ejemplo GET:
//    RestClient client(wifiManager);
//    JsonResponse r = client.get("/registrar?tag=23817511");
//    if (r.ok) Serial.println(r.body);
//
//  Ejemplo POST:
//    JsonResponse r = client.post("/acceso", "{\"uid\":\"23:81:75:11\"}");
// ============================================================

#include <Arduino.h>
#include "WiFiManager.h"
#include "../../principal/config.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace network {

  // ── Estructura de respuesta ──────────────────────────────────
  struct JsonResponse {
    bool    ok;          // true si HTTP 200
    int     httpCode;    // 200, 404, 500, etc.
    String  body;        // cuerpo de la respuesta (JSON raw)

    // Extrae el valor de una clave simple: {"key":"value"} o {"key":123}
    // Solo para JSON plano (sin objetos anidados en la clave buscada)
    String getValue(const String &key) const;
  };

  // ── Clase RestClient ─────────────────────────────────────────
  class RestClient {
  public:
    // Recibe referencia al WiFiManager ya inicializado
    RestClient(WiFiManager &wifi);

    // GET  /path?param=value
    // Retorna JsonResponse con el cuerpo de la respuesta
    JsonResponse get(const String &path);

    // POST /path con body JSON
    // Content-Type: application/json
    JsonResponse post(const String &path, const String &jsonBody);

  private:
    WiFiManager &_wifi;

    // Abre conexión TCP al servidor definido en config.h
    bool openConnection();

    // Cierra conexión TCP (AT+CIPCLOSE)
    void closeConnection();

    // Envía el request HTTP crudo y retorna la respuesta completa
    String sendRequest(const String &httpRequest);

    // Parsea el código HTTP de la respuesta ("HTTP/1.1 200 OK")
    int parseHttpCode(const String &response);

    // Extrae el body JSON de la respuesta HTTP completa
    String parseBody(const String &response);
  };

} // namespace network
} // namespace biblioteca
} // namespace elemental
} // namespace com

#endif // WIFI_ENABLED
