#pragma once

#include <Arduino.h>

// ============================================================
//  com::elemental::principal::config
//  Pines, constantes, UIDs y configuración de red
// ============================================================

// ── FLAGS de funcionalidades opcionales ──────────────────────
// Comenta una línea para deshabilitar esa funcionalidad.
// El compilador excluirá todo el código relacionado.
//#define RFID_ENABLED      // Lector RFID MFRC522 activo
//#define WIFI_ENABLED      // WiFi y llamadas REST activas
// #define PIR_REPORT_WIFI  // Reportar PIR al servidor (requiere WIFI_ENABLED)

// ── Validaciones de dependencias entre flags ──────────────────
#if defined(PIR_REPORT_WIFI) && !defined(WIFI_ENABLED)
  #undef PIR_REPORT_WIFI
  #warning "PIR_REPORT_WIFI requiere WIFI_ENABLED. Se deshabilitó automáticamente."
#endif

namespace com {
namespace elemental {
namespace principal {

  // ── Serial ───────────────────────────────────────────────
  constexpr long SERIAL_BAUD     = 9600;
  constexpr long ESP_SERIAL_BAUD = 115200;

  // ── LCD I2C (PCF8574) ────────────────────────────────────
  constexpr uint8_t LCD_I2C_ADDRESS = 0x27;
  constexpr uint8_t LCD_COLS        = 20;
  constexpr uint8_t LCD_ROWS        = 4;

  // ── Tiempos ──────────────────────────────────────────────
  constexpr unsigned int DELAY_AFTER_CARD_MS = 2000;
  constexpr unsigned int DELAY_INIT_MS       = 50;

  // ── RFID (solo si RFID_ENABLED está definido) ─────────────
  #ifdef RFID_ENABLED
    constexpr byte SS_PIN      = 9;
    constexpr byte RST_PIN     = 5;
    constexpr byte MEGA_SS_PIN = 53;

    constexpr byte UID_LENGTH           = 4;
    constexpr byte NUM_AUTHORIZED_CARDS = 3;

    const byte AUTHORIZED_UIDS[NUM_AUTHORIZED_CARDS][UID_LENGTH] = {
      { 0x23, 0x81, 0x75, 0x11 },
      { 0xE4, 0x6A, 0x13, 0x07 },
      { 0xAA, 0xBB, 0xCC, 0xDD }
    };
  #endif

  // ── WiFi (solo si WIFI_ENABLED está definido) ─────────────
  #ifdef WIFI_ENABLED
    const char WIFI_SSID[]     = "TuRedWiFi";   // ← cambiar
    const char WIFI_PASSWORD[] = "TuPassword";  // ← cambiar

    const char SERVER_HOST[]   = "rfid-k9d1.onrender.com";
    constexpr uint16_t     SERVER_PORT     = 80;
    constexpr unsigned int HTTP_TIMEOUT_MS = 8000;
  #endif

  // ── PIR Sensor ───────────────────────────────────────────
  constexpr byte         PIR_PIN         = 2;
  constexpr unsigned int PIR_COOLDOWN_MS = 5000;

  #ifdef PIR_REPORT_WIFI
    const char PIR_ENDPOINT[] = "/presencia";
  #endif

} // namespace principal
} // namespace elemental
} // namespace com
