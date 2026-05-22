#pragma once

// ============================================================
//  com::elemental::biblioteca::sensor::PIRSensor
//  Sensor de presencia PIR HC-SR501 de 3 pines.
//
//  Conexión física:
//    Pin izquierdo → VCC (5V)
//    Pin central   → señal OUT → PIR_PIN (config.h)
//    Pin derecho   → GND
//
//  Si WIFI_ENABLED y PIR_REPORT_WIFI están definidos en config.h
//  el sensor reporta cada detección al servidor REST.
//  De lo contrario solo actúa localmente (Serial + LCD + callback).
// ============================================================

#include <Arduino.h>
#include "../../principal/config.h"
#include "../utils/SerialUtils.h"
#include "../display/LCDDisplay.h"

#ifdef PIR_REPORT_WIFI
  #include "../network/RestClient.h"
#endif

namespace com {
namespace elemental {
namespace biblioteca {
namespace sensor {

  typedef void (*MotionCallback)();

  class PIRSensor {
  public:

    // ── Constructor SIN WiFi ─────────────────────────────────
    // Usar cuando WIFI_ENABLED no está definido, o cuando
    // PIR_REPORT_WIFI no está activo.
    PIRSensor(
      byte pin,
      com::elemental::biblioteca::display::LCDDisplay &lcd
    );

    #ifdef PIR_REPORT_WIFI
    // ── Constructor CON WiFi ─────────────────────────────────
    // Disponible solo cuando ambos flags están activos.
    PIRSensor(
      byte pin,
      com::elemental::biblioteca::display::LCDDisplay &lcd,
      com::elemental::biblioteca::network::RestClient &rest
    );
    #endif

    // ── Inicialización ───────────────────────────────────────
    // waitCalibration=true espera 30s de calibración del HC-SR501
    void begin(bool waitCalibration = false);

    // ── Ciclo principal ──────────────────────────────────────
    // Llamar desde loop()
    void update();

    // ── Callback opcional ────────────────────────────────────
    // Se ejecuta al detectar movimiento
    void onMotion(MotionCallback callback);

    // ── Estado ───────────────────────────────────────────────
    bool isMotionActive() const;
    unsigned long lastDetectionTime() const;

  private:
    byte           _pin;
    bool           _lastState;
    unsigned long  _lastDetectionMs;
    MotionCallback _callback;

    com::elemental::biblioteca::display::LCDDisplay &_lcd;

    #ifdef PIR_REPORT_WIFI
      com::elemental::biblioteca::network::RestClient *_rest;
    #endif

    bool cooldownExpired() const;
    void showDetected();
    void showClear();

    #ifdef PIR_REPORT_WIFI
      void reportToServer();
    #endif
  };

} // namespace sensor
} // namespace biblioteca
} // namespace elemental
} // namespace com
