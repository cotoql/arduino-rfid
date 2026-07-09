#pragma once

// ============================================================
//  com::elemental::biblioteca::mediator::Evento
//  Catálogo de eventos que un Colleague puede notificar a su
//  Mediator. Se usa un enum class (no strings) para que la
//  comparación en el switch del Mediator sea barata en AVR.
// ============================================================

#include <Arduino.h>

namespace com {
namespace elemental {
namespace biblioteca {
namespace mediator {

  enum class Evento : uint8_t {
    PIR_MOVIMIENTO_DETECTADO,   // payload: (vacío)
    PIR_MOVIMIENTO_CESADO,      // payload: (vacío)
    RFID_TARJETA_LEIDA          // payload: UID en formato "23:81:75:11"
  };

} // namespace mediator
} // namespace biblioteca
} // namespace elemental
} // namespace com
