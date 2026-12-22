#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ====== PIN ======
#define SS_PIN   5
#define RST_PIN  27
#define BUZZER   25
#define RELAY    26

// ====== PENGATURAN ======
// 1 = buzzer aktif, nyala saat pin LOW  (modul biru)
// 2 = buzzer aktif, nyala saat pin HIGH (buzzer 2 kaki)
// 3 = buzzer pasif (butuh sinyal nada)
#define JENIS_BUZZER 1

const bool RELAY_AKTIF_LOW = true;

const int DITERIMA_DURASI    = 500;  // ms, satu bunyi panjang
const int DITOLAK_DURASI     = 200;  // ms tiap bunyi
const int DITOLAK_JEDA       = 120;  // ms jeda antar bunyi
const int JEDA_SEBELUM_RELAY = 300;  // ms

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);

struct Anggota { String uid; String nama; };
Anggota daftar[] = {
  {"AE 91 8D 02", "Budi"},
  {"59 D9 02 01", "Sari"},
};
const int jumlah = sizeof(daftar) / sizeof(daftar[0]);

// ====== BUZZER ======
void buzzerInit() {
#if JENIS_BUZZER == 3
  #if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(BUZZER, 2000, 8);
  #else
    ledcSetup(0, 2000, 8);
    ledcAttachPin(BUZZER, 0);
  #endif
#else
  pinMode(BUZZER, OUTPUT);
#endif
}

void buzzerOn(int frekuensi) {
#if JENIS_BUZZER == 1
  digitalWrite(BUZZER, LOW);
#elif JENIS_BUZZER == 2
  digitalWrite(BUZZER, HIGH);
#else
  #if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcWriteTone(BUZZER, frekuensi);
  #else
    ledcWriteTone(0, frekuensi);
  #endif
#endif
}

void buzzerOff() {
#if JENIS_BUZZER == 1
  digitalWrite(BUZZER, HIGH);
#elif JENIS_BUZZER == 2
  digitalWrite(BUZZER, LOW);
#else
  #if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcWriteTone(BUZZER, 0);
  #else
    ledcWriteTone(0, 0);
  #endif
#endif
}

void bip(int ms, int frekuensi) {
  buzzerOn(frekuensi);
  delay(ms);
  buzzerOff();
}

void bunyiDiterima() {          // satu bunyi panjang
  bip(DITERIMA_DURASI, 2500);
}

void bunyiDitolak() {           // tit-tit-tit
  for (int i = 0; i < 3; i++) {
    bip(DITOLAK_DURASI, 800);
    if (i < 2) delay(DITOLAK_JEDA);
  }
}

// ====== RELAY ======
void relaySet(bool nyala) {
  digitalWrite(RELAY, RELAY_AKTIF_LOW ? !nyala : nyala);
}

// ====== RFID ======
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

void tampilSiap() {
  lcd.clear();
  lcd.print("Sistem Absensi");
  lcd.setCursor(0, 1);
  lcd.print("Tempel kartu...");
}

void setup() {
  Serial.begin(115200);
  buzzerInit();
  buzzerOff();
  pinMode(RELAY, OUTPUT);
  relaySet(false);

  SPI.begin();
  rfid.PCD_Init();

  lcd.init();
  lcd.backlight();

  bip(200, 2000);   // tes buzzer sekali pas nyala
  tampilSiap();
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  String uid = bacaUID();
  Serial.println("UID: " + uid);

  String nama = "";
  for (int i = 0; i < jumlah; i++) {
    if (daftar[i].uid == uid) nama = daftar[i].nama;
  }

  lcd.clear();
  if (nama != "") {
    lcd.print("Halo, " + nama);
    lcd.setCursor(0, 1);
    lcd.print("Absen berhasil");

    bunyiDiterima();
    delay(JEDA_SEBELUM_RELAY);
    relaySet(true);
    delay(1500);
    relaySet(false);
  } else {
    lcd.print("Kartu ditolak");
    lcd.setCursor(0, 1);
    lcd.print(uid);

    bunyiDitolak();
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(1000);
  tampilSiap();
}