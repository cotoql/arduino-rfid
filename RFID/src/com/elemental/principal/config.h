#pragma once

// ============================================================
//  com::elemental::principal::config
//  Pines, constantes, UIDs y configuración de red
// ============================================================

namespace com {
namespace elemental {
namespace principal {

  // ── Pines SPI / MFRC522 ──────────────────────────────────
  constexpr byte SS_PIN      = 9;
  constexpr byte RST_PIN     = 5;
  constexpr byte MEGA_SS_PIN = 53;

  // ── Serial ───────────────────────────────────────────────
  constexpr long SERIAL_BAUD    = 9600;
  constexpr long ESP_SERIAL_BAUD = 115200;  // Serial3 → ESP-01

  // ── LCD I2C (PCF8574) ────────────────────────────────────
  constexpr uint8_t LCD_I2C_ADDRESS = 0x27;
  constexpr uint8_t LCD_COLS        = 20;
  constexpr uint8_t LCD_ROWS        = 4;

  // ── RFID ─────────────────────────────────────────────────
  constexpr byte UID_LENGTH           = 4;
  constexpr byte NUM_AUTHORIZED_CARDS = 3;

  const byte AUTHORIZED_UIDS[NUM_AUTHORIZED_CARDS][UID_LENGTH] = {
    { 0x23, 0x81, 0x75, 0x11 },
    { 0xE4, 0x6A, 0x13, 0x07 },
    { 0xAA, 0xBB, 0xCC, 0xDD }
  };

  // ── Tiempos ──────────────────────────────────────────────
  constexpr unsigned int DELAY_AFTER_CARD_MS = 2000;
  constexpr unsigned int DELAY_INIT_MS       = 50;

  // ── WiFi ─────────────────────────────────────────────────
  const char WIFI_SSID[]     = "TuRedWiFi";       // ← cambiar
  const char WIFI_PASSWORD[] = "TuPassword";      // ← cambiar

  // ── Servidor REST ─────────────────────────────────────────
  const char SERVER_HOST[] = "rfid-k9d1.onrender.com";
  constexpr uint16_t SERVER_PORT     = 80;
  constexpr unsigned int HTTP_TIMEOUT_MS = 8000;  // 8 s máximo espera

} // namespace principal
} // namespace elemental
} // namespace com

// ── PIR Sensor ───────────────────────────────────────────────
// Pin central del HC-SR501 (señal OUT)
// VCC → 5V, GND → GND, OUT → pin definido abajo
constexpr byte PIR_PIN = 2;  // ← cambiar si usas otro pin

// Tiempo mínimo entre detecciones para evitar disparos repetidos
constexpr unsigned int PIR_COOLDOWN_MS = 5000;  // 5 segundos

// Endpoint REST para registrar detección de presencia
const char PIR_ENDPOINT[] = "/presencia";
