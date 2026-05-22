// ============================================================
//  com::elemental::biblioteca::rfid::RFIDUtils — Implementación
// ============================================================

#include "RFIDUtils.h"

#ifdef RFID_ENABLED

namespace _cfg = com::elemental::principal;

namespace com {
namespace elemental {
namespace biblioteca {
namespace rfid {

  // ── printFirmwareVersion ────────────────────────────────────
  void printFirmwareVersion(MFRC522 &rfid) {
    byte version = rfid.PCD_ReadRegister(MFRC522::VersionReg);

    Serial.print(F("Firmware Version: 0x"));
    Serial.print(version, HEX);

    switch (version) {
      case 0x88: Serial.println(F(" = (clone)"));          break;
      case 0x90: Serial.println(F(" = v0.0"));             break;
      case 0x91: Serial.println(F(" = v1.0"));             break;
      case 0x92: Serial.println(F(" = v2.0"));             break;
      case 0x12: Serial.println(F(" = counterfeit chip")); break;
      default:   Serial.println(F(" = (unknown)"));        break;
    }
  }

  // ── printUID ────────────────────────────────────────────────
  void printUID(MFRC522::Uid *uid) {
    for (byte i = 0; i < uid->size; i++) {
      if (uid->uidByte[i] < 0x10) Serial.print(F("0"));
      Serial.print(uid->uidByte[i], HEX);
      if (i < uid->size - 1) Serial.print(F(":"));
    }
    Serial.println();
  }

  // ── isAuthorized ────────────────────────────────────────────
  bool isAuthorized(MFRC522::Uid *uid) {
    if (uid->size != _cfg::UID_LENGTH) return false;

    for (byte card = 0; card < _cfg::NUM_AUTHORIZED_CARDS; card++) {
      Serial.print(F("Comparando con tarjeta #"));
      Serial.println(card + 1);

      bool match = true;
      for (byte b = 0; b < _cfg::UID_LENGTH; b++) {
        if (uid->uidByte[b] != _cfg::AUTHORIZED_UIDS[card][b]) {
          match = false;
          break;
        }
      }
      if (match) return true;
    }

    return false;
  }

} // namespace rfid
} // namespace biblioteca
} // namespace elemental
} // namespace com

#endif // RFID_ENABLED
