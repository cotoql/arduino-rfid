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
//  CAMBIO: ahora extiende el Colleague genérico del patrón
//  Mediator (antes tenía su propia interfaz PresenceMediator/
//  PIREvento específica solo para PIR — se unificó con el resto
//  del sistema). Ya no conoce LCDDisplay, RestClient ni
//  Conmutador: solo su Mediator, heredado de Colleague.
// ============================================================

#include <Arduino.h>
#include "../../principal/config.h"
#include "../mediator/Colleague.h"

namespace com        {
namespace elemental  {
namespace biblioteca {
namespace sensor     {
// ----- INI -----------------------------------------------------------------

  typedef void (*MotionCallback)();

  class PIRSensor : public com::elemental::biblioteca::mediator::Colleague {
  public:

    /**
     * @brief Constructor del sensor PIR
     * @param pin Pin digital del sensor PIR
     * @param sensorIndex índice de este sensor (para identificarlo ante el mediador)
     * Nota: el Mediator se inyecta después vía setMediator() (heredado
     *       de Colleague), no por constructor — así el Controller
     *       puede construir todos sus colaboradores primero y recién
     *       en begin() "conectarlos" entre sí.
     */
    PIRSensor(byte pin, byte sensorIndex);

    // ── Ciclo de vida (Colleague) ─────────────────────────────
    bool begin() override;
    void update() override;

    // ── Calibración opcional del HC-SR501 (30s) ───────────────
    // No forma parte del ciclo de vida estándar de Colleague
    // porque es bloqueante y solo debería llamarse explícitamente
    // para el sensor que lo necesite, no para todos por igual.
    void calibrate(byte seconds = 30);

    // ── Callback opcional ────────────────────────────────────
    // Se ejecuta al detectar movimiento (además de notificar al mediador)
    void onMotion(MotionCallback callback);

    // -- Consultas de estado ------
    bool          isMotionActive() const;
    unsigned long lastDetectionTime() const;

  private:
    byte           _pin;
    byte           _sensorIndex;
    bool           _lastState;
    unsigned long  _lastDetectionMs;
    MotionCallback _callback;

    bool cooldownExpired() const;
  };

  // ----- END -----------------------------------------------------------------
} // namespace sensor
} // namespace biblioteca
} // namespace elemental
} // namespace com
