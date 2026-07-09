#pragma once

// ============================================================
//  com::elemental::biblioteca::display::LCDDisplay
//  Maneja una pantalla LCD 20x4 vía I2C (módulo PCF8574).
//  Cada mensaje se envía en paralelo a LCD y Serial.
//
//  Dependencia: LiquidCrystal_I2C
//  Instalar en PlatformIO → platformio.ini:
//    lib_deps = marcoschwartz/LiquidCrystal_I2C @ ^1.1.4
//
//  CAMBIO (patrón Mediator): ahora extiende Colleague. No pasa
//  a ser dueño de ninguna otra dependencia — sigue siendo un
//  componente puramente de salida. begin() ahora retorna bool
//  para cumplir el contrato de Colleague.
// ============================================================

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "../../principal/config.h"
#include "../mediator/Colleague.h"

namespace com {
namespace elemental {
namespace biblioteca {
namespace display {

  class LCDDisplay : public com::elemental::biblioteca::mediator::Colleague {
  public:
    // ── Constructor ────────────────────────────────────────
    // i2cAddress : dirección I2C del módulo (ver config.h)
    // cols / rows: dimensiones de la pantalla (20x4)
    LCDDisplay(uint8_t i2cAddress, uint8_t cols, uint8_t rows);

    // ── Inicialización ─────────────────────────────────────
    // Llama a lcd.init() y enciende el backlight.
    bool begin() override;

    // ── Escritura básica ───────────────────────────────────

    // Escribe texto en una fila específica (0-3), limpia esa fila antes.
    void printLine(uint8_t row, const String &text);
    void printLine(uint8_t row, const __FlashStringHelper *text);

    // Escribe texto en columna y fila exactas (sin limpiar).
    void printAt(uint8_t col, uint8_t row, const String &text);

    // ── Mensajes de sistema ────────────────────────────────
    void showReady();
    void showScanning(const String &uid);
    void showGranted();
    void showDenied();

    // ── Utilidades ─────────────────────────────────────────
    void clear();
    void clearLine(uint8_t row);

  private:
    LiquidCrystal_I2C _lcd;
    uint8_t _cols;
    uint8_t _rows;

    String padLine(const String &text);
    void echoSerial(uint8_t row, const String &text);
  };

} // namespace display
} // namespace biblioteca
} // namespace elemental
} // namespace com
