#pragma once

// ============================================================
//  com::elemental::biblioteca::utils::SerialUtils
//  Funciones genéricas reutilizables en cualquier proyecto:
//    · Separadores y encabezados visuales en Serial
//    · Impresión de bytes y arreglos en HEX
//    · Mensajes de estado estandarizados (OK / ERROR / WARN)
// ============================================================

#include <Arduino.h>

namespace com {
namespace elemental {
namespace biblioteca {
namespace utils {

  // Imprime una línea separadora: ══════════════════
  void printSeparator();

  // Imprime un encabezado enmarcado con título
  void printHeader(const __FlashStringHelper *title);

  // Imprime un byte en HEX con prefijo "0x" (ej: 0x0F)
  void printHexByte(byte value);

  // Imprime un arreglo de bytes en HEX separados por ':'
  void printHexArray(const byte *data, byte length);

  // Imprime "[  OK  ] mensaje"
  void printOK(const __FlashStringHelper *msg);

  // Imprime "[ ERR  ] mensaje"
  void printError(const __FlashStringHelper *msg);

  // Imprime "[ WARN ] mensaje"
  void printWarn(const __FlashStringHelper *msg);

  // ── DIAGNÓSTICO DE MEMORIA ─────────────────────────────────
  // Retorna bytes libres entre el heap y el stack. Útil para
  // detectar fragmentación de memoria por uso intensivo de String.
  // En AVR (Mega2560) no hay malloc_info real, así que se calcula
  // la distancia entre el extremo del heap dinámico y el stack pointer.
  int freeRam();

  // Imprime "[MEM] RAM libre: N bytes" — llamar periódicamente
  // (ej: al inicio y al final de cada ciclo de RestClient::post())
  // para ver si la tendencia es decreciente en el tiempo.
  void printFreeRam();

} // namespace utils
} // namespace biblioteca
} // namespace elemental
} // namespace com