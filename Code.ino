#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

#define SS_PIN   10
#define RST_PIN  9
#define SERVO_PIN 6

MFRC522 rfid(SS_PIN, RST_PIN);
Servo verrou;

// UID autorisé : 46 CC 2C 06
byte uidAutorise[4] = {0x46, 0xCC, 0x2C, 0x06};

const int angleFerme = 0;     // ajuste selon ta mécanique
const int angleOuvert = 90;   // ajuste selon ta mécanique

bool uidOK() {
  if (rfid.uid.size != 4) return false;
  for (byte i = 0; i < 4; i++) {
    if (rfid.uid.uidByte[i] != uidAutorise[i]) return false;
  }
  return true;
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  verrou.attach(SERVO_PIN);
  verrou.write(angleFerme);

  Serial.println("Verrou RFID pret. Passe une carte.");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  Serial.print("UID lu: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) Serial.print("0");
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();

  if (uidOK()) {
    Serial.println("✅ Acces autorise -> ouverture");
    verrou.write(angleOuvert);
    delay(3000);
    verrou.write(angleFerme);
    Serial.println("🔒 Referme");
  } else {
    Serial.println("⛔ Acces refuse");
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(300); // anti double-lecture
}

