#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN  5
#define RST_PIN 27

MFRC522 rfid(SS_PIN, RST_PIN);

struct Anggota { String uid; String nama; };
Anggota daftar[] = {
  {"AE 91 8D 02", "Budi"},
  {"59 D9 02 01", "Sari"},
};
const int jumlah = sizeof(daftar) / sizeof(daftar[0]);

String bacaUID() {
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) uid += " ";
  }
  uid.toUpperCase();
  return uid;
}

void setup() {
  Serial.begin(115200);
  SPI.begin();
  rfid.PCD_Init();
  Serial.println("Tempel kartu RFID...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  String uid = bacaUID();
  String nama = "";
  for (int i = 0; i < jumlah; i++) {
    if (daftar[i].uid == uid) nama = daftar[i].nama;
  }

  if (nama != "") {
    Serial.println("Halo, " + nama + " - Absen berhasil");
  } else {
    Serial.println("Kartu ditolak: " + uid);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(1000);
}