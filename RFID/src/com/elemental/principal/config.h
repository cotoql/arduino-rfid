#pragma once

#include <Arduino.h>
#include "wifiConfig.h"

// ============================================================
//  com::elemental::principal::config
//  Pines, constantes, UIDs y configuración de red
// ============================================================

// ── FLAGS de funcionalidades opcionales ──────────────────────
// Comenta una línea para deshabilitar esa funcionalidad.
// El compilador excluirá todo el código relacionado.
#define RFID_ENABLED      // Lector RFID MFRC522 activo
#define WIFI_ENABLED      // WiFi y llamadas REST activas
#define PIR_REPORT_WIFI  // Reportar PIR al servidor (requiere WIFI_ENABLED)

#if defined(RFID_ENABLED) && defined(WIFI_ENABLED)
  #warning "RFID_ENABLED y WIFI_ENABLED están activos. Asegúrate de que el programa maneje ambos correctamente."
  constexpr int RFID_ID = 3;
#endif

// ── Validaciones de dependencias entre flags ──────────────────
#if defined(PIR_REPORT_WIFI) && !defined(WIFI_ENABLED)
  #undef PIR_REPORT_WIFI
  #warning "PIR_REPORT_WIFI requiere WIFI_ENABLED. Se deshabilitó automáticamente."
#endif

namespace com {
namespace elemental {
namespace principal {


  // --- WIFI ------------------------------------------------
  #ifdef WIFI_ENABLED
   constexpr const char*  SERVER_HOST     = SERVER_HOST_STR;
  constexpr uint16_t      SERVER_PORT     = SERVER_PORT_NUM;
  constexpr unsigned int  HTTP_TIMEOUT_MS = HTTP_TIMEOUT_MS_NUM;
  constexpr const char*   API_KEY         = API_KEY_STR;
   #endif
  // --- END WIFI --------------------------------------------
  
 
  
 

  // -- SERIAL ------------------------------------------------
  constexpr long SERIAL_BAUD     = 9600;
  constexpr long ESP_SERIAL_BAUD = 115200;
  // -- END SERIAL --------------------------------------------

  // -- LCD (I2C) ---------------------------------------------
  constexpr byte LCD_I2C_ADDRESS = 0x27;
  constexpr uint8_t LCD_COLS     = 20;
  constexpr uint8_t LCD_ROWS     = 4;
  // -- END LCD (I2C) -----------------------------------------

  
  

  // -- RFID (MFRC522) ------------------------------------------
  #ifdef RFID_ENABLED
    constexpr byte SS_PIN                      = 38;
    constexpr byte RST_PIN                     = 39;
    constexpr byte MEGA_SS_PIN                 = 53;
    constexpr byte UID_LENGTH                  = 4;
    constexpr byte NUM_AUTHORIZED_CARDS        = 3;
    constexpr byte GRANT_PIN                   = 32;
    constexpr byte DENIED_PIN                  = 33;
    constexpr unsigned int RFID_COOLDOWN_MS    = 2000;
    constexpr unsigned int DELAY_INIT_MS       = 50;
    constexpr unsigned int DELAY_AFTER_CARD_MS = 2000; // tiempo de espera después de procesar una tarjeta antes de volver a leer otra

    const byte AUTHORIZED_UIDS[NUM_AUTHORIZED_CARDS][UID_LENGTH] = {
      { 0x23, 0x81, 0x75, 0x11 },
      { 0xE4, 0x6A, 0x13, 0x07 },
      { 0xAA, 0xBB, 0xCC, 0xDD }
    };
  
  #endif


  
// -- END RFID (MFRC522) --------------------------------------


  // -- Conmutadores (relés) ------------------------------
    constexpr byte CONMUTE_PINS [6] = {32, 33, 34, 35, 36, 37}; // Pines de salida para conmutadores
    constexpr byte NUM_CONMUTE_PINS = sizeof(CONMUTE_PINS) / sizeof(CONMUTE_PINS[0]);
    constexpr unsigned int CONMUTE_COOLDOWN_MS = 5000;
// -- END Conmutadores (relés) --------------------------

  // -- PIR Sensor ------------------------------
  constexpr byte         NUM_PIR_SENSORS         = 1; // ajustar si se agregan más sensores PIR
  constexpr byte         SENSOR_PINS [1]         = {41}; // pin del primer sensor PIR; los siguientes usarán PIR_PIN+1, PIR_PIN+2, etc.
  constexpr byte         PIR_PIN                 = 41;
  constexpr unsigned int PIR_COOLDOWN_MS         = 5000;
  constexpr byte         PIR_CALIBRATION_SECONDS = 30;
  constexpr int          PIR_SENSOR_ID           = 3;  // Identificador del sensor en la BD

  #ifdef PIR_REPORT_WIFI
    const char PIR_ENDPOINT[] = "/presencia";
  #endif
  // -- END PIR Sensor --------------------------

} // namespace principal
} // namespace elemental
} // namespace com
