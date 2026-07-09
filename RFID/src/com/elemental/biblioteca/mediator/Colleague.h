#pragma once

// ============================================================
//  com::elemental::biblioteca::mediator::Colleague
//  Colleague (abstracto), según el patrón Mediator (GoF).
//
//  TODO componente del sistema hereda de aquí: LCDDisplay,
//  WiFiManager, RestClient, RFIDColleague, PIRSensor, Conmutador,
//  SerialColleague. Un Colleague:
//
//    1) Conoce a su Mediator, inyectado vía setMediator() —
//       nunca por constructor. Esto permite que el Mediator
//       construya primero todas las instancias (con sus
//       dependencias técnicas: pines, referencias a Serial, etc.)
//       y recién en begin() las "conecte" entre sí.
//
//    2) Se inicializa cuando el Mediator llama a begin().
//       Retorna false si no pudo inicializarse (ej: sin
//       comunicación SPI/WiFi) para que el Mediator decida si
//       aborta o continúa en modo degradado.
//
//    3) Se actualiza en cada iteración cuando el Mediator llama
//       a update(). Aquí es donde un colaborador detecta algo
//       relevante (ej: un flanco de movimiento, una tarjeta
//       nueva) y se lo notifica a su Mediator.
//
//  Un Colleague NUNCA llama directamente a otro Colleague.
//  Toda comunicación pasa por _mediator->notify(...).
// ============================================================

#include <Arduino.h>

namespace com {
namespace elemental {
namespace biblioteca {
namespace mediator {

  class Mediator; // forward declaration — evita ciclo de includes con Mediator.h

  class Colleague {
  public:
    virtual ~Colleague() {}

    // Inyectado por el Mediator concreto durante su begin().
    void setMediator(Mediator *mediator) { _mediator = mediator; }

    // Inicialización propia del colaborador. Default: éxito inmediato,
    // los colaboradores que necesiten hardware lo sobrescriben.
    virtual bool begin() { return true; }

    // Ciclo de actualización, llamado en cada loop() por el Mediator.
    // Default: no hace nada — no todos los colaboradores necesitan
    // sondeo activo (ej: RestClient solo actúa cuando se le pide).
    virtual void update() {}

  protected:
    Mediator *_mediator = nullptr;
  };

} // namespace mediator
} // namespace biblioteca
} // namespace elemental
} // namespace com
