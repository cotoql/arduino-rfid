// ============================================================
//  main.cpp — Punto de entrada
//  Solo setup() y loop(). Toda la lógica en los paquetes:
//    com::elemental::principal
//    com::elemental::biblioteca::rfid
//    com::elemental::biblioteca::utils
// ============================================================

#include <Arduino.h>
#include "com/elemental/principal/config.h"
#include "com/elemental/principal/RFIDController.h"

using namespace com::elemental::principal;

RFIDController rfid(SS_PIN, RST_PIN);

// ════════════════════════════════════════════════════════════
void setup() {
  Serial.begin(SERIAL_BAUD);
  while (!Serial);

  if (!rfid.begin()) {
    while (true);  // Error crítico: detener ejecución
  }
}

// ════════════════════════════════════════════════════════════
void loop() {
  rfid.update();
}
