#pragma once

#include <Arduino.h>
#include "../../principal/config.h"
#include "../utils/SerialUtils.h"
#include "../mediator/Colleague.h"

// ============================================================
//  com::elemental::biblioteca::conmutador::Conmutador
//
//  CAMBIO (patrón Mediator): ahora extiende Colleague.
//  Se eliminó la referencia a LCDDisplay del constructor: en el
//  código original nunca se usaba (showClear() tenía el único
//  uso de _lcd comentado), así que era una dependencia muerta.
//  Si en el futuro el Conmutador necesita mostrar algo en LCD,
//  ahora el camino correcto es notificar un evento al Mediator
//  (_mediator->notify(this, ...)) y que sea el Mediator quien
//  decida usar su propia instancia de LCDDisplay — no que el
//  Conmutador la reciba directo.
//
//  FIX: el código original tenía un único _lastDetectionMs que
//  NUNCA se actualizaba (bug preexistente) — como resultado,
//  cooldownExpired() era casi siempre true y update() apagaba
//  todas las señales casi inmediatamente después de encendidas.
//  Ahora cada pin tiene su propio timestamp de activación
//  (_lastActivationMs[i]), así que:
//    1) setSignal(pin) sí registra cuándo se encendió ESE pin
//    2) update() apaga cada pin de forma independiente, cuando
//       pasó su propio cooldown — no el de otro pin.
//  Esto evita que, por ejemplo, la señal de presencia (que se
//  reactiva en cada loop mientras hay alguien en el cuarto)
//  mantenga encendidos los pines de acceso concedido/denegado
//  más tiempo del que corresponde.
// ============================================================

namespace com {
namespace elemental {
namespace biblioteca {
namespace conmutador {

  class Conmutador : public com::elemental::biblioteca::mediator::Colleague {
  public:
    Conmutador() = default;

    bool begin() override;
    void update() override;

    void setSignal(int pin);
    void resetSignal(int pin);

  private:
    // Un timestamp de activación por cada pin en CONMUTE_PINS
    // (mismo índice que el arreglo, no que el número de pin físico).
    unsigned long _lastActivationMs[com::elemental::principal::NUM_CONMUTE_PINS] = {0};

    // FIX: sin esto, update() llamaba resetSignal() sobre CUALQUIER
    // pin cuyo cooldown "expiró" — y como _lastActivationMs empieza
    // en 0 para todos, a los 5s de uptime TODOS los pines parecían
    // tener el cooldown vencido, aunque nunca se hubiera llamado
    // setSignal() sobre ellos. Ahora solo se resetea un pin si
    // realmente está marcado como activo.
    bool _activo[com::elemental::principal::NUM_CONMUTE_PINS] = {false};

    // Retorna el índice dentro de CONMUTE_PINS para un pin físico dado,
    // o -1 si ese pin no es gestionado por este Conmutador.
    int indexOf(int pin) const;

    bool cooldownExpired(int index) const;
  };

} // namespace conmutador
} // namespace biblioteca
} // namespace elemental
} // namespace com