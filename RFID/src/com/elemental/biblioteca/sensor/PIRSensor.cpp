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

  // ── Constructor SIN WiFi ──────────────────────────────────────
  PIRSensor::PIRSensor(
    byte pin,
    com::elemental::biblioteca::display::LCDDisplay &lcd
  )
    : _pin(pin),
      _lastState(false),
      _lastDetectionMs(0),
      _callback(nullptr),
      _lcd(lcd)
    #ifdef PIR_REPORT_WIFI
      , _rest(nullptr)
    #endif
  {}

  #ifdef PIR_REPORT_WIFI
  // ── Constructor CON WiFi ──────────────────────────────────────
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
      _rest(&rest)
  {}
  #endif

  // ── begin() ──────────────────────────────────────────────────
  void PIRSensor::begin(bool waitCalibration) {
    pinMode(_pin, INPUT);

    Serial.print(F("[PIR] Sensor en pin "));
    Serial.println(_pin);

    #ifdef PIR_REPORT_WIFI
      serialib::printOK(F("PIR con reporte WiFi activo"));
    #else
      serialib::printOK(F("PIR en modo local (sin WiFi)"));
    #endif

    if (waitCalibration) {
      Serial.println(F("[PIR] Calibrando (30s)..."));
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

    if (currentState && !_lastState) {
      if (cooldownExpired()) {
        _lastDetectionMs = millis();
        showDetected();

        #ifdef PIR_REPORT_WIFI
          if (_rest != nullptr) reportToServer();
        #endif

        if (_callback != nullptr) _callback();
      }
    }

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

  bool PIRSensor::cooldownExpired() const {
    return (millis() - _lastDetectionMs) >= PIR_COOLDOWN_MS;
  }

  void PIRSensor::showDetected() {
    serialib::printWarn(F("MOVIMIENTO DETECTADO"));
    _lcd.printLine(2, F(" >> Movimiento! <<  "));
    _lcd.printLine(3, F("                    "));
  }

  void PIRSensor::showClear() {
    Serial.println(F("[PIR] Sin movimiento"));
    _lcd.printLine(2, F("  Sin movimiento    "));
  }

  #ifdef PIR_REPORT_WIFI
  void PIRSensor::reportToServer() {
  Serial.println(F("[PIR] Reportando al servidor..."));

  // id_tag null para PIR — solo detección de movimiento
  String body = "{";
  body += "\"id_sensor\":"   + String(PIR_SENSOR_ID)    + ",";
  body += "\"id_tag\":null,";
  body += "\"tipo_evento\":\"PIR\",";
  body += "\"resultado\":\"SOLO_MOVIMIENTO\",";
  body += "\"observacion\":\"Movimiento detectado Arduino\"";
  body += "}";

  com::elemental::biblioteca::network::JsonResponse resp =
    _rest->post("/api/accesos", body);

  if (resp.ok) {
    serialib::printOK(F("Presencia registrada"));
  } else {
    serialib::printError(F("Error al registrar presencia"));
    Serial.println(resp.body);
  }
}
  #endif

} // namespace sensor
} // namespace biblioteca
} // namespace elemental
} // namespace com
