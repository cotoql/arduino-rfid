#pragma once

// ============================================================
//  com::elemental::principal::RFIDController
// ============================================================
#include <Arduino.h>
#include "../principal/config.h"
#include "../biblioteca/utils/SerialUtils.h"
#include "../biblioteca/display/LCDDisplay.h"
#include "../biblioteca/sensor/PIRSensor.h"


#ifdef RFID_ENABLED
  #include <SPI.h>
  #include <MFRC522.h>
  #include "../biblioteca/rfid/RFIDUtils.h"
#endif

#ifdef WIFI_ENABLED
  #include "../biblioteca/network/WiFiManager.h"
  #include "../biblioteca/network/RestClient.h"
#endif

#include "../biblioteca/conmutador/Conmutador.h"

namespace com {
namespace elemental {
namespace principal {

  class RFIDController {
  public:
    RFIDController(byte ssPin, byte rstPin);

    bool begin();
    void update();

  private:
    // ── Orden de declaración = orden de inicialización ────────
    // C++ inicializa los miembros en el orden declarado aquí,
    // independientemente del orden en el constructor.
    // No cambiar sin ajustar la lista de inicialización.

    com::elemental::biblioteca::display::LCDDisplay _lcd;     // 1° sin dependencias

    #ifdef RFID_ENABLED
      MFRC522 _rfid;                                          // 2° depende de SPI
    #endif

    #ifdef WIFI_ENABLED
      com::elemental::biblioteca::network::WiFiManager _wifi; // 3° depende de Serial3
      com::elemental::biblioteca::network::RestClient  _rest; // 4° depende de _wifi
    #endif

  
    com::elemental::biblioteca::sensor::PIRSensor* sensores[NUM_PIR_SENSORS];// Sensores PIR adicionales si se necesitan

    com::elemental::biblioteca::conmutador::Conmutador _conmutador; // 6° depende de _lcd
 
    // ── Métodos privados RFID ─────────────────────────────────
    #ifdef RFID_ENABLED
      String uidToString(MFRC522::Uid *uid);
      void processCard(const String &uid);
      void grantAccess();
      void denyAccess();
    #endif
  };

} // namespace principal
} // namespace elemental
} // namespace com