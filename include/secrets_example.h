// Salin file ini menjadi "secrets.h" di folder include/
// Lalu isi dengan data asli kamu. File secrets.h sudah di-ignore git,
// jadi tidak akan ikut ter-push ke GitHub.

#pragma once

// WiFi credentials
static const char* ssid = "YOUR_WIFI_SSID";        // ganti dengan SSID WiFi kamu
static const char* password = "YOUR_WIFI_PASSWORD"; // ganti dengan password WiFi kamu

// Telegram bot
#define TELEGRAM_BOT_TOKEN "YOUR_TELEGRAM_BOT_TOKEN"  // ganti dengan token bot dari BotFather
#define chat_id "YOUR_TELEGRAM_CHAT_ID"               // ganti dengan chat_id kamu
