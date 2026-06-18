#pragma once

#include "../../principal/config.h"
#ifdef RFID_ENABLED

// ============================================================
//  com::elemental::biblioteca::rfid::RFIDUtils
//  Funciones auxiliares específicas del módulo MFRC522:
//    · Imprimir versión de firmware
//    · Imprimir UID en formato HEX
//    · Verificar autorización contra lista de UIDs
// ============================================================

#include <Arduino.h>
#include <MFRC522.h>

namespace com {
namespace elemental {
namespace biblioteca {
namespace rfid {

  void printFirmwareVersion(MFRC522 &rfid);
  void printUID            (MFRC522::Uid *uid);
  bool isAuthorized        (MFRC522::Uid *uid);

} // namespace rfid
} // namespace biblioteca
} // namespace elemental
} // namespace com

#endif // RFID_ENABLED
