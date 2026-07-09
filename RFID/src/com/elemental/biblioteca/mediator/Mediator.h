#pragma once

// ============================================================
//  com::elemental::biblioteca::mediator::Mediator
//  Mediator (abstracto), según el patrón Mediator (GoF).
//
//  Define el único canal de comunicación entre Colleagues.
//  El ConcreteMediator (RFIDController) implementa notify()
//  para decidir, según quién envía y qué evento, a qué otros
//  colaboradores llamar y en qué orden.
// ============================================================

#include "Evento.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace mediator {

  class Colleague; // forward declaration — evita ciclo de includes con Colleague.h

  class Mediator {
  public:
    virtual ~Mediator() {}

    /**
     * @brief Punto único de comunicación entre colaboradores.
     * @param sender   colaborador que origina el evento (permite
     *                 distinguir, p. ej., cuál de los N PIRSensor lo envió)
     * @param evento   tipo de evento notificado
     * @param payload  dato asociado opcional (ej: UID leído por RFID)
     */
    virtual void notify(Colleague *sender, Evento evento, const String &payload = "") = 0;
  };

} // namespace mediator
} // namespace biblioteca
} // namespace elemental
} // namespace com
