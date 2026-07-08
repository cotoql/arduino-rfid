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

#include "../conmutador/Conmutador.h"

namespace com        {
namespace elemental  {
namespace biblioteca {
namespace sensor     {
// ----- INI -----------------------------------------------------------------


  typedef void (*MotionCallback)();

  class PIRSensor {
  public:

  
    /**
     * @brief Constructor para el sensor PIR sin reporte WiFi
     * @param pin Pin del sensor PIR
     * @param lcd Referencia a la pantalla LCD
      * Nota: este constructor es el recomendado si no se necesita reportar al servidor cada detección de movimiento.
     */
    PIRSensor(byte pin,
              com::elemental::biblioteca::display::LCDDisplay &lcd
    );


    /**
     * @brief Constructor para el sensor PIR con reporte WiFi
     * @param pin Pin del sensor PIR
     * @param lcd Referencia a la pantalla LCD
     * @param rest Referencia al cliente REST para reportar eventos
     * Nota: este constructor solo se compila si ambos flags WIFI_ENABLED y 
     *       PIR_REPORT_WIFI están definidos. 
     *       Si solo se define WIFI_ENABLED, el constructor sin WiFi seguirá estando disponible 
     *       y el sensor funcionará en modo local sin reportes al servidor.
     *
     * Ejemplo de uso:
     *   #ifdef WIFI_ENABLED
     *     PIRSensor pir(PIR_PIN, lcd, restClient);
     *   #else    PIRSensor pir(PIR_PIN, lcd);
     *   #endif   
     */
    #ifdef PIR_REPORT_WIFI
    PIRSensor( byte pin,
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

    // -- Consultas de estado ------
    bool          isMotionActive() const;
    unsigned long lastDetectionTime() const;

  private:
    byte           _pin;
    bool           _lastState;
    unsigned long  _lastDetectionMs;
    MotionCallback _callback;

    com::elemental::biblioteca::display::LCDDisplay *_lcd;
    

    #ifdef PIR_REPORT_WIFI
      com::elemental::biblioteca::network::RestClient *_rest;
    #endif

    com::elemental::biblioteca::conmutador::Conmutador *_conmutador;

    bool cooldownExpired() const;
    void showDetected();
    void showClear();

    #ifdef PIR_REPORT_WIFI
      void reportToServer();
    #endif
  };

  // ----- END -----------------------------------------------------------------
} // namespace sensor
} // namespace biblioteca
} // namespace elemental
} // namespace com
