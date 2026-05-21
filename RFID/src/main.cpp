#include <Arduino.h>
/**
 * ============================================================
 *  RFID Access Control System
 *  Reconstruido desde: backup.hex / codigo.asm
 *  Microcontrolador : Arduino Mega (ATmega2560)
 *  Módulo RFID      : MFRC522 (SPI)
 *  Librería         : MFRC522 by GithubCommunity
 * ============================================================
 *
 *  Conexión MFRC522 → Arduino Mega:
 *    SDA  (SS)  → Pin 53
 *    SCK        → Pin 52
 *    MOSI       → Pin 51
 *    MISO       → Pin 50
 *    RST        → Pin 5
 *    GND        → GND
 *    3.3V       → 3.3V
 *
 *  Instalar librería: Sketch → Include Library → Manage Libraries
 *                     → buscar "MFRC522" → instalar
 * ============================================================
 */

#include <SPI.h>
#include <MFRC522.h>

// ── Pines ────────────────────────────────────────────────────
#define SS_PIN 9  // Slave Select (SDA)
#define RST_PIN 5  // Reset

// ── Objeto MFRC522 ───────────────────────────────────────────
MFRC522 mfrc522(SS_PIN, RST_PIN);

// ── Tarjetas autorizadas ─────────────────────────────────────
// Agrega aquí los UIDs de las tarjetas permitidas.
// Cada UID es un arreglo de 4 bytes (tarjetas MIFARE Classic 1K).
// Formato: { 0xAA, 0xBB, 0xCC, 0xDD }
const byte NUM_AUTHORIZED_CARDS = 3;  // Ajusta según tus tarjetas
const byte AUTHORIZED_UIDS[3][4] = {
  { 0x23, 0x81, 0x75, 0x11 },  // Tarjeta 1 — reemplaza con UID real
  { 0xE4, 0x6A, 0x13, 0x07 },  // Tarjeta 2 — reemplaza con UID real
  { 0xAA, 0xBB, 0xCC, 0xDD }   // Tarjeta 3 — reemplaza con UID real
};

// ── Longitud de UID esperada (4 bytes para MIFARE Classic) ───
const byte UID_LENGTH = 4;

// ── Prototipos ───────────────────────────────────────────────
void printFirmwareVersion();
void printUID(MFRC522::Uid *uid);
bool isAuthorized(MFRC522::Uid *uid);
void grantAccess();
void denyAccess();

// ════════════════════════════════════════════════════════════
//  SETUP
// ════════════════════════════════════════════════════════════
void setup() {
  pinMode(53, OUTPUT); // OBLIGATORIO en Mega aunque uses pin 53 como SS
  pinMode(SS_PIN, OUTPUT);  
  digitalWrite(SS_PIN, HIGH);

  pinMode(RST_PIN, OUTPUT);   // OBLIGATORIO en Mega aunque uses pin 53 como SS
  digitalWrite(RST_PIN, HIGH);

  delay(50);

  Serial.begin(9600);
  while (!Serial)
    ;  // Esperar a que el puerto serie esté listo

  SPI.begin();
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0)); // 1 MHz
  mfrc522.PCD_Init();
  delay(50);  // dar tiempo al módulo

  byte version = mfrc522.PCD_ReadRegister(MFRC522::VersionReg);
  Serial.print(F("Firmware Version: 0x"));
  Serial.println(version, HEX);

  if (version == 0x00 || version == 0xFF) {
    Serial.println(F("ERROR: No hay comunicacion SPI con el MFRC522"));
    while (true)
      ;
  }

  

  // Verificar comunicación con el módulo
  //if (!mfrc522.PCD_PerformSelfTest()) {
  //  Serial.println(F("WARNING: Communication failure, is the MFRC522 properly connected?"));
  //  while (true);           // Detener si no hay comunicación
  //}
  mfrc522.PCD_Init();  // Re-iniciar tras el self-test

  // Mostrar versión del firmware del MFRC522
  printFirmwareVersion();

  // Mostrar resumen de tarjetas autorizadas
  Serial.println();
  Serial.print(F("the authorised cards are"));
  Serial.print(F(": "));
  Serial.println(NUM_AUTHORIZED_CARDS);

  Serial.println(F("Scan Access Card to see Details"));
  Serial.println();
}


void setupPI() {
  Serial.begin(9600);
  while (!Serial);

  pinMode(SS_PIN, OUTPUT);
  digitalWrite(SS_PIN, HIGH);

  pinMode(RST_PIN, OUTPUT);
  digitalWrite(RST_PIN, HIGH);

  // Pin 53 DEBE ser OUTPUT aunque no lo uses como SS
  pinMode(53, OUTPUT);

  delay(100);
  SPI.begin();
  mfrc522.PCD_Init();
  delay(50);

  byte v = mfrc522.PCD_ReadRegister(MFRC522::VersionReg);
  Serial.print(F("Version: 0x"));
  Serial.println(v, HEX);

  if (v == 0x00 || v == 0xFF) {
    Serial.println(F("Sin respuesta SPI"));
  } else {
    Serial.println(F("Modulo detectado correctamente"));
  }
}



// ════════════════════════════════════════════════════════════
//  LOOP
// ════════════════════════════════════════════════════════════
void loop() {
  // Esperar nueva tarjeta
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }

  // Leer UID de la tarjeta
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Mostrar UID escaneado
  Serial.println(F("THE UID OF THE SCANNED CARD IS:"));
  printUID(&mfrc522.uid);
  Serial.println();

  // Comparar contra lista de autorizados
  Serial.println(F("Now Comparing with Authorised cards"));

  bool authorized = isAuthorized(&mfrc522.uid);

  if (authorized) {
    grantAccess();
  } else {
    denyAccess();
  }

  Serial.println();

  // Detener lectura del PICC actual
  mfrc522.PICC_HaltA();

  delay(1000);  // Pausa de 1 s antes de aceptar otra tarjeta
}

// ════════════════════════════════════════════════════════════
//  FUNCIONES AUXILIARES
// ════════════════════════════════════════════════════════════

/**
 * Imprime la versión del firmware del MFRC522.
 * Reproduce el bloque de strings extraído del HEX:
 *   "Firmware Version: 0x"  " = v0.0 / v1.0 / v2.0 / (clone) / (unknown) / counterfeit chip"
 */
void printFirmwareVersion() {
  byte version = mfrc522.PCD_ReadRegister(MFRC522::VersionReg);

  Serial.print(F("Firmware Version: 0x"));
  Serial.print(version, HEX);

  switch (version) {
    case 0x88: Serial.println(F(" = (clone)")); break;
    case 0x90: Serial.println(F(" = v0.0")); break;
    case 0x91: Serial.println(F(" = v1.0")); break;
    case 0x92: Serial.println(F(" = v2.0")); break;
    case 0x12: Serial.println(F(" = counterfeit chip")); break;
    default: Serial.println(F(" = (unknown)")); break;
  }
}

/**
 * Imprime el UID de una tarjeta en formato hexadecimal.
 */
void printUID(MFRC522::Uid *uid) {
  for (byte i = 0; i < uid->size; i++) {
    if (uid->uidByte[i] < 0x10) Serial.print(F("0"));
    Serial.print(uid->uidByte[i], HEX);
    if (i < uid->size - 1) Serial.print(F(":"));
  }
}

/**
 * Compara el UID escaneado contra cada tarjeta autorizada.
 * Retorna true si hay coincidencia exacta.
 */
bool isAuthorized(MFRC522::Uid *uid) {
  if (uid->size != UID_LENGTH) return false;

  for (byte card = 0; card < NUM_AUTHORIZED_CARDS; card++) {
    Serial.print(F("Testing Against Authorised card no: "));
    Serial.println(card + 1);

    bool match = true;
    for (byte b = 0; b < UID_LENGTH; b++) {
      if (uid->uidByte[b] != AUTHORIZED_UIDS[card][b]) {
        match = false;
        break;
      }
    }

    if (match) return true;
  }

  return false;
}

/**
 * Acceso concedido: mensaje en Serial.
 * Aquí puedes agregar control de relé, LED, buzzer, etc.
 */
void grantAccess() {
  Serial.println(F("CARD AUTHORISED"));

  // ── Agregar aquí acción de acceso concedido ──────────────
  // Ejemplo con relé en pin 7:
  //   digitalWrite(7, HIGH);
  //   delay(3000);
  //   digitalWrite(7, LOW);
  // ─────────────────────────────────────────────────────────
}

/**
 * Acceso denegado: mensaje en Serial.
 * Aquí puedes agregar LED rojo, buzzer, etc.
 */
void denyAccess() {
  Serial.println(F("CARD NOT Authorised"));

  // ── Agregar aquí acción de acceso denegado ───────────────
  // Ejemplo con LED rojo en pin 8:
  //   digitalWrite(8, HIGH);
  //   delay(500);
  //   digitalWrite(8, LOW);
  // ─────────────────────────────────────────────────────────
}
