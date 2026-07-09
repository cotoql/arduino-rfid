#pragma once

// ============================================================
//  com::elemental::biblioteca::utils::SerialColleague
//  Colleague que envuelve el puerto Serial y las funciones de
//  SerialUtils (printOK/printError/printWarn/printSeparator).
//
//  Nota: SerialUtils.h sigue existiendo como funciones libres
//  (RFIDUtils.cpp y otros archivos las usan directamente), este
//  Colleague solo las expone como miembro del Mediator para que
//  el Controller las use de forma consistente con el resto de
//  colaboradores (misma sintaxis _serial.printOK(...) que
//  _lcd.showReady() o _rest.post(...)).
// ============================================================

#include <Arduino.h>
#include "../mediator/Colleague.h"
#include "SerialUtils.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace utils {

  class SerialColleague : public com::elemental::biblioteca::mediator::Colleague {
  public:
    explicit SerialColleague(long baudRate) : _baud(baudRate) {}

    // Inicializa el puerto Serial nativo del Mega (USB).
    bool begin() override {
      Serial.begin(_baud);
      while (!Serial) { /* espera breve; en Mega con USB nativo pasa de inmediato */ }
      return true;
    }

    void printOK(const __FlashStringHelper *msg)    { com::elemental::biblioteca::utils::printOK(msg); }
    void printError(const __FlashStringHelper *msg) { com::elemental::biblioteca::utils::printError(msg); }
    void printWarn(const __FlashStringHelper *msg)  { com::elemental::biblioteca::utils::printWarn(msg); }
    void printSeparator()                            { com::elemental::biblioteca::utils::printSeparator(); }

  private:
    long _baud;
  };

} // namespace utils
} // namespace biblioteca
} // namespace elemental
} // namespace com
