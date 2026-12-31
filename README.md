# Sistem Absensi RFID IoT

Dashboard absensi berbasis kartu RFID yang menggabungkan ESP32, sensor MFRC522, Firebase Realtime Database, dan tampilan web responsif.

## Fitur

- Pembacaan UID kartu RFID melalui ESP32
- Penyimpanan log kehadiran ke Firebase Realtime Database
- Dashboard live untuk memantau kehadiran dan keterlambatan
- Registrasi dan pengelolaan data mahasiswa
- Klasifikasi hadir, terlambat, dan kartu belum terdaftar
- Ekspor rekap kehadiran dalam format CSV
- Peringatan visual melalui LED dan buzzer

## Teknologi

- ESP32
- Arduino C++
- MFRC522 RFID Reader
- Firebase Realtime Database
- Firebase JavaScript SDK
- HTML, Tailwind CSS, dan JavaScript

## Struktur Proyek

```text
.
├── RFID-Absensi.ino  # Firmware ESP32
├── index.html        # Dashboard absensi
├── script.js         # Integrasi Firebase dan logika dashboard
└── style.css         # Styling tambahan
```

## Konfigurasi

### 1. Firebase

Buka `script.js` dan isi `firebaseConfig` dengan konfigurasi dari proyek Firebase milik Anda. Pastikan Firebase Realtime Database sudah aktif.

### 2. Wi-Fi dan endpoint

Pada `RFID-Absensi.ino`, ubah nilai berikut:

```cpp
const char* ssid = "SSID";
const char* password = "PASS";
const String FIREBASE_HOST = "";
```

Isi dengan nama dan kata sandi Wi-Fi serta URL database Firebase.

### 3. Koneksi perangkat

| Komponen | ESP32 |
|---|---|
| MFRC522 SDA/SS | GPIO 5 |
| MFRC522 RST | GPIO 4 |
| LED | GPIO 2 |
| Buzzer | GPIO 13 |

Hidupkan library MFRC522 pada Arduino IDE atau PlatformIO sebelum mengunggah firmware.

## Menjalankan Dashboard

Buka `index.html` melalui server web lokal atau GitHub Pages. Aplikasi membutuhkan koneksi internet untuk memuat SDK Firebase dan aset CDN.

Contoh dengan server lokal:

```bash
python -m http.server 8000
```

Kemudian buka `http://localhost:8000`.

## Lisensi

Proyek ini dilisensikan dengan lisensi MIT.
