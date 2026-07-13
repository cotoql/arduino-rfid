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

  // ── freeRam ─────────────────────────────────────────────────
  // Técnica estándar en AVR: no hay malloc_info, así que se mide
  // la distancia entre el final del heap (__brkval, o el final
  // de las variables globales si el heap nunca se usó) y el
  // stack pointer actual. Esto da una aproximación confiable de
  // memoria libre real, incluyendo el efecto de fragmentación
  // (si el heap está muy fragmentado, mallocs grandes fallarán
  // aunque este número diga que "hay espacio" — pero una
  // tendencia descendente en el tiempo sí confirma fragmentación
  // o fugas progresivas).
  extern "C" char *__brkval;
  extern "C" char __heap_start;

  int freeRam() {
    char top;
    return (int)&top - (__brkval == 0 ? (int)&__heap_start : (int)__brkval);
  }

  // ── printFreeRam ────────────────────────────────────────────
  void printFreeRam() {
    Serial.print(F("[MEM] RAM libre: "));
    Serial.print(freeRam());
    Serial.println(F(" bytes"));
  }

} // namespace utils
} // namespace biblioteca
} // namespace elemental
} // namespace com