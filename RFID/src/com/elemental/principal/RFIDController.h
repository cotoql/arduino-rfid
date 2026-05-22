#pragma once

// ============================================================
//  com::elemental::principal::RFIDController
// ============================================================

#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include "config.h"
#include "../biblioteca/rfid/RFIDUtils.h"
#include "../biblioteca/utils/SerialUtils.h"
#include "../biblioteca/display/LCDDisplay.h"
#include "../biblioteca/network/WiFiManager.h"
#include "../biblioteca/network/RestClient.h"
#include "../biblioteca/sensor/PIRSensor.h"

namespace com {
namespace elemental {
namespace principal {

  class RFIDController {
  public:
    RFIDController(byte ssPin, byte rstPin);

    // Inicializa MFRC522, LCD, WiFi y PIR
    bool begin();

    // Llamar desde loop()
    void update();

  private:
    MFRC522  _rfid;
    com::elemental::biblioteca::display::LCDDisplay  _lcd;
    com::elemental::biblioteca::network::WiFiManager _wifi;
    com::elemental::biblioteca::network::RestClient  _rest;
    com::elemental::biblioteca::sensor::PIRSensor    _pir;

    String uidToString(MFRC522::Uid *uid);
    void processCard(const String &uid);
    void grantAccess();
    void denyAccess();
  };

} // namespace principal
} // namespace elemental
} // namespace com
