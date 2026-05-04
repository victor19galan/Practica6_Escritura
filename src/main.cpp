#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 5
#define RST_PIN 22

MFRC522 rfid(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;

byte block = 4; // Bloque seguro (NO usar 0,3,7,11...)

byte dataBlock[16] = {
  'H','o','l','a',' ','E','S','P','3','2',' ','R','C','5','2','2'
};

void setup() {
  Serial.begin(115200);
  delay(1000);

  SPI.begin(18, 19, 23, SS_PIN);
  rfid.PCD_Init();

  // Clave por defecto
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }

  Serial.println("Acerca la tarjeta para escribir...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  Serial.println("Tarjeta detectada");

  // Autenticación
  MFRC522::StatusCode status;
  status = rfid.PCD_Authenticate(
    MFRC522::PICC_CMD_MF_AUTH_KEY_A,
    block,
    &key,
    &(rfid.uid)
  );

  if (status != MFRC522::STATUS_OK) {
    Serial.print("Error autenticación: ");
    Serial.println(rfid.GetStatusCodeName(status));
    return;
  }

  // Escritura
  status = rfid.MIFARE_Write(block, dataBlock, 16);

  if (status == MFRC522::STATUS_OK) {
    Serial.println("✅ Escritura correcta en bloque 4");
  } else {
    Serial.print("❌ Error escritura: ");
    Serial.println(rfid.GetStatusCodeName(status));
  }

  // Leer para verificar
  byte buffer[18];
  byte size = sizeof(buffer);

  status = rfid.MIFARE_Read(block, buffer, &size);

  if (status == MFRC522::STATUS_OK) {
    Serial.print("Contenido leído: ");
    for (byte i = 0; i < 16; i++) {
      Serial.print((char)buffer[i]);
    }
    Serial.println();
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(5000);
}