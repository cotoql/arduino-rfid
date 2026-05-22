#pragma once

/**
 * ============================================================
 *  RFID Access Control System
 *  Reconstruido desde: backup.hex / codigo.asm
 *  Microcontrolador : Arduino Mega (ATmega2560)
 *  Módulo RFID      : MFRC522 (SPI)
 *  Librería         : MFRC522 by GithubCommunity
 * ============================================================
 *
 *  Conexión MFRC522 → Arduino Mega:
 *    SDA  (SS)  → Pin 53
 *    SCK        → Pin 52
 *    MOSI       → Pin 51
 *    MISO       → Pin 50
 *    RST        → Pin 5
 *    GND        → GND
 *    3.3V       → 3.3V
 *
 *  Instalar librería: Sketch → Include Library → Manage Libraries
 *                     → buscar "MFRC522" → instalar
 * ============================================================
 */

// ============================================================
//  com::elemental::biblioteca::rfid::RFIDUtils
//  Funciones auxiliares específicas del módulo MFRC522:
//    · Imprimir versión de firmware
//    · Imprimir UID en formato HEX
//    · Verificar autorización contra lista de UIDs
// ============================================================

#include <Arduino.h>
#include <MFRC522.h>
#include "../../principal/config.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace rfid {

  // Imprime la versión del firmware del MFRC522 con su descripción
  void printFirmwareVersion(MFRC522 &rfid);

  // Imprime el UID en formato HEX separado por ':'
  void printUID(MFRC522::Uid *uid);

  // Compara el UID escaneado contra la lista de tarjetas autorizadas.
  // Retorna true si hay coincidencia exacta.
  bool isAuthorized(MFRC522::Uid *uid);

} // namespace rfid
} // namespace biblioteca
} // namespace elemental
} // namespace com
