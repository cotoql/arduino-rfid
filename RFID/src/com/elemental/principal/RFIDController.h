        #pragma once

// ============================================================
//  com::elemental::principal::RFIDController
//  Clase principal del sistema de control de acceso RFID.
//  Orquesta la inicialización, lectura y verificación
//  delegando utilidades a com::elemental::biblioteca::*
// ============================================================

#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include "config.h"
#include "../biblioteca/rfid/RFIDUtils.h"
#include "../biblioteca/utils/SerialUtils.h"

namespace com {
namespace elemental {
namespace principal {

  class RFIDController {
  public:
    // Recibe los pines SS y RST para construir el objeto MFRC522
    RFIDController(byte ssPin, byte rstPin);

    // Inicializa SPI, módulo y verifica comunicación.
    // Retorna true si el módulo respondió correctamente.
    bool begin();

    // Llamar desde loop(): detecta tarjeta, verifica y actúa.
    void update();

  private:
    MFRC522 _rfid;

    void grantAccess();
    void denyAccess();
  };

} // namespace principal
} // namespace elemental
} // namespace com
