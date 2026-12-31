#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <SPI.h>
#include <MFRC522.h>
// #include <LiquidCrystal_I2C.h> // <-- [LCD] Hapus // jika dipasang LCD

// --- KONFIGURASI PIN ---
#define SS_PIN      5
#define RST_PIN     4   // RST RFID di GPIO 4
#define LED_PIN     2   // LED bawaan ESP32
#define BUZZER_PIN  13  // Pin Buzzer Active

// Inisialisasi Objek RFID & LCD
MFRC522 rfid(SS_PIN, RST_PIN);
// LiquidCrystal_I2C lcd(0x27, 16, 2); // <-- [LCD] Hapus // jika dipasang LCD (Coba 0x3F jika 0x27 gagal)

// --- KREDENSIAL WIFI & FIREBASE ---
const char* ssid = "A";
const char* password = "12341234";

const String FIREBASE_HOST = "https://rfid-absensi-5de41-default-rtdb.asia-southeast1.firebasedatabase.app";

// Fungsi Bunyi Buzzer
void beepBuzzer(int durasi, int jumlah) {
  for (int i = 0; i < jumlah; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(durasi);
    digitalWrite(BUZZER_PIN, LOW);
    if (jumlah > 1) delay(80);
  }
}

void setup() {
  Serial.begin(115200);
  
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // --- INISIALISASI LCD (COMMENTED OUT) ---
  // lcd.init();
  // lcd.backlight();
  // lcd.clear();
  // lcd.setCursor(0, 0);
  // lcd.print("  SMART CAMPUS  ");
  // lcd.setCursor(0, 1);
  // lcd.print("Connecting WiFi.");

  // Inisialisasi SPI & RFID
  SPI.begin();
  rfid.PCD_Init();

  // Koneksi Wi-Fi
  Serial.print("Connecting to Wi-Fi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n[OK] Wi-Fi Terhubung!");
  Serial.println("Siap membaca kartu RFID...");
  
  // --- LCD READY DISPLAY ---
  // lcd.clear();
  // lcd.setCursor(0, 0);
  // lcd.print("  ABSENSI RFID  ");
  // lcd.setCursor(0, 1);
  // lcd.print("Tempelkan Kartu ");

  // Bip 2x tanda ESP32 siap dipakai
  beepBuzzer(80, 2);
}

void loop() {
  // Cek jika tidak ada kartu baru
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  digitalWrite(LED_PIN, HIGH);
  beepBuzzer(100, 1); // Bip 1x saat kartu menyentuh sensor

  // Convert UID Byte ke String Hex
  String cardUID = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    cardUID += String(rfid.uid.uidByte[i] < 0x10 ? "0" : "");
    cardUID += String(rfid.uid.uidByte[i], HEX);
  }
  cardUID.toUpperCase();

  Serial.println("\n---------------------------------");
  Serial.println("Kartu Terdeteksi! UID: " + cardUID);
  Serial.println("Mengirim data ke Firebase...");

  // --- LCD PROCESSING DISPLAY ---
  // lcd.clear();
  // lcd.setCursor(0, 0);
  // lcd.print("  MEMPROSES...  ");
  // lcd.setCursor(0, 1);
  // lcd.print("UID: " + cardUID);

  // Kirim data ke Firebase Realtime Database
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClientSecure client;
    client.setInsecure(); // Bypass SSL Certificate Check

    HTTPClient http;
    String url = FIREBASE_HOST + "/absensi_logs.json";

    http.begin(client, url);
    http.addHeader("Content-Type", "application/json");

    String jsonPayload = "{\"card_uid\":\"" + cardUID + "\",\"timestamp\":\"2026-11-10 08:05:00\"}";

    int httpResponseCode = http.POST(jsonPayload);

    if (httpResponseCode > 0) {
      Serial.print("[SUCCESS] Data masuk ke Firebase! Code: ");
      Serial.println(httpResponseCode);

      // --- LCD SUCCESS DISPLAY ---
      // lcd.clear();
      // lcd.setCursor(0, 0);
      // lcd.print(" ABSEN BERHASIL ");
      // lcd.setCursor(0, 1);
      // lcd.print("  TERIMAKASIH   ");

      beepBuzzer(80, 2); // Bip 2x pendek tanda sukses kirim
    } else {
      Serial.print("[ERROR] Gagal kirim. Error Code: ");
      Serial.println(httpResponseCode);

      // --- LCD ERROR DISPLAY ---
      // lcd.clear();
      // lcd.setCursor(0, 0);
      // lcd.print("  GAGAL KIRIM   ");
      // lcd.setCursor(0, 1);
      // lcd.print("  CEK KONEKSI   ");

      beepBuzzer(500, 1); // Bip 1x panjang tanda error kirim
    }

    http.end();
  } else {
    Serial.println("[ERROR] Wi-Fi Terputus!");
    beepBuzzer(500, 1);
  }

  digitalWrite(LED_PIN, LOW);

  // Anti-spam delay
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(1500); 

  // --- LCD RESET STANDBY DISPLAY ---
  // lcd.clear();
  // lcd.setCursor(0, 0);
  // lcd.print("  ABSENSI RFID  ");
  // lcd.setCursor(0, 1);
  // lcd.print("Tempelkan Kartu ");
}