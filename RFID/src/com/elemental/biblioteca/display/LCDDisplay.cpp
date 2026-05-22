// ============================================================
//  com::elemental::biblioteca::display::LCDDisplay — Implementación
// ============================================================

#include "LCDDisplay.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace display {

  // ── Constructor ──────────────────────────────────────────────
  LCDDisplay::LCDDisplay(uint8_t i2cAddress, uint8_t cols, uint8_t rows)
    : _lcd(i2cAddress, cols, rows), _cols(cols), _rows(rows) {}

  // ── begin() ──────────────────────────────────────────────────
  void LCDDisplay::begin() {
    _lcd.init();
    _lcd.backlight();
    _lcd.clear();
  }

  // ── printLine() — String ─────────────────────────────────────
  void LCDDisplay::printLine(uint8_t row, const String &text) {
    if (row >= _rows) return;
    String line = padLine(text);
    _lcd.setCursor(0, row);
    _lcd.print(line);
    echoSerial(row, line);
  }

  // ── printLine() — Flash string (F()) ─────────────────────────
  void LCDDisplay::printLine(uint8_t row, const __FlashStringHelper *text) {
    printLine(row, String(text));
  }

  // ── printAt() ────────────────────────────────────────────────
  void LCDDisplay::printAt(uint8_t col, uint8_t row, const String &text) {
    if (row >= _rows || col >= _cols) return;
    _lcd.setCursor(col, row);
    _lcd.print(text);
    Serial.print(F("[LCD] ("));
    Serial.print(col);
    Serial.print(F(","));
    Serial.print(row);
    Serial.print(F(") "));
    Serial.println(text);
  }

  // ── showReady() ───────────────────────────────────────────────
  void LCDDisplay::showReady() {
    clear();
    printLine(0, F("  CONTROL DE ACCESO "));
    printLine(1, F("  Sistema RFID v1.0 "));
    printLine(2, F("                    "));
    printLine(3, F(" Acerca tu tarjeta  "));
  }

  // ── showScanning() ────────────────────────────────────────────
  void LCDDisplay::showScanning(const String &uid) {
    printLine(0, F("  Tarjeta detectada "));
    printLine(1, F("UID:"));
    printAt(4, 1, uid);
    printLine(2, F("  Verificando...    "));
    clearLine(3);
  }

  // ── showGranted() ─────────────────────────────────────────────
  void LCDDisplay::showGranted() {
    printLine(2, F("  >> ACCESO OK <<   "));
    printLine(3, F("  Bienvenido!       "));
    Serial.println(F("[LCD] ✔ ACCESO CONCEDIDO"));
  }

  // ── showDenied() ──────────────────────────────────────────────
  void LCDDisplay::showDenied() {
    printLine(2, F("  >> DENEGADO <<    "));
    printLine(3, F("  Tarjeta invalida  "));
    Serial.println(F("[LCD] ✘ ACCESO DENEGADO"));
  }

  // ── clear() ───────────────────────────────────────────────────
  void LCDDisplay::clear() {
    _lcd.clear();
    Serial.println(F("[LCD] --- pantalla limpia ---"));
  }

  // ── clearLine() ───────────────────────────────────────────────
  void LCDDisplay::clearLine(uint8_t row) {
    printLine(row, F("                    "));
  }

  // ════════════════════════════════════════════════════════════
  //  MÉTODOS PRIVADOS
  // ════════════════════════════════════════════════════════════

  // Rellena con espacios hasta _cols para limpiar residuos
  String LCDDisplay::padLine(const String &text) {
    String result = text;
    while (result.length() < _cols) result += ' ';
    if (result.length() > _cols) result = result.substring(0, _cols);
    return result;
  }

  // Eco en Serial con prefijo [LCD] fila N:
  void LCDDisplay::echoSerial(uint8_t row, const String &text) {
    Serial.print(F("[LCD] fila "));
    Serial.print(row);
    Serial.print(F(": "));
    Serial.println(text);
  }

} // namespace display
} // namespace biblioteca
} // namespace elemental
} // namespace com
