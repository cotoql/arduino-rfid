// ============================================================
//  com::elemental::biblioteca::rfid::RFIDColleague — Implementación
// ============================================================

#include "RFIDColleague.h"
#include "../mediator/Mediator.h"
#include "../utils/SerialUtils.h"

#ifdef RFID_ENABLED

namespace com {
namespace elemental {
namespace biblioteca {
namespace rfid {

  using namespace com::elemental::principal;
  namespace serialib   = com::elemental::biblioteca::utils;
  namespace mediatorlib = com::elemental::biblioteca::mediator;

  RFIDColleague::RFIDColleague(byte ssPin, byte rstPin)
    : _rfid(ssPin, rstPin) {}

  bool RFIDColleague::begin() {
    pinMode      ( MEGA_SS_PIN, OUTPUT ); // 53
    pinMode      ( SS_PIN,      OUTPUT ); // 9
    pinMode      ( RST_PIN,     OUTPUT ); // 5
    digitalWrite ( SS_PIN,      HIGH   );
    digitalWrite ( RST_PIN,     HIGH   );

    delay(DELAY_INIT_MS);
    SPI.begin();
    SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
    _rfid.PCD_Init();
    delay(DELAY_INIT_MS);

    byte version = _rfid.PCD_ReadRegister(MFRC522::VersionReg);
    if (version == 0x00 || version == 0xFF) {
      serialib::printError(F("Sin comunicacion SPI con MFRC522"));
      return false;
    }

    _rfid.PCD_Init();
    printFirmwareVersion(_rfid);
    serialib::printOK(F("MFRC522 listo"));
    _rfid.PCD_Init();
    return true;
  }

  void RFIDColleague::update() {
    if (!_rfid.PICC_IsNewCardPresent()) return;
    if (!_rfid.PICC_ReadCardSerial())   return;

    String uid = uidToString(&_rfid.uid);
    Serial.print(F("UID: "));
    Serial.println(uid);

    if (_mediator) {
      _mediator->notify(this, mediatorlib::Evento::RFID_TARJETA_LEIDA, uid);
    }
  }

  void RFIDColleague::haltCard() {
    _rfid.PICC_HaltA();
  }

  bool RFIDColleague::isCurrentUidAuthorized() {
    return isAuthorized(&_rfid.uid);
  }

  String RFIDColleague::uidToString(MFRC522::Uid *uid) {
    String result = "";
    for (byte i = 0; i < uid->size; i++) {
      if (uid->uidByte[i] < 0x10)
        result += "0";
      result += String(uid->uidByte[i], HEX);
      if (i < uid->size - 1)
        result += ":";
    }
    result.toUpperCase();
    return result;
  }

} // namespace rfid
} // namespace biblioteca
} // namespace elemental
} // namespace com

#endif // RFID_ENABLED
