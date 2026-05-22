// ============================================================
//  com::elemental::biblioteca::utils::SerialUtils — Implementación
// ============================================================

#include "SerialUtils.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace utils {

  // ── printSeparator ──────────────────────────────────────────
  void printSeparator() {
    Serial.println(F("════════════════════════════════════════"));
  }

  // ── printHeader ─────────────────────────────────────────────
  void printHeader(const __FlashStringHelper *title) {
    printSeparator();
    Serial.print(F("  "));
    Serial.println(title);
    printSeparator();
  }

  // ── printHexByte ────────────────────────────────────────────
  void printHexByte(byte value) {
    Serial.print(F("0x"));
    if (value < 0x10) Serial.print(F("0"));
    Serial.print(value, HEX);
  }

  // ── printHexArray ───────────────────────────────────────────
  void printHexArray(const byte *data, byte length) {
    for (byte i = 0; i < length; i++) {
      if (data[i] < 0x10) Serial.print(F("0"));
      Serial.print(data[i], HEX);
      if (i < length - 1) Serial.print(F(":"));
    }
    Serial.println();
  }

  // ── printOK ─────────────────────────────────────────────────
  void printOK(const __FlashStringHelper *msg) {
    Serial.print(F("[  OK  ] "));
    Serial.println(msg);
  }

  // ── printError ──────────────────────────────────────────────
  void printError(const __FlashStringHelper *msg) {
    Serial.print(F("[ ERR  ] "));
    Serial.println(msg);
  }

  // ── printWarn ───────────────────────────────────────────────
  void printWarn(const __FlashStringHelper *msg) {
    Serial.print(F("[ WARN ] "));
    Serial.println(msg);
  }

} // namespace utils
} // namespace biblioteca
} // namespace elemental
} // namespace com
