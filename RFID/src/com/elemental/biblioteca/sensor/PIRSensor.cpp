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

  /**
   * @brief Constructor para el sensor PIR
   * @param pin Pin del sensor PIR
   * @param lcd Referencia a la pantalla LCD
   * Nota: este constructor se compila siempre, independientemente de los flags definidos.
   *
   * Ejemplo de uso:
   *   PIRSensor pir(PIR_PIN, lcd);
   */
  PIRSensor::PIRSensor( byte pin,
                        com::elemental::biblioteca::display::LCDDisplay &lcd
  )
    : _pin(pin),
      _lastState(false),
      _lastDetectionMs(0),
      _callback(nullptr),
      _lcd(&lcd)
    #ifdef PIR_REPORT_WIFI
      , _rest(nullptr)
    #endif
    , _conmutador(nullptr)
  {}

  #ifdef PIR_REPORT_WIFI
  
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
  PIRSensor::PIRSensor(byte pin,
                       com::elemental::biblioteca::display::LCDDisplay &lcd,
                       com::elemental::biblioteca::network::RestClient &rest 
  )
    : _pin(pin),
      _lastState(false),
      _lastDetectionMs(0),
      _callback(nullptr),
      _lcd(&lcd),
      _rest(&rest)
  {}
  #endif

  /**
   * @brief Inicializa el sensor PIR
   * @param waitCalibration Si true, espera a que termine la calibración
   */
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
      _lcd->printLine(2, F(" Calibrando PIR...  "));
      for (byte i = 30; i > 0; i--) {
        Serial.print(F("[PIR] "));
        Serial.print(i);
        Serial.println(F("s..."));
        delay(1000);
      }
    }

    serialib::printOK(F("PIR listo"));
    _lcd->printLine(2, F("  PIR listo         "));
  }

  /**
   * @brief Actualiza el estado del sensor PIR
   *  - Lee el pin del sensor
   *  - Si detecta movimiento nuevo, muestra mensaje y reporta al servidor (si está habilitado)
   *  - Si el movimiento cesa, muestra mensaje de "sin movimiento"
   *  - Aplica un cooldown para evitar múltiples detecciones seguidas  
   */ 
  void PIRSensor::update() {
    bool currentState = (digitalRead(_pin) == HIGH);
    //Serial.println(currentState ? "PIR=HIGH" : "PIR=LOW");  // TEMPORAL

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

  /**
   * @brief Establece la función de callback para cuando se detecta movimiento
   * @param callback Función a llamar cuando se detecta movimiento
   */
  void PIRSensor::onMotion(MotionCallback callback) {
    _callback = callback;
  }

  /**
   * @brief Verifica si hay movimiento activo
   * @return true si hay movimiento, false en caso contrario
   */
  bool PIRSensor::isMotionActive() const {
    return (digitalRead(_pin) == HIGH);
  }

  /**
   * @brief Obtiene el tiempo de la última detección
   * @return Tiempo en milisegundos desde el inicio del programa
   */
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
    //_lcd->printLine(3, F(" >> Movimiento! <<  "));
    //_lcd->printLine(2, F("                    "));
    _conmutador->setSignal(CONMUTE_PINS[5]);
  }

  void PIRSensor::showClear() {
    Serial.println(F("[PIR] Sin movimiento"));
    //_lcd->printLine(3, F("  Sin movimiento    "));
  }

  /**
   * @brief Reporta la detección de movimiento al servidor
    *  - Construye un JSON con la información del evento
    *  - Envía un POST a /api/accesos con el JSON en el body
    *  - Imprime resultado en Serial
     *  Nota: este método solo se ejecuta si PIR_REPORT_WIFI está definido y se proporcionó un RestClient válido en el constructor. 
   */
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
