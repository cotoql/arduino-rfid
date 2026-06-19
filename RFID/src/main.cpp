// ============================================================
//  main.cpp — Punto de entrada
//  Solo setup() y loop(). Toda la lógica en los paquetes:
//    com::elemental::principal
//    com::elemental::biblioteca::*
// ============================================================

#include <Arduino.h>
#include "com/elemental/principal/config.h"
#include "com/elemental/controller/RFIDController.h"


using namespace com::elemental::principal;

// SS_PIN y RST_PIN solo existen si RFID_ENABLED está activo.
// Si no, se pasan ceros — el constructor los ignora.
#ifdef RFID_ENABLED
  RFIDController controller(SS_PIN, RST_PIN);
#else
  RFIDController controller(0, 0);
#endif


/**
   * @brief Configura el entorno de ejecución 
  *  - Inicializa Serial
  *  - Inicializa el controlador RFID (LCD, MFRC522, WiFiManager, RestClient, PIR)
  *  - Muestra mensajes de estado en el LCD y Serial
  *  - Si ocurre un error crítico, detiene la ejecución
  *  Ejemplo de uso:
  *    void setup() {
  *      if (!controller.begin()) {       
  *        while (true); // Error crítico: detener ejecución
  *      }
  *    }  
   */
void setup() {
  
  Serial.begin(SERIAL_BAUD);
  Serial.println(F("Inicio del programa"));
  while (!Serial);
  if (!controller.begin()) {
    Serial.println(F("Error crítico: no se pudo iniciar el controlador RFID"));
    while (true);  // Error crítico: detener ejecución
  }
}

/**
 * @brief Ejecuta el bucle principal
 */
void loop() {
  //Serial.println(F("Ejecutando loop principal"));
  controller.update();
}