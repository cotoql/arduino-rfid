PINES RFID

| MFRC522 | Mega 2560 | Color    | Función        |
|---------|-----------|----------|----------------|
| SDA     | Pin 53    | Rojo     | SS (Chip Select)| ** Pin 9
| SCK     | Pin 52    | Amarillo | Clock SPI      |
| MOSI    | Pin 51    | Verde    | Datos → módulo |
| MISO    | Pin 50    | Azul     | Datos ← módulo |
| IRQ     | —         | —        | Sin conectar   |
| GND     | GND       | Negro    | Tierra         |
| RST     | Pin 5     | Morado   | Reset          |
| 3.3V    | 3.3V      | Naranja  | Alimentación   |



PINES PIR
| IN     |  OUT (señal)
|-----------------------
| Pin 2  | Pin 12
| Pin 3  | Pin 47 *
| Pin 4  | Pin 11 *
|-----------------------
* opcional

Señal de uso LCD 16x04
| IN     |  OUT (señal)
|-----------------------
|  SDA      | Pin 20
|  SCL      | Pin 21
|-----------------------


Señal de uso RFID leds
| IN     |  OUT (señal)
|-----------------------
|        | Pin 32
|        | Pin 33
|-----------------------


Señales para conmutadores (actuadores)
| IN     |  OUT (señal)
|-----------------------
|        | Pin 32  // SCR
|        | Pin 33  // SCR
|        | Pin 34  // rele
|        | Pin 35  // rele
|        | Pin 36  // Triac
|        | Pin 37  // Triac
|-----------------------



Total de pines
Pines (2,3,4,5,...,9,11,12,13,...,20,21,...,32,33,34,35,36,37,38,39,... ,50,51,52,53)


Versión 1.0 
No tiene control de actuadores

Versión 1.1
- Maneja actuadores para RFID (true) y para PIR con movimiento detectado

Versión 1.2
Debe mover el RFIDController como parte del paquete RFID
Debe crearse un controlador nuevo que implemente el patrón MEDIATOR
Mediador
|_________ Colaborador
|_________ Colaborador


Version 3.0
RestClient
      │
      ▼
 HttpClient
      │
      ▼
 WiFiManager
      │
      ▼
 ESPAtDriver
      │
      ▼
 HardwareSerial

     core/

        RingBuffer.h
        RingBuffer.cpp

        ESPAtDriver.h
        ESPAtDriver.cpp

        CommandQueue.h
        CommandQueue.cpp

    wifi/

        WiFiManager.h
        WiFiManager.cpp

    http/

        HttpClient.h
        HttpClient.cpp

    rest/

        RestClient.h
        RestClient.cpp