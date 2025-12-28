#include <Arduino.h>
#include <TinyGPSPlus.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include "secrets.h"  // berisi ssid, password, TELEGRAM_BOT_TOKEN, chat_id (tidak di-push ke Git)
// Buat objek GPS
TinyGPSPlus gps;

int ledM = 13;
int ledG = 12;
int button = 15;

// Gunakan Serial2 di ESP32
// RX = GPIO16, TX = GPIO17
HardwareSerial gpsSerial(2);

static int count = 0;
static double sumLat = 0, sumLng = 0;

// Deklarasi fungsi agar bisa dipanggil sebelum didefinisikan
void connectWiFi();


void setup() {
  Serial.begin(115200);
  gpsSerial.begin(9600, SERIAL_8N1, 16, 17);
  pinMode(ledM, OUTPUT);
  pinMode(ledG, OUTPUT);
  // Catatan button ini jadi kebalik low hidup, high mati karena pakai INPUT_PULLUP
  pinMode(button, INPUT_PULLUP);
  Serial.println("GPS Test - ESP32");
  Serial.println("Tunggu sinyal GPS...");
  connectWiFi();
}

void loop() {
  while (gpsSerial.available()) {
    char c = gpsSerial.read();
    gps.encode(c);
  }

  // Kirim otomatis ke Google Sheet tiap 5 detik saat ada lokasi baru & valid
  static unsigned long lastSendMs = 0;
  if (gps.location.isValid() && gps.location.isUpdated()) {
    unsigned long now = millis();
    if (now - lastSendMs >= 5000) { // kirim tiap 5 detik
      double lat = gps.location.lat();
      double lng = gps.location.lng();

      Serial.println("📍 Lokasi dikirim ke Google Sheet");

      lastSendMs = now;
    }
  }

  if (digitalRead(button) == LOW) {
    // Hanya cetak dan hitung saat ada lokasi BARU dan sudah valid
    if (gps.location.isValid() && gps.location.isUpdated()) {
      Serial.println("📍 Lokasi ditemukan!");
      Serial.print("Latitude  : ");
      Serial.println(gps.location.lat(), 6);
      Serial.print("Longitude : ");
      Serial.println(gps.location.lng(), 6);
      Serial.print("Google Maps: ");
      Serial.print("https://www.google.com/maps/?q=");
      Serial.print(gps.location.lat(), 6);
      Serial.print(",");
      Serial.println(gps.location.lng(), 6);

      // Tambahkan ke perhitungan rata-rata
      sumLat += gps.location.lat();
      sumLng += gps.location.lng();
      count++;

      if (count == 10) { // rata-rata dari 10 titik
        double avgLat = sumLat / count;
        double avgLng = sumLng / count;

        Serial.print("Avg Google Maps: https://www.google.com/maps/?q=");
        Serial.print(avgLat, 6);
        Serial.print(",");
        Serial.println(avgLng, 6);

        sumLat = sumLng = 0;
        count = 0;
      }

      Serial.println("----------------------");
    }

    digitalWrite(ledG, HIGH);
    delay(500);
    digitalWrite(ledG, LOW);
  } else {
    digitalWrite(ledM, HIGH);
    delay(500);
    digitalWrite(ledM, LOW);
  }
}

void connectWiFi() {
  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi terhubung!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

