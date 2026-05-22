#pragma once

// ============================================================
//  com::elemental::biblioteca::sensor::PIRSensor
//  Maneja un sensor de presencia PIR de 3 pines (HC-SR501).
//
//  Conexión física:
//    Pin izquierdo  → VCC (5V)
//    Pin central    → señal OUT → pin definido en config.h
//    Pin derecho    → GND
//
//  Comportamiento:
//    · OUT en HIGH  → movimiento detectado
//    · OUT en LOW   → sin movimiento
//
//  La clase implementa:
//    · Debounce por cooldown para evitar disparos repetidos
//    · Callback opcional al detectar movimiento
//    · Reporte a Serial y LCD
//    · Llamada REST al servidor via RestClient
// ============================================================

#include <Arduino.h>
#include "../../principal/config.h"
#include "../utils/SerialUtils.h"
#include "../display/LCDDisplay.h"
#include "../network/RestClient.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace sensor {

  // Tipo de función callback: void onMovimiento()
  typedef void (*MotionCallback)();

  class PIRSensor {
  public:
    // ── Constructor ──────────────────────────────────────────
    // pin        : pin digital donde está conectado OUT del PIR
    // lcd        : referencia a la pantalla para mostrar estado
    // rest       : referencia al cliente REST para reportar
    PIRSensor(
      byte pin,
      com::elemental::biblioteca::display::LCDDisplay &lcd,
      com::elemental::biblioteca::network::RestClient &rest
    );

    // ── Inicialización ───────────────────────────────────────
    // Configura el pin como INPUT y espera el tiempo de
    // calibración del HC-SR501 (~30 segundos recomendado,
    // pero puede reducirse con el potenciómetro del módulo).
    void begin(bool waitCalibration = false);

    // ── Ciclo principal ──────────────────────────────────────
    // Llamar desde loop(). Detecta movimiento, aplica cooldown,
    // reporta a Serial/LCD y llama al servidor REST.
    void update();

    // ── Callback opcional ────────────────────────────────────
    // Registra una función que se ejecuta al detectar movimiento.
    // Ejemplo: sensor.onMotion(abrirPuerta);
    void onMotion(MotionCallback callback);

    // ── Estado ───────────────────────────────────────────────
    // Retorna true si hay movimiento activo en este momento
    bool isMotionActive() const;

    // Retorna el timestamp (millis) de la última detección
    unsigned long lastDetectionTime() const;

  private:
    byte          _pin;
    bool          _lastState;
    unsigned long _lastDetectionMs;
    MotionCallback _callback;

    com::elemental::biblioteca::display::LCDDisplay &_lcd;
    com::elemental::biblioteca::network::RestClient &_rest;

    // Envía POST al servidor con timestamp de detección
    void reportToServer();

    // Muestra estado en LCD y Serial
    void showDetected();
    void showClear();

    // Verifica si ya pasó el tiempo de cooldown
    bool cooldownExpired() const;
  };

} // namespace sensor
} // namespace biblioteca
} // namespace elemental
} // namespace com
