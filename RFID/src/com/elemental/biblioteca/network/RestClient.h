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
    String sendRequest(const String &httpRequest);
    int parseHttpCode(const String &response);
    String parseBody(const String &response);
  };

} // namespace network
} // namespace biblioteca
} // namespace elemental
} // namespace com

#endif // WIFI_ENABLED
