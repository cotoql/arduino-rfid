// ============================================================
//  com::elemental::biblioteca::sensor::PIRSensor — Implementación
// ============================================================

#include "PIRSensor.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace sensor {

  using namespace com::elemental::principal;
  namespace serialib = com::elemental::biblioteca::utils;

  // ── Constructor ──────────────────────────────────────────────
  PIRSensor::PIRSensor(
    byte pin,
    com::elemental::biblioteca::display::LCDDisplay &lcd,
    com::elemental::biblioteca::network::RestClient &rest
  )
    : _pin(pin),
      _lastState(false),
      _lastDetectionMs(0),
      _callback(nullptr),
      _lcd(lcd),
      _rest(rest)
  {}

  // ── begin() ──────────────────────────────────────────────────
  void PIRSensor::begin(bool waitCalibration) {
    pinMode(_pin, INPUT);

    Serial.print(F("[PIR] Sensor inicializado en pin "));
    Serial.println(_pin);

    if (waitCalibration) {
      // El HC-SR501 necesita ~30 s para calibrarse al encender
      Serial.println(F("[PIR] Calibrando sensor (30s)..."));
      _lcd.printLine(2, F(" Calibrando PIR...  "));

      for (byte i = 30; i > 0; i--) {
        Serial.print(F("[PIR] "));
        Serial.print(i);
        Serial.println(F("s..."));
        delay(1000);
      }
    }

    serialib::printOK(F("PIR listo"));
    _lcd.printLine(2, F("  PIR listo         "));
  }

  // ── update() ─────────────────────────────────────────────────
  void PIRSensor::update() {
    bool currentState = (digitalRead(_pin) == HIGH);

    // Flanco de subida: paso de LOW a HIGH → nueva detección
    if (currentState && !_lastState) {
      if (cooldownExpired()) {
        _lastDetectionMs = millis();

        showDetected();
        reportToServer();

        // Ejecutar callback si fue registrado
        if (_callback != nullptr) {
          _callback();
        }
      }
    }

    // Flanco de bajada: paso de HIGH a LOW → movimiento terminó
    if (!currentState && _lastState) {
      showClear();
    }

    _lastState = currentState;
  }

  // ── onMotion() ───────────────────────────────────────────────
  void PIRSensor::onMotion(MotionCallback callback) {
    _callback = callback;
  }

  // ── isMotionActive() ─────────────────────────────────────────
  bool PIRSensor::isMotionActive() const {
    return (digitalRead(_pin) == HIGH);
  }

  // ── lastDetectionTime() ──────────────────────────────────────
  unsigned long PIRSensor::lastDetectionTime() const {
    return _lastDetectionMs;
  }

  // ════════════════════════════════════════════════════════════
  //  MÉTODOS PRIVADOS
  // ════════════════════════════════════════════════════════════

  // ── cooldownExpired() ────────────────────────────────────────
  bool PIRSensor::cooldownExpired() const {
    return (millis() - _lastDetectionMs) >= PIR_COOLDOWN_MS;
  }

  // ── showDetected() ───────────────────────────────────────────
  void PIRSensor::showDetected() {
    serialib::printWarn(F("MOVIMIENTO DETECTADO"));
    _lcd.printLine(2, F(" >> Movimiento! <<  "));
    _lcd.printLine(3, F("                    "));
  }

  // ── showClear() ──────────────────────────────────────────────
  void PIRSensor::showClear() {
    Serial.println(F("[PIR] Sin movimiento"));
    _lcd.printLine(2, F("  Sin movimiento    "));
  }

  // ── reportToServer() ─────────────────────────────────────────
  void PIRSensor::reportToServer() {
    Serial.println(F("[PIR] Reportando al servidor..."));

    // Body JSON: {"evento": "presencia", "timestamp": 12345678}
    String body = "{\"evento\":\"presencia\",\"timestamp\":";
    body += String(millis());
    body += "}";

    com::elemental::biblioteca::network::JsonResponse resp =
      _rest.post(PIR_ENDPOINT, body);

    if (resp.ok) {
      serialib::printOK(F("Presencia registrada en servidor"));
    } else {
      serialib::printError(F("Error al registrar presencia"));
      Serial.print(F("[PIR] HTTP code: "));
      Serial.println(resp.httpCode);
    }
  }

} // namespace sensor
} // namespace biblioteca
} // namespace elemental
} // namespace com
