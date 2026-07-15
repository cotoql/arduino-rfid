#pragma once

// ============================================================
//  com::elemental::principal::SistemaController
//  ConcreteMediator del patrón Mediator (GoF).
//
//  Es el ÚNICO dueño de todos los colaboradores del sistema:
//  Serial, LCD, WiFi, REST, RFID, PIR(es) y Conmutador. Ninguno
//  de ellos se conoce entre sí — todos conocen solo su Mediator
//  (este Controller) y le notifican eventos vía notify().
//
//  Ciclo de vida:
//    Constructor → crea cada colaborador con SUS dependencias
//                  técnicas (pines, referencias a Serial, etc.),
//                  pero SIN conectarlos entre sí todavía.
//    begin()     → conecta cada colaborador con el mediador
//                  (setMediator(this)) y llama a su begin().
//    update()    → pide a cada colaborador que se actualice;
//                  las decisiones de orquestación ocurren en
//                  notify(), llamado sincrónicamente desde el
//                  update() de cada colaborador cuando detecta
//                  algo relevante.
// ============================================================
#include <Arduino.h>
#include "../principal/config.h"
#include "../biblioteca/mediator/Mediator.h"
#include "../biblioteca/utils/SerialColleague.h"
#include "../biblioteca/display/LCDDisplay.h"
#include "../biblioteca/sensor/PIRSensor.h"




#ifdef RFID_ENABLED
  #include "../biblioteca/rfid/RFIDColleague.h"
#endif

#ifdef WIFI_ENABLED
  #include "../biblioteca/network/core/RingBuffer.h"
  #include "../biblioteca/network/core/MessageParser.h"
  #include "../biblioteca/network/core/CommandQueue.h"
  #include "../biblioteca/network/core/ESPAtDriver.h"
  #include "../biblioteca/network/WiFiManager.h"
  #include "../biblioteca/network/RestClient.h"
  using namespace com::elemental::biblioteca::network;
  using namespace com::elemental::biblioteca::network::core;
#endif

#include "../biblioteca/conmutador/Conmutador.h"

namespace com {
namespace elemental {
namespace principal {

  class SistemaController : public com::elemental::biblioteca::mediator::Mediator {
  public:
    SistemaController(byte ssPin, byte rstPin);

    // Conecta cada colaborador con este mediador y los inicializa.
    bool begin();

    // Pide a cada colaborador que se actualice.
    void update();

    // ── Implementación de Mediator ────────────────────────────
    // Punto único de orquestación: decide qué hacer con cada
    // evento notificado por cualquier colaborador.
    void notify(com::elemental::biblioteca::mediator::Colleague *sender,
                com::elemental::biblioteca::mediator::Evento evento,
                const String &payload = "") override;

  private:
    // ── Orden de declaración = orden de inicialización ────────
    // C++ inicializa los miembros en el orden declarado aquí,
    // independientemente del orden en la lista del constructor.

    com::elemental::biblioteca::utils::SerialColleague _serial;   // 1° sin dependencias

    com::elemental::biblioteca::display::LCDDisplay _lcd;         // 2° sin dependencias

    #ifdef RFID_ENABLED
      com::elemental::biblioteca::rfid::RFIDColleague _rfid;      // 3° depende de SPI
    #endif

    #ifdef WIFI_ENABLED
         // ── Infraestructura CORE del ESP8266 ────────────────
          com::elemental::biblioteca::network::core::RingBuffer<128>  _wifiBuffer;
          com::elemental::biblioteca::network::core::MessageParser    _wifiParser;
          com::elemental::biblioteca::network::core::CommandQueue      _wifiQueue;
          com::elemental::biblioteca::network::core::ESPAtDriver      _espDriver;
    // ── Servicios de alto nivel ─────────────────────────
          com::elemental::biblioteca::network::WiFiManager            _wifi;
          com::elemental::biblioteca::network::RestClient             _rest;
    #endif

    com::elemental::biblioteca::sensor::PIRSensor* sensores[NUM_PIR_SENSORS]; // 6°

    com::elemental::biblioteca::conmutador::Conmutador _conmutador; // 7° sin dependencias

    // ── Métodos privados de orquestación ──────────────────────
    // (decisiones tomadas dentro de notify(), separadas por claridad)
    void handlePirDetectado(com::elemental::biblioteca::mediator::Colleague *sender);
    void handlePirCesado();

    #ifdef RFID_ENABLED
      void handleTarjetaLeida(const String &uid);
      void grantAccess();
      void denyAccess();
    #endif

    #ifdef PIR_REPORT_WIFI
      void reportPirToServer();
    #endif
  };

} // namespace principal
} // namespace elemental
} // namespace com
