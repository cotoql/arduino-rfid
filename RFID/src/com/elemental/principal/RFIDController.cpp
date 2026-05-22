// ============================================================
//  com::elemental::principal::RFIDController — Implementación
// ============================================================

#include "RFIDController.h"

namespace com {
namespace elemental {
namespace principal {

  // Alias cortos para los sub-paquetes de biblioteca
  namespace rfidlib = com::elemental::biblioteca::rfid;
  namespace serialib = com::elemental::biblioteca::utils;

  // ── Constructor ────────────────────────────────────────────
  RFIDController::RFIDController(byte ssPin, byte rstPin)
    : _rfid(ssPin, rstPin) {}

  // ── begin() ────────────────────────────────────────────────
  bool RFIDController::begin() {
    pinMode(MEGA_SS_PIN, OUTPUT);
    pinMode(SS_PIN,      OUTPUT);
    digitalWrite(SS_PIN, HIGH);

    pinMode(RST_PIN, OUTPUT);
    digitalWrite(RST_PIN, HIGH);

    delay(DELAY_INIT_MS);

    SPI.begin();
    SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
    _rfid.PCD_Init();
    delay(DELAY_INIT_MS);

    byte version = _rfid.PCD_ReadRegister(MFRC522::VersionReg);
    if (version == 0x00 || version == 0xFF) {
      serialib::printError(F("Sin comunicacion SPI con el MFRC522"));
      return false;
    }

    _rfid.PCD_Init();
    rfidlib::printFirmwareVersion(_rfid);

    Serial.println();
    Serial.print(F("Tarjetas autorizadas: "));
    Serial.println(NUM_AUTHORIZED_CARDS);
    serialib::printOK(F("Sistema listo. Acerca una tarjeta..."));
    Serial.println();

    return true;
  }

  // ── update() ───────────────────────────────────────────────
  void RFIDController::update() {
    if (!_rfid.PICC_IsNewCardPresent()) return;
    if (!_rfid.PICC_ReadCardSerial())   return;

    serialib::printSeparator();
    Serial.println(F("UID DETECTADO:"));
    rfidlib::printUID(&_rfid.uid);

    Serial.println(F("Verificando autorizacion..."));

    if (rfidlib::isAuthorized(&_rfid.uid)) {
      grantAccess();
    } else {
      denyAccess();
    }

    serialib::printSeparator();
    _rfid.PICC_HaltA();
    delay(DELAY_AFTER_CARD_MS);
  }

  // ── grantAccess() ──────────────────────────────────────────
  void RFIDController::grantAccess() {
    serialib::printOK(F("ACCESO CONCEDIDO"));

    // ── Acción de acceso concedido ───────────────────────────
    // Ejemplo con relé en pin 7:
    //   digitalWrite(7, HIGH);
    //   delay(3000);
    //   digitalWrite(7, LOW);
    // ─────────────────────────────────────────────────────────
  }

  // ── denyAccess() ───────────────────────────────────────────
  void RFIDController::denyAccess() {
    serialib::printError(F("ACCESO DENEGADO"));

    // ── Acción de acceso denegado ────────────────────────────
    // Ejemplo con LED rojo en pin 8:
    //   digitalWrite(8, HIGH);
    //   delay(500);
    //   digitalWrite(8, LOW);
    // ─────────────────────────────────────────────────────────
  }

} // namespace principal
} // namespace elemental
} // namespace com
