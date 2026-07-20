// ============================================================
//  com::elemental::principal::SistemaController — Implementación
//  ConcreteMediator del patrón Mediator (GoF)
// ============================================================

#include "SistemaController.h"

namespace com {
namespace elemental {
namespace principal {

namespace mediatorlib = com::elemental::biblioteca::mediator;
namespace pirlib      = com::elemental::biblioteca::sensor;

#ifdef RFID_ENABLED
namespace rfidlib = com::elemental::biblioteca::rfid;
#endif

// ════════════════════════════════════════════════════════════
//  Constructor
//  Crea cada colaborador con SUS dependencias técnicas (pines,
//  referencias a Serial), pero NO los conecta entre sí todavía.
//  Esa conexión (setMediator) ocurre en begin().
// ════════════════════════════════════════════════════════════
SistemaController::SistemaController(byte ssPin, byte rstPin)
    : _serial(SERIAL_BAUD)
    , _lcd(LCD_I2C_ADDRESS, LCD_COLS, LCD_ROWS)
    
#ifdef RFID_ENABLED
    , _rfid(ssPin, rstPin)
#endif
#ifdef WIFI_ENABLED
    ,_espDriver( Serial3,
                _wifiBuffer,
                _wifiParser,
                _wifiQueue
              )

    ,_wifi(_espDriver)
    ,_rest(_wifi)

#endif
    ,_conmutador()
{
  for (byte i = 0; i < NUM_PIR_SENSORS; i++) {
    sensores[i] = new pirlib::PIRSensor(SENSOR_PINS[i], i);
  }
}

// ════════════════════════════════════════════════════════════
//  begin() — configura TODAS las instancias
//  1) inyecta el mediador (this) en cada colaborador
//  2) llama a begin() de cada uno, en el orden que sus
//     dependencias de hardware exigen
// ════════════════════════════════════════════════════════════
bool SistemaController::begin() {
  _serial.setMediator(this);
  _serial.begin();

  _lcd.setMediator(this);
  _lcd.begin();
  _lcd.printLine(0, F("  Iniciando...      "));

#ifdef RFID_ENABLED
  pinMode(GRANT_PIN,  OUTPUT);
  pinMode(DENIED_PIN, OUTPUT);

  _rfid.setMediator(this);
  if (!_rfid.begin()) {
    _lcd.printLine(1, F("  ERROR: Sin RFID   "));
    return false;
  }
#else
  Serial.println(F("[RFID] Deshabilitado por config"));
  _lcd.printLine(1, F("  Sin RFID          "));
#endif

#ifdef WIFI_ENABLED
   _espDriver.begin(ESP_SERIAL_BAUD);
   delay(1000);
   _espDriver.send("AT");
   delay(1000);
   Command cmd;
   while(_espDriver.readCommand(cmd)){
      Serial.print("TIPO=");
      Serial.print((int)cmd.type());
      Serial.print(" DATA=");
      Serial.println(cmd.data());
   }

  _wifi.setMediator(this);
  _lcd.printLine(1, F("  Conectando WiFi   "));
  if (!_wifi.begin()) {
    _serial.printError(F("Sin conexion WiFi"));
    _lcd.printLine(1, F("  ERROR: Sin WiFi   "));
  } else {
    _serial.printOK(F("WiFi sincronizado"));
    _lcd.printLine(1, F("  WiFi Time OK     "));
    _wifi.syncTime(SERVER_HOST, SERVER_PORT);
    _serial.printOK(F("WiFi conectado"));
    _lcd.printLine(1, F("  WiFi OK           "));
  }

  _rest.setMediator(this);
  _rest.begin(); // no-op (default de Colleague), aquí solo por uniformidad
#else
  Serial.println(F("[WiFi] Deshabilitado por config"));
  _lcd.printLine(1, F("  Sin WiFi          "));
#endif

  for (byte i = 0; i < NUM_PIR_SENSORS; i++) {
    sensores[i]->setMediator(this);
    sensores[i]->begin();
  }
 
  // La calibración es solo tiempo de estabilización física del HC-SR501,
  // no toca nada específico de un sensor en particular — todos los PIR
  // se energizan al mismo tiempo que el Mega, así que UNA sola espera
  // alcanza para calibrarlos a todos a la vez (no hace falta repetirla
  // por cada sensor, eso solo alargaría el boot sin ningún beneficio).
  if (NUM_PIR_SENSORS > 0) {
    _lcd.printLine(2, F("  Calibrando PIR... "));
    sensores[0]->calibrate(PIR_CALIBRATION_SECONDS);
    _lcd.printLine(2, F("                    ")); // limpia el mensaje
  }

  _conmutador.setMediator(this);
  _conmutador.begin();

  delay(1000);
  _lcd.showReady();
  return true;
}

// ════════════════════════════════════════════════════════════
//  update() — pide a cada colaborador que se actualice.
//  Las decisiones de orquestación ocurren en notify(), invocado
//  sincrónicamente desde dentro del update() de cada colaborador
//  cuando detecta algo relevante (tarjeta leída, movimiento, etc.)
// ════════════════════════════════════════════════════════════
void SistemaController::update() {
#ifdef RFID_ENABLED
  _rfid.update();
#endif
  
  for (byte i = 0; i < NUM_PIR_SENSORS; i++) {
    sensores[i]->update();
  }

  _conmutador.update();
  
}

// ════════════════════════════════════════════════════════════
//  Mediator::notify() — punto único de orquestación
// ════════════════════════════════════════════════════════════
void SistemaController::notify(mediatorlib::Colleague *sender,
                             mediatorlib::Evento evento,
                             const String &payload) {
  switch (evento) {
    case mediatorlib::Evento::PIR_MOVIMIENTO_DETECTADO:
      handlePirDetectado(sender);
      break;

    case mediatorlib::Evento::PIR_MOVIMIENTO_CESADO:
      handlePirCesado();
      break;

    case mediatorlib::Evento::RFID_TARJETA_LEIDA:
      #ifdef RFID_ENABLED
      _serial.printOK(F("Tarjeta leída"));
        handleTarjetaLeida(payload);
      #endif
      break;
  }
}

// ════════════════════════════════════════════════════════════
//  Manejo de eventos PIR
//  (antes vivía dentro de PIRSensor::showDetected/showClear/reportToServer)
// ════════════════════════════════════════════════════════════
void SistemaController::handlePirDetectado(mediatorlib::Colleague *sender) {
  (void)sender; // disponible por si se necesita distinguir cuál PIR fue
  _serial.printWarn(F("MOVIMIENTO DETECTADO"));
  _conmutador.setSignal(CONMUTE_PINS[5]);
  _conmutador.setSignal(CONMUTE_PINS[4]);

#ifdef PIR_REPORT_WIFI
  reportPirToServer();
#endif
}

void SistemaController::handlePirCesado() {
  Serial.println(F("[PIR] Sin movimiento"));
  _conmutador.resetSignal(CONMUTE_PINS[5]);
}

#ifdef PIR_REPORT_WIFI
void SistemaController::reportPirToServer() {
  Serial.println(F("[PIR] Reportando al servidor..."));

  String body = "{";
  body += "\"id_sensor\":"   + String(PIR_SENSOR_ID)    + ",";
  body += "\"id_tag\":null,";
  body += "\"tipo_evento\":\"PIR\",";
  body += "\"resultado\":\"SOLO_MOVIMIENTO\",";
  body += "\"observacion\":\"Movimiento detectado Arduino\"";
  body += "}";

  com::elemental::biblioteca::network::JsonResponse resp = _rest.post("/api/accesos", body);

  if (resp.ok) {
    _serial.printOK(F("Presencia registrada"));
  } else {
    _serial.printError(F("Error al registrar presencia"));
    Serial.println(resp.body);
  }
}
#endif

// ════════════════════════════════════════════════════════════
//  Manejo del evento RFID_TARJETA_LEIDA
//  (antes vivía dentro de SistemaController::update()/processCard()
//   cuando el propio Controller "era" el lector RFID)
// ════════════════════════════════════════════════════════════
#ifdef RFID_ENABLED
void SistemaController::handleTarjetaLeida(const String &uid) {
  _serial.printSeparator();
  _lcd.showScanning(uid);

#ifdef WIFI_ENABLED
  unsigned long tDeteccion = millis();
  Serial.println("[TIMING] Tarjeta detectada");

  Serial.println(F("[REST] Registrando acceso..."));

  String body = String("{\"uid\":") + "\"" + uid + "\"" +
                String(",\"id_sensor\":") + String(RFID_ID) +
                String(",\"tipo_evento\":\"RFID\"}");

  Serial.print(F("[REST] Body: "));
  Serial.println(body);

  unsigned long tAntesPost = millis();
  Serial.print("[TIMING] Tiempo hasta httpPost: ");
  Serial.println(tAntesPost - tDeteccion);
  com::elemental::biblioteca::network::JsonResponse resp =
      _rest.post("/api/accesos", body);
  unsigned long tDespuesPost = millis();
  Serial.print("[TIMING] httpPost tardó: ");
  Serial.println(tDespuesPost - tAntesPost);

  bool accesoDenegado;
  if (!resp.ok) {
    Serial.println(F("[REST] No se pudo registrar el acceso"));
    denyAccess();
    accesoDenegado = true;
  } else {
    String permitidoStr = resp.getValue("permitido");
    bool permitido = (permitidoStr == "true" || permitidoStr == "1");

    if (permitido) {
      Serial.println(F("[REST] Acceso permitido por el servidor"));
      grantAccess();
      accesoDenegado = false;
    } else {
      Serial.println(F("[REST] Acceso denegado por el servidor"));
      denyAccess();
      accesoDenegado = true;
    }
  }
#else
   Serial.println(F("[RFID] Verificando localmente..."));
   bool accesoDenegado = !_rfid.isCurrentUidAuthorized();
   accesoDenegado ? denyAccess() : grantAccess();
#endif

  _serial.printSeparator();
  _rfid.haltCard();
  delay(DELAY_AFTER_CARD_MS);
  _lcd.showReady();
}

void SistemaController::grantAccess() {
  _serial.printOK(F("ACCESO OK"));
  _lcd.showGranted();
  _conmutador.setSignal(CONMUTE_PINS[0]);
  //digitalWrite(GRANT_PIN,  HIGH);
  //digitalWrite(DENIED_PIN, LOW);
}

void SistemaController::denyAccess() {
  _serial.printError(F("DENEGADO"));
  _lcd.showDenied();
  _conmutador.setSignal(CONMUTE_PINS[0]);
  _conmutador.setSignal(CONMUTE_PINS[1]);
  _conmutador.setSignal(CONMUTE_PINS[2]);
  //digitalWrite(DENIED_PIN, HIGH);
  //digitalWrite(GRANT_PIN,  LOW);
}
#endif // RFID_ENABLED

} // namespace principal
} // namespace elemental
} // namespace com
