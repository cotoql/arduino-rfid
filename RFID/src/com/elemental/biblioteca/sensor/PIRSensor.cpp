// ============================================================
//  com::elemental::biblioteca::sensor::PIRSensor — Implementación
// ============================================================

#include "PIRSensor.h"
#include "../mediator/Mediator.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace sensor {

  using namespace com::elemental::principal;
  namespace mediatorlib = com::elemental::biblioteca::mediator;

  PIRSensor::PIRSensor(byte pin, byte sensorIndex)
    : _pin(pin),
      _sensorIndex(sensorIndex),
      _lastState(false),
      _lastDetectionMs(0),
      _callback(nullptr)
  {}

  bool PIRSensor::begin() {
    pinMode(_pin, INPUT);
    Serial.print(F("[PIR] Sensor en pin "));
    Serial.println(_pin);
    Serial.println(F("[PIR] Listo"));
    return true;
  }

  void PIRSensor::calibrate(byte seconds) {
    Serial.print(F("[PIR] Calibrando ("));
    Serial.print(seconds);
    Serial.println(F("s)..."));
    for (byte i = seconds; i > 0; i--) {
      Serial.print(F("[PIR] "));
      Serial.print(i);
      Serial.println(F("s..."));
      delay(1000);
    }
    Serial.println(F("[PIR] Calibracion completa"));
  }

  /**
   * @brief Actualiza el estado del sensor PIR
   *  - Lee el pin del sensor
   *  - Si detecta un flanco de movimiento (o su cese), notifica al mediador
   *  - Aplica un cooldown para evitar múltiples detecciones seguidas
   *  Nota: el sensor ya no decide qué hacer con la detección (LCD, REST,
   *        conmutador); solo informa el evento a su Mediator.
   */
  void PIRSensor::update() {
    bool currentState = (digitalRead(_pin) == HIGH);

    if (currentState && !_lastState) {
      if (cooldownExpired()) {
        _lastDetectionMs = millis();
        if (_mediator) {
          _mediator->notify(this, mediatorlib::Evento::PIR_MOVIMIENTO_DETECTADO);
        }
        if (_callback != nullptr) _callback();
      }
    }

    if (!currentState && _lastState) {
      if (_mediator) {
        _mediator->notify(this, mediatorlib::Evento::PIR_MOVIMIENTO_CESADO);
      }
    }

    _lastState = currentState;
  }

  void PIRSensor::onMotion(MotionCallback callback) {
    _callback = callback;
  }

  bool PIRSensor::isMotionActive() const {
    return (digitalRead(_pin) == HIGH);
  }

  unsigned long PIRSensor::lastDetectionTime() const {
    return _lastDetectionMs;
  }

  bool PIRSensor::cooldownExpired() const {
    return (millis() - _lastDetectionMs) >= PIR_COOLDOWN_MS;
  }

} // namespace sensor
} // namespace biblioteca
} // namespace elemental
} // namespace com
