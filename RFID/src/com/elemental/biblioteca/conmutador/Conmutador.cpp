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
    : _pin(0), // Pin no utilizado, ya que se manejarán múltiples pines
      _lastState(false),
      _lastDetectionMs(0),
      _callback(nullptr),
      _lcd(&lcd)
  {}

  void Conmutador::begin() {
    for (byte i = 0; i < sizeof(CONMUTE_PINS); i++) {
      pinMode(CONMUTE_PINS[i], INPUT);
    }
  }

  void Conmutador::update() {
    for (byte i = 0; i < sizeof(CONMUTE_PINS); i++) {
      bool currentState = digitalRead(CONMUTE_PINS[i]);
      if (currentState != _lastState) {
        if (currentState) {
          showDetected();
          if (_callback) _callback();
        } else {
          showClear();
        }
        _lastDetectionMs = millis();
        _lastState = currentState;
      }
    }
  } 
// ------------- END -------------------  
}   // namespace conmutador
} // namespace biblioteca
} // namespace elemental
} // namespace com