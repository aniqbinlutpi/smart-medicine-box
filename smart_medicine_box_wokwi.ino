/*
  💊 SMART MEDICINE BOX (Versi Simulasi Wokwi - ESP32)
  
  Gunakan kod ini KHAS untuk simulasi di Wokwi menggunakan board ESP32.
  Kod ini akan menyambung ke WiFi maya Wokwi dan menghantar mesej Telegram sebenar.
*/

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <WiFiUdp.h>
#include <NTPClient.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>

// ==========================================
// 🔴 1. KONFIGURASI WIFI & TELEGRAM
// ==========================================
const char* ssid     = "Wokwi-GUEST";          // WiFi khas simulator Wokwi
const char* password = "";                     // Kosongkan untuk Wokwi

#define BOTtoken "TOKEN_BOT_TELEGRAM"          // Ganti dengan Token Bot dari @BotFather
#define CHAT_ID "CHAT_ID_TELEGRAM"             // Ganti dengan Chat ID dari @userinfobot

// ==========================================
// 🔌 2. KONFIGURASI PIN HARDWARE (Disesuaikan untuk ESP32)
// ==========================================
const int PIN_LED_RED   = 18;  // LED Merah disambung ke Pin D18
const int PIN_LED_GREEN = 19;  // LED Hijau disambung ke Pin D19
const int PIN_BUZZER    = 21;  // Buzzer disambung ke Pin D21
const int PIN_SENSOR    = 22;  // Slide Switch disambung ke Pin D22

// ==========================================
// ⏰ 3. SETTING WAKTU MAKAN UBAT & AMARAN
// ==========================================
const long gmtOffset_sec = 28800; // GMT+8 (Malaysia)
const unsigned long ALERT_DELAY_SECONDS = 60; // 1 minit untuk tujuan ujian

struct AlarmSlot {
  int hour;
  int minute;
  const char* name;
  bool triggeredToday;
  bool alertSent;
};

// Senarai waktu ubat (Ubah mengikut masa simulator untuk menguji)
AlarmSlot alarms[] = {
  {8, 0, "Pagi (Ubat Darah Tinggi)", false, false},
  {14, 0, "Tengah Hari (Vitamin C)", false, false},
  {20, 0, "Malam (Ubat Kolesterol)", false, false}
};
const int numAlarms = sizeof(alarms) / sizeof(alarms[0]);

// ==========================================
// ⚙️ 4. PEMASANGAN & INSTANCE GLOBAL
// ==========================================
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", gmtOffset_sec);
WiFiClientSecure secClient;
UniversalTelegramBot bot(BOTtoken, secClient);

bool alarmActive = false;
int activeAlarmIndex = -1;
unsigned long alarmStartTime = 0;

unsigned long lastBlinkTime = 0;
bool ledState = false;
const unsigned long blinkInterval = 500; 

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- Memulakan Simulasi Wokwi Smart Medicine Box (ESP32) ---");

  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_SENSOR, INPUT_PULLUP);

  // Status Awal
  digitalWrite(PIN_LED_RED, LOW);
  digitalWrite(PIN_LED_GREEN, HIGH); // Hijau ON tanda sedia
  digitalWrite(PIN_BUZZER, LOW);

  connectWiFi();
  secClient.setInsecure(); // Abaikan SSL check untuk Telegram di simulator
  timeClient.begin();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  // Kemaskini masa dari internet
  timeClient.update();
  
  int currentHour = timeClient.getHours();
  int currentMinute = timeClient.getMinutes();
  int currentSecond = timeClient.getSeconds();
  unsigned long currentEpoch = timeClient.getEpochTime();

  // Paparan masa di Serial Monitor setiap 5 saat
  static unsigned long lastTimePrint = 0;
  if (millis() - lastTimePrint > 5000) {
    lastTimePrint = millis();
    Serial.print("Masa Simulator: ");
    printTwoDigits(currentHour);
    Serial.print(":");
    printTwoDigits(currentMinute);
    Serial.print(":");
    printTwoDigits(currentSecond);
    Serial.print(" | Kotak: ");
    Serial.println(digitalRead(PIN_SENSOR) == HIGH ? "DIBUKA" : "DITUTUP");
  }

  // Reset status harian pada 12.00 malam
  if (currentHour == 0 && currentMinute == 0 && currentSecond == 0) {
    for (int i = 0; i < numAlarms; i++) {
      alarms[i].triggeredToday = false;
      alarms[i].alertSent = false;
    }
    Serial.println("Status alarm harian diset semula.");
    delay(1000);
  }

  // Semak alarm
  if (!alarmActive) {
    for (int i = 0; i < numAlarms; i++) {
      if (currentHour == alarms[i].hour && currentMinute == alarms[i].minute && !alarms[i].triggeredToday) {
        alarmActive = true;
        activeAlarmIndex = i;
        alarmStartTime = currentEpoch;
        alarms[i].triggeredToday = true;
        
        Serial.print("🚨 PENGGERA SIMULASI AKTIF: ");
        Serial.println(alarms[i].name);
        
        String startMsg = "⏰ [SIMULASI] Waktu makan ubat " + String(alarms[i].name) + " telah tiba!";
        bot.sendMessage(CHAT_ID, startMsg, "");
      }
    }
  }

  // Logik penggera aktif
  if (alarmActive && activeAlarmIndex != -1) {
    digitalWrite(PIN_LED_GREEN, LOW); // Padamkan LED Hijau

    unsigned long currentMillis = millis();
    if (currentMillis - lastBlinkTime >= blinkInterval) {
      lastBlinkTime = currentMillis;
      ledState = !ledState;
      
      digitalWrite(PIN_LED_RED, ledState ? HIGH : LOW);
      digitalWrite(PIN_BUZZER, ledState ? HIGH : LOW);
    }

    // Mengesan jika kotak dibuka (Slide switch digeser ke kiri -> membaca HIGH)
    if (digitalRead(PIN_SENSOR) == HIGH) {
      alarmActive = false;
      digitalWrite(PIN_LED_RED, LOW);
      digitalWrite(PIN_LED_GREEN, HIGH); // Hijau menyala semula
      digitalWrite(PIN_BUZZER, LOW);
      
      Serial.println("✅ Kotak dibuka. Penggera dimatikan.");
      
      String successMsg = "✅ [SIMULASI] Ubat slot " + String(alarms[activeAlarmIndex].name) + " telah berjaya diambil.";
      bot.sendMessage(CHAT_ID, successMsg, "");
      
      activeAlarmIndex = -1;
    } 
    else {
      unsigned long elapsedSeconds = currentEpoch - alarmStartTime;
      if (elapsedSeconds >= ALERT_DELAY_SECONDS && !alarms[activeAlarmIndex].alertSent) {
        String alertMsg = "⚠️ [SIMULASI AMARAN]: Ubat slot " 
                          + String(alarms[activeAlarmIndex].name) 
                          + " belum diambil selepas " + String(ALERT_DELAY_SECONDS) + " saat!";
        
        Serial.println("⚠️ Menghantar amaran ke Telegram...");
        if (bot.sendMessage(CHAT_ID, alertMsg, "")) {
          alarms[activeAlarmIndex].alertSent = true;
        }
      }
    }
  }
}

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.print("Menghubungkan ke Wokwi WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Bersambung!");
}

void printTwoDigits(int number) {
  if (number < 10) Serial.print("0");
  Serial.print(number);
}
