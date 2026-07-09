#pragma once

#include "../../principal/config.h"
#ifdef RFID_ENABLED

// ============================================================
//  com::elemental::biblioteca::rfid::RFIDColleague
//
//  Colleague que encapsula TODO el trato directo con el MFRC522:
//  inicialización SPI, lectura de tarjetas, verificación local
//  de autorización (modo sin WiFi).
//
//  CAMBIO: esta clase no existía antes — la lógica vivía
//  directamente dentro de RFIDController (miembro MFRC522 _rfid
//  + métodos processCard/uidToString). Se extrajo para que el
//  RFIDController deje de "ser" el lector RFID y pase a ser
//  solo su orquestador (Mediator).
//
//  Responsabilidad de este Colleague: detectar una tarjeta nueva
//  y notificar al Mediator con el UID leído
//  (Evento::RFID_TARJETA_LEIDA). NO decide si el acceso se
//  concede o deniega, ni toca LCD/REST/Conmutador — eso es
//  trabajo del Mediator, que sí conoce a esos otros colaboradores.
// ============================================================

#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include "../mediator/Colleague.h"
#include "RFIDUtils.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace rfid {

  class RFIDColleague : public com::elemental::biblioteca::mediator::Colleague {
  public:
    RFIDColleague(byte ssPin, byte rstPin);

    // Inicializa pines, SPI y el módulo MFRC522.
    // Retorna false si no hay comunicación SPI con el lector.
    bool begin() override;

    // Revisa si hay una tarjeta nueva; si la hay, la lee y
    // notifica Evento::RFID_TARJETA_LEIDA con el UID como payload.
    void update() override;

    // Verificación local (modo sin WiFi) contra la lista de
    // UIDs autorizados en config.h, sobre la última tarjeta leída.
    bool isCurrentUidAuthorized();

    // Detiene la comunicación con la tarjeta actual (PICC_HaltA).
    // Expuesto como método público en vez de llamarse dentro de
    // update(): el momento exacto de "soltar" la tarjeta depende
    // de cuándo el Mediator termine de mostrar el resultado en LCD,
    // no de cuándo el lector terminó de leer el UID.
    void haltCard();

  private:
    MFRC522 _rfid;

    String uidToString(MFRC522::Uid *uid);
  };

} // namespace rfid
} // namespace biblioteca
} // namespace elemental
} // namespace com

#endif // RFID_ENABLED
