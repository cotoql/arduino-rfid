#pragma once

// ============================================================
//  com::elemental::principal::config
//  Pines, constantes y UIDs autorizados
// ============================================================

namespace com {
namespace elemental {
namespace principal {

  // ── Pines SPI / MFRC522 ──────────────────────────────────
  constexpr byte SS_PIN      = 9;   // Slave Select (SDA)
  constexpr byte RST_PIN     = 5;   // Reset
  constexpr byte MEGA_SS_PIN = 53;  // Obligatorio OUTPUT en Mega

  // ── Serial ───────────────────────────────────────────────
  constexpr long SERIAL_BAUD = 9600;

  // ── RFID ─────────────────────────────────────────────────
  constexpr byte UID_LENGTH           = 4;
  constexpr byte NUM_AUTHORIZED_CARDS = 3;

  // ── Tarjetas autorizadas ──────────────────────────────────
  const byte AUTHORIZED_UIDS[NUM_AUTHORIZED_CARDS][UID_LENGTH] = {
    { 0x23, 0x81, 0x75, 0x11 },  // Tarjeta 1 — reemplazar con UID real
    { 0xE4, 0x6A, 0x13, 0x07 },  // Tarjeta 2 — reemplazar con UID real
    { 0xAA, 0xBB, 0xCC, 0xDD }   // Tarjeta 3 — reemplazar con UID real
  };

  // ── Tiempos ──────────────────────────────────────────────
  constexpr unsigned int DELAY_AFTER_CARD_MS = 1000;
  constexpr unsigned int DELAY_INIT_MS       = 50;

} // namespace principal
} // namespace elemental
} // namespace com
