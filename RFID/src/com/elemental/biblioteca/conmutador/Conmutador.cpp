#include <Arduino.h>
#include "Conmutador.h"

namespace com        {
namespace elemental  {
namespace biblioteca {
namespace conmutador {
// ---------- INI ------------------

  using namespace com::elemental::principal;
  namespace serialib = com::elemental::biblioteca::utils;

  bool Conmutador::begin() {
    for (byte i = 0; i < NUM_CONMUTE_PINS; i++) {
      pinMode(CONMUTE_PINS[i], OUTPUT);
    }
    return true;
  }

  /**
   * @brief Apaga (uno por uno) los pines cuyo cooldown ya expiró
   *  FIX: antes se comparaba un único _lastDetectionMs (que además
   *  nunca se actualizaba) contra TODOS los pines a la vez. Ahora
   *  cada pin tiene su propio timestamp: uno puede seguir prendido
   *  mientras otro ya se apagó, según cuándo se activó cada uno.
   *
   *  FIX 2: además, ahora solo se resetea un pin si _activo[i] es
   *  true. Antes, como _lastActivationMs empezaba en 0 para todos,
   *  el cooldown de CUALQUIER pin (incluso uno que nunca se había
   *  encendido) "expiraba" a los 5s de uptime, y update() mandaba
   *  digitalWrite(LOW) sobre pines que nadie había activado nunca.
   */
  void Conmutador::update() {
    for (byte i = 0; i < NUM_CONMUTE_PINS; i++) {
      if (_activo[i] && cooldownExpired(i)) {
        resetSignal(CONMUTE_PINS[i]);
      }
    }
  }

  /**
   * @brief Enciende un pin y registra el momento de activación
   *  FIX: esta era la línea que faltaba en el código original —
   *  sin ella, cooldownExpired() no tenía forma de saber cuándo
   *  se había encendido el pin, y siempre daba "true".
   */
  void Conmutador::setSignal(int pin) {
    digitalWrite(pin, HIGH);

    int idx = indexOf(pin);
    if (idx >= 0) {
      _lastActivationMs[idx] = millis();
      _activo[idx] = true;
    }
  }

  void Conmutador::resetSignal(int pin) {
    digitalWrite(pin, LOW);

    int idx = indexOf(pin);
    if (idx >= 0) {
      _activo[idx] = false;
    }
  }

  int Conmutador::indexOf(int pin) const {
    for (byte i = 0; i < NUM_CONMUTE_PINS; i++) {
      if (CONMUTE_PINS[i] == pin) return i;
    }
    return -1; // pin no gestionado por este Conmutador
  }

  bool Conmutador::cooldownExpired(int index) const {
    return (millis() - _lastActivationMs[index]) >= CONMUTE_COOLDOWN_MS;
  }

// ------------- END -------------------
}   // namespace conmutador
} // namespace biblioteca
} // namespace elemental
} // namespace com