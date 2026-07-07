#include <Arduino.h>
#include "Conmutador.h"

namespace com        {
namespace elemental  {
namespace biblioteca {
namespace conmutador {  
// ---------- INI ------------------
    
  using namespace com::elemental::principal;
  namespace serialib = com::elemental::biblioteca::utils;

  Conmutador::Conmutador(com::elemental::biblioteca::display::LCDDisplay &lcd)
    : _lcd(&lcd),
      _lastState(false),
      _lastDetectionMs(0)
  {}

  void Conmutador::begin() {
    for (byte i = 0; i < NUM_CONMUTE_PINS; i++) {
      pinMode(CONMUTE_PINS[i], OUTPUT);
    }
  }

  void Conmutador::update() {
    if (cooldownExpired()) {
      showClear();
      for (byte i = 0; i < NUM_CONMUTE_PINS; i++) {
        resetSignal(CONMUTE_PINS[i]);
      }
    } 
  }
  
  void Conmutador::setSignal(int pin) {
    digitalWrite(pin, HIGH);
  }

  void Conmutador::resetSignal(int pin) {
    digitalWrite(pin, LOW);
  } 

  bool Conmutador::cooldownExpired() const {
    return (millis() - _lastDetectionMs) >= CONMUTE_COOLDOWN_MS;
  }

  void Conmutador::showClear() {
    //_lcd->clear();   // o el método que uses en tu clase LCDDisplay para limpiar
}
// ------------- END -------------------  
}   // namespace conmutador
} // namespace biblioteca
} // namespace elemental
} // namespace com