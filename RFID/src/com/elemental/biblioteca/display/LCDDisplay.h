#pragma once

// ============================================================
//  com::elemental::biblioteca::display::LCDDisplay
//  Maneja una pantalla LCD 20x4 vía I2C (módulo PCF8574).
//  Cada mensaje se envía en paralelo a LCD y Serial.
//
//  Dependencia: LiquidCrystal_I2C
//  Instalar en PlatformIO → platformio.ini:
//    lib_deps = marcoschwartz/LiquidCrystal_I2C @ ^1.1.4
// ============================================================

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "../../principal/config.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace display {

  class LCDDisplay {
  public:
    // ── Constructor ────────────────────────────────────────
    // i2cAddress : dirección I2C del módulo (ver config.h)
    // cols / rows: dimensiones de la pantalla (20x4)
    LCDDisplay(uint8_t i2cAddress, uint8_t cols, uint8_t rows);

    // ── Inicialización ─────────────────────────────────────
    // Llama a lcd.init() y enciende el backlight.
    void begin();

    // ── Escritura básica ───────────────────────────────────

    // Escribe texto en una fila específica (0-3), limpia esa fila antes.
    void printLine(uint8_t row, const String &text);
    void printLine(uint8_t row, const __FlashStringHelper *text);

    // Escribe texto en columna y fila exactas (sin limpiar).
    void printAt(uint8_t col, uint8_t row, const String &text);

    // ── Mensajes de sistema ────────────────────────────────
    // Plantillas predefinidas para el sistema RFID:

    // Línea 0: "  ACCESO RFID   "  (pantalla de bienvenida)
    // Línea 1: "Acerca tarjeta.."
    void showReady();

    // Línea 0: "UID DETECTADO:"
    // Línea 1: uid en formato HEX  (ej: 23:81:75:11)
    // Línea 2: "Verificando..."
    // Línea 3: en blanco
    void showScanning(const String &uid);

    // Línea 2: "✔ ACCESO OK"  (verde en serial)
    // Línea 3: en blanco
    void showGranted();

    // Línea 2: "✘ DENEGADO"   (rojo en serial)
    // Línea 3: en blanco
    void showDenied();

    // ── Utilidades ─────────────────────────────────────────
    // Limpia toda la pantalla
    void clear();

    // Limpia una fila específica (la rellena con espacios)
    void clearLine(uint8_t row);

  private:
    LiquidCrystal_I2C _lcd;
    uint8_t _cols;
    uint8_t _rows;

    // Rellena con espacios hasta el ancho de la pantalla
    String padLine(const String &text);

    // Envía a Serial con prefijo [LCD]
    void echoSerial(uint8_t row, const String &text);
  };

} // namespace display
} // namespace biblioteca
} // namespace elemental
} // namespace com
