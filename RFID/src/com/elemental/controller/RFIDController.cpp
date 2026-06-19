// ============================================================
//  com::elemental::principal::RFIDController — Implementación
// ============================================================

#include "RFIDController.h"

namespace com {
namespace elemental {
namespace principal {

  namespace serialib   = com::elemental::biblioteca::utils;

  #ifdef RFID_ENABLED
    namespace rfidlib  = com::elemental::biblioteca::rfid;
  #endif

  /**
   * @brief Constructor para el controlador RFID
   * @param ssPin Pin SS del MFRC522
   * @param rstPin Pin RST del MFRC522
    * Nota: los pines solo se usan si RFID_ENABLED está definido. De lo contrario, el constructor los ignora y el controlador funciona sin RFID.
   * Ejemplo de uso:
   *   RFIDController controller(SS_PIN, RST_PIN);  
   */
RFIDController::RFIDController(byte ssPin, byte rstPin)
    : _lcd(LCD_I2C_ADDRESS, LCD_COLS, LCD_ROWS)
    #ifdef RFID_ENABLED
      , _rfid(ssPin, rstPin)
    #endif
    #ifdef WIFI_ENABLED
      , _wifi(Serial3)
      , _rest(_wifi)
    #endif
  {
    for (byte i = 0; i < NUM_PIR_SENSORS; i++) {
        #ifdef PIR_REPORT_WIFI
          sensores[i] = new com::elemental::biblioteca::sensor::PIRSensor(SENSOR_PINS[i], _lcd, _rest);
        #else
          sensores[i] = new com::elemental::biblioteca::sensor::PIRSensor(SENSOR_PINS[i], _lcd);
        #endif
        //sensores[i]->begin(true);
    }
  }

  /**
   * @brief Inicializa el controlador RFID
   * @return true si la inicialización es exitosa, false en caso contrario
    *  - Inicializa el LCD  
    *  - Si RFID_ENABLED: inicializa el MFRC522 y verifica comunicación
    *  - Si WIFI_ENABLED: inicializa el WiFiManager y conecta al AP
    *  - Inicializa el sensor PIR
    *  - Muestra mensajes de estado en el LCD y Serial
    *  Nota: si ocurre un error crítico (como no detectar el MFRC522), el método retorna false y el programa principal debería detenerse.
    *  Ejemplo de uso:
    *    RFIDController controller(SS_PIN, RST_PIN);
    *    if (!controller.begin()) {
    *      while (true); // Error crítico: detener ejecución
    *    }  
   */
  bool RFIDController::begin() {
    _lcd.begin();
    _lcd.printLine(0, F("  Iniciando...      "));

    // -- RFID (opcional) ---
    #ifdef RFID_ENABLED
      pinMode      (MEGA_SS_PIN,  OUTPUT);
      pinMode      (SS_PIN,       OUTPUT);
      digitalWrite (SS_PIN,       HIGH);
      pinMode      (RST_PIN,      OUTPUT);
      digitalWrite (RST_PIN,      HIGH);
      delay        (DELAY_INIT_MS);

      SPI.begin();
      SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
      _rfid.PCD_Init();
      delay(DELAY_INIT_MS);

      byte version = _rfid.PCD_ReadRegister(MFRC522::VersionReg);
      if (version == 0x00 || version == 0xFF) {
        serialib::printError(F("Sin comunicacion SPI con MFRC522"));
        _lcd.printLine(1, F("  ERROR: Sin RFID   "));
        return false;
      }
      _rfid.PCD_Init();
      rfidlib::printFirmwareVersion(_rfid);
      serialib::printOK(F("MFRC522 listo"));
    #else
      Serial.println(F("[RFID] Deshabilitado por config"));
      _lcd.printLine(1, F("  Sin RFID          "));
    #endif

    // -- WiFi (opcional) ---
    #ifdef WIFI_ENABLED
      _lcd.printLine(1, F("  Conectando WiFi   "));
      if (!_wifi.begin()) {
        serialib::printError(F("Sin conexion WiFi"));
        _lcd.printLine(1, F("  ERROR: Sin WiFi   "));
      } else {
        serialib::printOK(F("WiFi sincronizado"));
        _lcd.printLine(1, F("  WiFi Time OK     "));
        _wifi.syncTime(SERVER_HOST, SERVER_PORT); 
        serialib::printOK(F("WiFi conectado"));
        _lcd.printLine(1, F("  WiFi OK           "));
      }
    #else
      Serial.println(F("[WiFi] Deshabilitado por config"));
      _lcd.printLine(1, F("  Sin WiFi          "));
    #endif

    // -- PIR (opcional) ---
    //_pir.begin();
    for (byte i = 0; i < NUM_PIR_SENSORS; i++) {
      sensores[i]->begin();
    }

    delay(1000);
    _lcd.showReady();
    return true;
  }

  /**
   * @brief Actualiza el estado del controlador RFID
   *  - Lee el sensor PIR
   *  - Si hay una tarjeta nueva, la procesa
   *  - Muestra resultados en LCD y Serial
   *  - Espera un momento antes de volver a estar listo para la siguiente tarjeta 
   */
  void RFIDController::update() {
    for (byte i = 0; i < NUM_PIR_SENSORS; i++) {
        sensores[i]->update();
    } // Actualiza el sensor PIR (si está habilitado)  
  
    #ifdef RFID_ENABLED
      if (!_rfid.PICC_IsNewCardPresent()) return;
      if (!_rfid.PICC_ReadCardSerial())   return;

      serialib::printSeparator();
      String uid = uidToString(&_rfid.uid);
      Serial.print(F("UID: "));
      Serial.println(uid);

      _lcd.showScanning(uid);
      processCard(uid);

      serialib::printSeparator();
      _rfid.PICC_HaltA();
      delay(DELAY_AFTER_CARD_MS);
      _lcd.showReady();
    #endif
  }

  //  Métodos RFID (solo si RFID_ENABLED) 
  #ifdef RFID_ENABLED


  /**
   * @brief Procesa una tarjeta RFID leída
   * @param uid UID de la tarjeta 
    *  - Si WIFI_ENABLED: envía un POST a /api/accesos con la información del evento (id_sensor, id_tag, tipo_evento, resultado, observacion)
    *  - Si no hay WiFi, verifica localmente si la tarjeta está autorizada y muestra mensaje de acceso concedido/denegado
    *  Ejemplo de uso:
    *   void processCard(const String &uid) {
    *     #ifdef WIFI_ENABLED
    *       // Construir JSON y enviar POST al servidor
    *     #else     
    *       // Verificar localmente y mostrar resultado
    *     #endif
    *   }
    *  Nota: este método se llama cada vez que se detecta una tarjeta nueva. 
    *        Si el servidor responde con un nombre asociado a la tarjeta, se muestra un mensaje de bienvenida en el LCD. 
    *        Si no, solo se muestra el resultado del acceso. Si ocurre un error al comunicarse
   */
  void RFIDController::processCard(const String &uid) {
   #ifdef WIFI_ENABLED

   //1. Verificar la tarjeta valida
   //2. Si es valida permitir el acceso
   //3. Si es invalida denegar el acceso
   //4. Reportar el acceso al servidor
    Serial.println(F("[REST] Registrando acceso..."));

    String body = String("{\"uid\":") + "\"" + uid + "\""
                + String(",\"id_sensor\":") + String(RFID_ID)
                + String(",\"tipo_evento\":\"RFID\"}");


    Serial.print(F("[REST] Body: "));
    Serial.println(body);

    com::elemental::biblioteca::network::JsonResponse resp = _rest.post("/api/accesos", body);

    if (!resp.ok) {
      Serial.println(F("[REST] No se pudo registrar el acceso"));
    } else {
      Serial.println(F("[REST] Acceso registrado OK"));
      String mensaje = resp.getValue("mensaje");
      bool permitido = resp.getValue("permitido");
      if (permitido && mensaje.length() > 0) {
         Serial.print(F("[REST] "));
         Serial.println(mensaje);
         _lcd.printLine(3, mensaje);
      }
    }
     #else
      Serial.println(F("[RFID] Verificando localmente..."));
      rfidlib::isAuthorized(&_rfid.uid) ? grantAccess() : denyAccess();
    #endif
  }

  void RFIDController::grantAccess() {
    serialib::printOK(F("ACCESO CONCEDIDO"));
    _lcd.showGranted();
  }

  void RFIDController::denyAccess() {
    serialib::printError(F("ACCESO DENEGADO"));
    _lcd.showDenied();
  }

  String RFIDController::uidToString(MFRC522::Uid *uid) {
    String result = "";
    for (byte i = 0; i < uid->size; i++) {
      if (uid->uidByte[i] < 0x10) result += "0";
      result += String(uid->uidByte[i], HEX);
      if (i < uid->size - 1) result += ":";
    }
    result.toUpperCase();
    return result;
  }

  #endif // RFID_ENABLED

} // namespace principal
} // namespace elemental
} // namespace com
