// ============================================================
//  com::elemental::principal::RFIDController — Implementación
// ============================================================

#include "RFIDController.h"

namespace com {
namespace elemental {
namespace principal {

  namespace rfidlib    = com::elemental::biblioteca::rfid;
  namespace serialib   = com::elemental::biblioteca::utils;
  namespace displaylib = com::elemental::biblioteca::display;
  namespace netlib     = com::elemental::biblioteca::network;

  // ── Constructor ────────────────────────────────────────────
  RFIDController::RFIDController(byte ssPin, byte rstPin)
    : _rfid(ssPin, rstPin),
      _lcd(LCD_I2C_ADDRESS, LCD_COLS, LCD_ROWS),
      _wifi(Serial3),
      _rest(_wifi) {}

  // ── begin() ────────────────────────────────────────────────
  bool RFIDController::begin() {
    _lcd.begin();
    _lcd.printLine(0, F("  Iniciando...      "));

    // ── MFRC522 ──────────────────────────────────────────────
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
      serialib::printError(F("Sin comunicacion SPI con MFRC522"));
      _lcd.printLine(1, F("  ERROR: Sin RFID   "));
      return false;
    }
    _rfid.PCD_Init();
    rfidlib::printFirmwareVersion(_rfid);
    serialib::printOK(F("MFRC522 listo"));

    // ── WiFi ─────────────────────────────────────────────────
    _lcd.printLine(1, F("  Conectando WiFi   "));
    if (!_wifi.begin()) {
      serialib::printError(F("Sin conexion WiFi"));
      _lcd.printLine(1, F("  ERROR: Sin WiFi   "));
      // No detenemos — el sistema sigue funcionando sin red
    } else {
      serialib::printOK(F("WiFi conectado"));
      _lcd.printLine(1, F("  WiFi OK           "));
    }

    delay(1000);
    _lcd.showReady();
    return true;
  }

  // ── update() ───────────────────────────────────────────────
  void RFIDController::update() {
    if (!_rfid.PICC_IsNewCardPresent()) return;
    if (!_rfid.PICC_ReadCardSerial())   return;

    serialib::printSeparator();
    String uid = uidToString(&_rfid.uid);

    Serial.print(F("UID: "));
    Serial.println(uid);

    _lcd.showScanning(uid);
    processCard(uid);

    serialib::printSeparator();
    _rfid.PICC_HaltA();
    delay(DELAY_AFTER_CARD_MS);
    _lcd.showReady();
  }

  // ── processCard() ──────────────────────────────────────────
  // Llama a GET /registrar?tag=UID y decide acceso según JSON
  void RFIDController::processCard(const String &uid) {
    Serial.println(F("[REST] Consultando servidor..."));
    _lcd.printLine(2, F("  Consultando...    "));

    String path = "/registrar?tag=" + uid;
    netlib::JsonResponse resp = _rest.get(path);

    if (!resp.ok) {
      // Sin respuesta del servidor → verificar local
      Serial.println(F("[REST] Sin respuesta, verificando local"));
      if (rfidlib::isAuthorized(&_rfid.uid)) {
        grantAccess();
      } else {
        denyAccess();
      }
      return;
    }

    // Parsear campo "acceso" del JSON
    // Espera: {"acceso": true, "nombre": "Juan"} o {"acceso": false}
    String acceso = resp.getValue("acceso");
    String nombre = resp.getValue("nombre");

    Serial.print(F("[REST] acceso="));
    Serial.print(acceso);
    Serial.print(F(" nombre="));
    Serial.println(nombre);

    if (acceso == "true" || acceso == "1") {
      grantAccess();
      if (nombre.length() > 0) {
        _lcd.printLine(3, "  Hola " + nombre + "!      ");
      }
    } else {
      denyAccess();
    }
  }

  // ── grantAccess() ──────────────────────────────────────────
  void RFIDController::grantAccess() {
    serialib::printOK(F("ACCESO CONCEDIDO"));
    _lcd.showGranted();

    // Ejemplo relé en pin 7:
    //   digitalWrite(7, HIGH);
    //   delay(3000);
    //   digitalWrite(7, LOW);
  }

  // ── denyAccess() ───────────────────────────────────────────
  void RFIDController::denyAccess() {
    serialib::printError(F("ACCESO DENEGADO"));
    _lcd.showDenied();

    // Ejemplo LED rojo en pin 8:
    //   digitalWrite(8, HIGH);
    //   delay(500);
    //   digitalWrite(8, LOW);
  }

  // ── uidToString() ──────────────────────────────────────────
  String RFIDController::uidToString(MFRC522::Uid *uid) {
    String result = "";
    for (byte i = 0; i < uid->size; i++) {
      if (uid->uidByte[i] < 0x10) result += "0";
      result += String(uid->uidByte[i], HEX);
      if (i < uid->size - 1) result += ":";
    }
    result.toUpperCase();
    return result;
  }

} // namespace principal
} // namespace elemental
} // namespace com
