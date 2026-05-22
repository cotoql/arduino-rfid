// ============================================================
//  main.cpp — Punto de entrada
//  Solo setup() y loop(). Toda la lógica en los paquetes:
//    com::elemental::principal
//    com::elemental::biblioteca::*
// ============================================================

#include <Arduino.h>
#include "com/elemental/principal/config.h"
#include "com/elemental/principal/RFIDController.h"

using namespace com::elemental::principal;

// SS_PIN y RST_PIN solo existen si RFID_ENABLED está activo.
// Si no, se pasan ceros — el constructor los ignora.
#ifdef RFID_ENABLED
  RFIDController controller(SS_PIN, RST_PIN);
#else
  RFIDController controller(0, 0);
#endif

// ════════════════════════════════════════════════════════════
void setup() {
  Serial.begin(SERIAL_BAUD);
  while (!Serial);

  if (!controller.begin()) {
    while (true);  // Error crítico: detener ejecución
  }
}

// ════════════════════════════════════════════════════════════
void loop() {
  controller.update();
}