#pragma once



#include <Arduino.h>
#include "../../principal/config.h"
#include "../utils/SerialUtils.h"
#include "../display/LCDDisplay.h"


namespace com {
namespace elemental {
namespace biblioteca {
namespace conmutador {


  typedef void (*MotionCallback)();

  class Conmutador {
  public:
 
    Conmutador(com::elemental::biblioteca::display::LCDDisplay &lcd);

    void begin();

    //  Ciclo principal 
    // Llamar desde loop()
    void update();

    void setSignal(int pin);
    void resetSignal(int pin);

  private:
    com::elemental::biblioteca::display::LCDDisplay *_lcd;
    bool           _lastState;
    unsigned long  _lastDetectionMs;


    bool cooldownExpired() const;
    void showDetected();
    void showClear();
    
  };

} // namespace conmutador
} // namespace biblioteca
} // namespace elemental
} // namespace com
