# Sistem Absensi RFID + Blynk (ESP32)

Project IoT : absensi menggunakan kartu RFID. Status absen tampil di LCD dan dashboard Blynk.

## Fitur
- Baca kartu RFID dan cocokkan dengan daftar anggota
- Tampilkan status di LCD 16x2 (diterima / ditolak)
- Buzzer: satu bunyi panjang jika diterima, tiga bunyi pendek jika ditolak
- Relay aktif saat absen berhasil
- Kirim nama, jumlah hadir, dan status ke dashboard Blynk

## Alat
- ESP32 Dev Module
- RFID RC522
- LCD 16x2 I2C
- Buzzer
- Relay 2 channel

## Wiring
| Alat | Pin alat | Pin ESP32 |
|---|---|---|
| RC522 | SDA | GPIO 5 |
| RC522 | SCK | GPIO 18 |
| RC522 | MOSI | GPIO 23 |
| RC522 | MISO | GPIO 19 |
| RC522 | RST | GPIO 27 |
| RC522 | 3.3V / GND | 3V3 / GND |
| LCD I2C | SDA / SCL | GPIO 21 / GPIO 22 |
| LCD I2C | VCC / GND | 5V (VIN) / GND |
| Buzzer | I/O (+) | GPIO 25 |
| Relay | IN1 | GPIO 26 |
| Relay | VCC / GND | 5V (VIN) / GND |

Catatan: pin IRQ pada RC522 tidak dipakai.

## Library (Arduino IDE)
- MFRC522
- LiquidCrystal I2C (Frank de Brabander)
- Blynk (Volodymyr Shymanskyy)

## Setup Blynk

### 1. Buat template
1. Buka [blynk.cloud](https://blynk.cloud), daftar atau login.
2. **Developer Zone → Templates → New Template**.
3. Isi Name: `Absensi RFID`, Hardware: **ESP32**, Connection: **WiFi**.

### 2. Buat datastream
Di tab **Datastreams**, buat tiga Virtual Pin:

| Nama | Pin | Tipe data | Keterangan |
|---|---|---|---|
| Nama Terakhir | V0 | String | Nama yang barusan absen |
| Jumlah Hadir | V1 | Integer (0-100) | Total anggota yang sudah absen |
| Status | V2 | String | Diterima / Ditolak |

### 3. Buat dashboard
1. Tab **Web Dashboard → Edit**.
2. Tambah widget:
   - **Label** untuk V0 (Nama Terakhir)
   - **Gauge** atau **Value Display** untuk V1 (Jumlah Hadir)
   - **Label** untuk V2 (Status)
3. Klik **Save**.

### 4. Buat device
1. **Devices → New Device → From Template**, pilih `Absensi RFID`.
2. Buka **Device Info**, catat `BLYNK_TEMPLATE_ID` dan `BLYNK_AUTH_TOKEN`.

### 5. Isi kode
Buka `absensi_rfid.ino`, lalu isi:

```cpp
#define BLYNK_TEMPLATE_ID   "ISI_TEMPLATE_ID"
#define BLYNK_AUTH_TOKEN    "ISI_TOKEN"

char ssid[] = "ISI_WIFI";       // WiFi 2.4 GHz
char pass[] = "ISI_PASSWORD";
```

Jangan commit token dan password asli ke repo.

## Cara pakai
1. Buka `absensi_rfid.ino` di Arduino IDE, pilih board **ESP32 Dev Module**.
2. Isi Template ID, token Blynk, SSID, dan password WiFi (lihat bagian Setup Blynk).
3. Isi UID kartu di array `daftar`. Cara lihat UID: tempel kartu dan baca di Serial Monitor (baud 115200).
4. Nyalakan WiFi atau hotspot 2.4 GHz, lalu upload ke ESP32.
5. Pastikan status device di Blynk **Online**, lalu tempelkan kartu.

## Hasil
| Kondisi | LCD | Buzzer | Relay | Blynk |
|---|---|---|---|---|
| Kartu terdaftar | Halo, nama / Absen berhasil | Satu bunyi panjang | Aktif | V0 nama, V1 jumlah hadir, V2 "Diterima" |
| Kartu tidak dikenal | Kartu ditolak + UID | Tiga bunyi pendek | Diam | V0 "Tidak dikenal", V2 "Ditolak" |

## Troubleshooting
- **LCD kosong:** VCC ke 5V (VIN), putar potensiometer di belakang LCD, atau ganti alamat I2C `0x27` menjadi `0x3F`.
- **Device Blynk offline:** pastikan WiFi 2.4 GHz, SSID dan password benar, serta token cocok dengan device.
- **Widget tidak berubah:** cek pin widget (V0, V1, V2) dan pastikan dashboard sudah di-Save.
- **Upload gagal "Connecting...":** tahan tombol BOOT di ESP32 sampai upload mulai.

## Anggota
- Aditiya Nugroho

## Dokumentasi
<img width="1200" height="1600" alt="WhatsApp Image 2026-12-22 at 20 12 19" src="https://github.com/user-attachments/assets/ac65d273-a559-42a9-9d34-87b9ded15ff2" />
*Gambar Rangkaian
<img width="1366" height="768" alt="Screenshot (292)" src="https://github.com/user-attachments/assets/f56ca4c3-45b0-4299-9467-54e337f3bef0" />
*Gambar Daftar UID
<img width="1366" height="768" alt="Screenshot (293)" src="https://github.com/user-attachments/assets/36eff98b-b086-4807-82c9-1519af5059eb" />
*Gambar Daftar Nama dan validasi kartu
<img width="1200" height="1600" alt="WhatsApp Image 2026-12-22 at 20 12 32" src="https://github.com/user-attachments/assets/3b707e2b-de43-43a6-a16a-518e45cecd64" />
*Gambar Tampilan LCD
<img width="1366" height="768" alt="Screenshot (294)" src="https://github.com/user-attachments/assets/bb918db0-bc0e-4dfe-8f38-2a81decbaf0f" />
*Gambar Dasbord BYLNK

## Video Demo
https://github.com/user-attachments/assets/d09aab31-424c-47a8-bca3-a20bb920fff3
*Vidio sistem absensi RFID dari tempel kartu sampai data masuk ke Blynk




