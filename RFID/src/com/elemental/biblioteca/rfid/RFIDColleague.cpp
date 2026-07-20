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
    pinMode      ( SS_PIN,      OUTPUT ); 
    pinMode      ( RST_PIN,     OUTPUT );
    digitalWrite ( MEGA_SS_PIN, HIGH   ); 
    digitalWrite ( SS_PIN,      HIGH   );
    digitalWrite ( RST_PIN,     HIGH   );

    delay(DELAY_INIT_MS);
    SPI.begin();
    SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
    _rfid.PCD_Init();
    delay(DELAY_INIT_MS);

   byte version = 0x00;
    const byte MAX_INTENTOS = 5;
    for (byte intento = 1; intento <= MAX_INTENTOS; intento++) {
      version = _rfid.PCD_ReadRegister(MFRC522::VersionReg);
      if (version != 0x00 && version != 0xFF) {
        break; // lectura válida, no hace falta seguir intentando
      }
      Serial.print(F("[RFID] Intento "));
      Serial.print(intento);
      Serial.print(F("/"));
      Serial.print(MAX_INTENTOS);
      Serial.println(F(" fallido, reintentando..."));
      _rfid.PCD_Init();
      delay(50);
    }
 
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

  /**
   * @brief Detiene la comunicación con la tarjeta actual y reinicializa
   *        el lector para la siguiente lectura.
   *
   * FIX: varios clones del MFRC522 (no le pasa a los NXP originales)
   * quedan en un estado del que PICC_IsNewCardPresent() no se recupera
   * de forma confiable después de un HaltA() simple, especialmente si
   * hubo algún error de CRC/comunicación SPI en el medio. Reinicializar
   * con PCD_Init() después de cada tarjeta soluciona esto a costa de
   * unos pocos milisegundos extra — mucho más barato que perder la
   * capacidad de leer tarjetas hasta el próximo reset físico.
   */
   void RFIDColleague::haltCard() {
      _rfid.PICC_HaltA();
      _rfid.PCD_Init();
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