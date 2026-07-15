#pragma once

#include "../../principal/config.h"
#ifdef WIFI_ENABLED

// ============================================================
//  com::elemental::biblioteca::network::RestClient
//  Cliente HTTP liviano sobre AT commands del ESP-01.
//
//  CAMBIO (patrón Mediator): ahora extiende Colleague. No
//  necesita begin() propio (usa el default de Colleague que
//  retorna true) ni update() (se usa bajo demanda vía get()/post(),
//  llamadas directamente por el Mediator cuando corresponde,
//  ej: al recibir Evento::RFID_TARJETA_LEIDA).
// ============================================================

#include <Arduino.h>
#include "WiFiManager.h"
#include "../../principal/config.h"
#include "../mediator/Colleague.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace network {

  struct JsonResponse {
    bool    ok;
    int     httpCode;
    String  body;

    String getValue(const String &key) const;
  };

  class RestClient : public com::elemental::biblioteca::mediator::Colleague {
  public:
    RestClient(WiFiManager &wifi);

    JsonResponse get(const String &path);
    JsonResponse post(const String &path, const String &jsonBody);

  private:
    WiFiManager &_wifi;

    bool openConnection();
    void closeConnection();

    // Encapsula la lógica de "abrir TCP, y si falla, verificar/reconectar
    // WiFi y reintentar UNA sola vez". Antes get() y post() duplicaban
    // (de forma inconsistente) esta lógica, y post() además reintentaba
    // una tercera vez de forma incondicional aun cuando el 2do intento
    // ya había tenido éxito (cerraba y volvía a abrir la conexión buena
    // sin necesidad, agregando latencia).
    // Devuelve "" si la conexión quedó lista, o un código de error
    // ("wifi_disconnected" / "tcp_connect_failed") si no se pudo.
    String ensureConnection();

    String sendRequest(const String &httpRequest);
    int parseHttpCode(const String &response);
    String parseBody(const String &response);

    // Quita los encabezados "+IPD,<len>:" (o "+IPD,<link>,<len>:" en modo
    // multi-conexión) que el firmware AT intercala en el flujo de datos
    // entrante. Sin esto, una respuesta HTTP repartida en varios paquetes
    // TCP puede llegar con uno de estos encabezados incrustado a la mitad
    // de los headers o del body, corrompiendo el parseo.
    String stripIpdHeaders(const String &raw);
  };

} // namespace network
} // namespace biblioteca
} // namespace elemental
} // namespace com

#endif // WIFI_ENABLED