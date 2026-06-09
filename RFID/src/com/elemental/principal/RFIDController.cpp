// ============================================================
//  com::elemental::principal::RFIDController — Implementación
// ============================================================

#include "RFIDController.h"

namespace com {
namespace elemental {
namespace principal {

  namespace serialib   = com::elemental::biblioteca::utils;

  #ifdef RFID_ENABLED
    namespace rfidlib  = com::elemental::biblioteca::rfid;
  #endif

  // ── Constructor ────────────────────────────────────────────
  RFIDController::RFIDController(byte ssPin, byte rstPin)
    : _lcd(LCD_I2C_ADDRESS, LCD_COLS, LCD_ROWS)
    #ifdef RFID_ENABLED
      , _rfid(ssPin, rstPin)
    #endif
    #ifdef WIFI_ENABLED
      , _wifi(Serial3)
      , _rest(_wifi)
      #ifdef PIR_REPORT_WIFI
        , _pir(PIR_PIN, _lcd, _rest)
      #else
        , _pir(PIR_PIN, _lcd)
      #endif
    #else
      , _pir(PIR_PIN, _lcd)
    #endif
  {}

  // ── begin() ────────────────────────────────────────────────
  bool RFIDController::begin() {
    _lcd.begin();
    _lcd.printLine(0, F("  Iniciando...      "));

    // ── RFID (opcional) ──────────────────────────────────────
    #ifdef RFID_ENABLED
      pinMode      (MEGA_SS_PIN,  OUTPUT);
      pinMode      (SS_PIN,       OUTPUT);
      digitalWrite (SS_PIN,       HIGH);
      pinMode      (RST_PIN,      OUTPUT);
      digitalWrite (RST_PIN,      HIGH);
      delay        (DELAY_INIT_MS);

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
    #else
      Serial.println(F("[RFID] Deshabilitado por config"));
      _lcd.printLine(1, F("  Sin RFID          "));
    #endif

    // ── WiFi (opcional) ──────────────────────────────────────
    #ifdef WIFI_ENABLED
      _lcd.printLine(1, F("  Conectando WiFi   "));
      if (!_wifi.begin()) {
        serialib::printError(F("Sin conexion WiFi"));
        _lcd.printLine(1, F("  ERROR: Sin WiFi   "));
      } else {
        serialib::printOK(F("WiFi conectado"));
        _lcd.printLine(1, F("  WiFi OK           "));
      }
    #else
      Serial.println(F("[WiFi] Deshabilitado por config"));
      _lcd.printLine(1, F("  Sin WiFi          "));
    #endif

    // ── PIR ──────────────────────────────────────────────────
    _pir.begin();

    delay(1000);
    _lcd.showReady();
    return true;
  }

  // ── update() ───────────────────────────────────────────────
  void RFIDController::update() {
    _pir.update();

    #ifdef RFID_ENABLED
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
    #endif
  }

  // ── Métodos RFID (solo si RFID_ENABLED) ────────────────────
  #ifdef RFID_ENABLED

  void RFIDController::processCard(const String &uid) {
    #ifdef WIFI_ENABLED
      Serial.println(F("[REST] Consultando servidor..."));
      

      String path = "/registrar?tag=" + uid;
      com::elemental::biblioteca::network::JsonResponse resp =
        _rest.get(path);

      if (!resp.ok) {
        _lcd.printLine(1, F("Consultando localmente ..."));
        Serial.println(F("[REST] Sin respuesta, verificando local"));
        rfidlib::isAuthorized(&_rfid.uid) ? grantAccess() : denyAccess();
        return;
      }

      String acceso = resp.getValue("acceso");
      String nombre = resp.getValue("nombre");

      if (acceso == "true" || acceso == "1") {
        grantAccess();
        if (nombre.length() > 0)
          _lcd.printLine(3, "  Hola " + nombre + "!      ");
      } else {
        denyAccess();
      }

    #else
      Serial.println(F("[RFID] Verificando localmente..."));
      rfidlib::isAuthorized(&_rfid.uid) ? grantAccess() : denyAccess();
    #endif
  }

  void RFIDController::grantAccess() {
    serialib::printOK(F("ACCESO CONCEDIDO"));
    _lcd.showGranted();
  }

  void RFIDController::denyAccess() {
    serialib::printError(F("ACCESO DENEGADO"));
    _lcd.showDenied();
  }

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

  #endif // RFID_ENABLED

} // namespace principal
} // namespace elemental
} // namespace com
