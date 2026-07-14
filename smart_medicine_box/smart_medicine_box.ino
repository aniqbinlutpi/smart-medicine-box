/*
  💊 SMART MEDICINE BOX (Kotak Ubat Pintar)
  Berasaskan: Arduino Uno R4 WiFi
  
  Fungsi:
  1. Bersambung ke WiFi dan mengambil masa Internet (NTP) untuk menetapkan RTC dalaman.
  2. Mengaktifkan LED + Buzzer apabila tiba waktu makan ubat.
  3. Mematikan LED + Buzzer secara automatik apabila penutup kotak dibuka (Reed Switch).
  4. Menghantar notifikasi Telegram ke telefon penjaga jika pesakit tidak membuka kotak 
     dalam tempoh masa yang ditetapkan (e.g., 5 minit).
  5. Menghantar notifikasi Telegram apabila ubat berjaya diambil.
*/

#include <WiFiS3.h>
#include <WiFiClientSecure.h>
#include <WiFiUdp.h>
#include <NTPClient.h>
#include <RTC.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>

// ==========================================
// 🔴 1. KONFIGURASI WIFI & TELEGRAM (Ubah Di Sini)
// ==========================================
const char* ssid     = "NAMA_WIFI_ANDA";       // Ganti dengan nama WiFi/Hotspot anda
const char* password = "PASSWORD_WIFI_ANDA";   // Ganti dengan kata laluan WiFi anda

#define BOTtoken "TOKEN_BOT_TELEGRAM"          // Ganti dengan Token Bot dari @BotFather
#define CHAT_ID "CHAT_ID_TELEGRAM"             // Ganti dengan Chat ID dari @userinfobot

// ==========================================
// 🔌 2. KONFIGURASI PIN HARDWARE
// ==========================================
const int PIN_LED_RED   = 8;   // LED Merah disambung ke Pin D8
const int PIN_LED_GREEN = 7;   // LED Hijau disambung ke Pin D7
const int PIN_BUZZER    = 9;   // Buzzer disambung ke Pin D9
const int PIN_SENSOR    = 2;   // Limit Switch disambung ke Pin D2 (GND & Pin D2)

// ==========================================
// ⏰ 3. SETTING WAKTU MAKAN UBAT & AMARAN
// ==========================================
// Waktu Malaysia ialah GMT+8 (8 * 3600 = 28800 saat)
const long gmtOffset_sec = 28800; 

// Tempoh menunggu sebelum hantar mesej amaran (dalam saat)
// Untuk tujuan ujian (testing): letak 60 saat (1 minit)
// Untuk kegunaan sebenar: letak 300 saat (5 minit)
const unsigned long ALERT_DELAY_SECONDS = 60; 

// Struktur data untuk slot alarm
struct AlarmSlot {
  int hour;
  int minute;
  const char* name;
  bool triggeredToday;
  bool alertSent;
};

// Senarai waktu ubat (Boleh ubah mengikut keperluan)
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

// Pembolehubah status sistem
bool alarmActive = false;
int activeAlarmIndex = -1;
unsigned long alarmStartTime = 0;

// Pembolehubah untuk blink LED & Buzzer tanpa blocking (delay)
unsigned long lastBlinkTime = 0;
bool ledState = false;
const unsigned long blinkInterval = 500; // Kelip setiap 500ms

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- Memulakan Smart Medicine Box ---");

  // Konfigurasi pin
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  
  // Menggunakan INPUT_PULLUP untuk Limit Switch
  // Keadaan tertutup (tuas ditekan): LOW
  // Keadaan terbuka (tuas dilepaskan/kotak dibuka): HIGH
  pinMode(PIN_SENSOR, INPUT_PULLUP);

  // Status awal: LED Hijau ON (sedia), LED Merah & Buzzer OFF
  digitalWrite(PIN_LED_RED, LOW);
  digitalWrite(PIN_LED_GREEN, HIGH);
  digitalWrite(PIN_BUZZER, LOW);

  // Sambungkan ke WiFi
  connectWiFi();

  // Set secure client to insecure to skip SSL certificate check
  secClient.setInsecure();

  // Memulakan RTC dalaman Arduino Uno R4 WiFi
  RTC.begin();
  
  // Ambil masa dari internet dan kemas kini RTC
  syncTimeWithNTP();
}

void loop() {
  // 1. Pastikan WiFi sentiasa bersambung
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  // 2. Dapatkan waktu semasa dari RTC dalaman
  RTCTime currentTime;
  RTC.getTime(currentTime);
  
  int currentHour = currentTime.getHour();
  int currentMinute = currentTime.getMinutes();
  int currentSecond = currentTime.getSeconds();
  
  // Dapatkan Unix epoch untuk pengiraan masa berlalu
  unsigned long currentEpoch = currentTime.getUnixTime();

  // Paparkan masa di Serial Monitor setiap 10 saat (sekadar pemantauan)
  static unsigned long lastTimePrint = 0;
  if (millis() - lastTimePrint > 10000) {
    lastTimePrint = millis();
    Serial.print("Masa Semasa: ");
    printTwoDigits(currentHour);
    Serial.print(":");
    printTwoDigits(currentMinute);
    Serial.print(":");
    printTwoDigits(currentSecond);
    Serial.print(" | Kotak: ");
    Serial.println(digitalRead(PIN_SENSOR) == HIGH ? "DIBUKA" : "DITUTUP");
  }

  // 3. Reset status penggera harian pada pukul 12.00 malam (00:00)
  if (currentHour == 0 && currentMinute == 0 && currentSecond == 0) {
    for (int i = 0; i < numAlarms; i++) {
      alarms[i].triggeredToday = false;
      alarms[i].alertSent = false;
    }
    Serial.println("Status alarm harian diset semula (Reset).");
    delay(1000); // Elakkan reset berulang dalam saat yang sama
  }

  // 4. Semak sekiranya ada alarm yang perlu berbunyi
  if (!alarmActive) {
    for (int i = 0; i < numAlarms; i++) {
      if (currentHour == alarms[i].hour && currentMinute == alarms[i].minute && !alarms[i].triggeredToday) {
        // Aktifkan penggera!
        alarmActive = true;
        activeAlarmIndex = i;
        alarmStartTime = currentEpoch;
        alarms[i].triggeredToday = true;
        
        Serial.print("🚨 PENGGERA AKTIF! Slot: ");
        Serial.println(alarms[i].name);
        
        // Hantar notifikasi permulaan makan ubat ke Telegram
        String startMsg = "⏰ Waktu makan ubat " + String(alarms[i].name) + " telah tiba! Penggera berbunyi di rumah.";
        bot.sendMessage(CHAT_ID, startMsg, "");
      }
    }
  }

  // 5. Mengawal tindakan semasa penggera aktif
  if (alarmActive && activeAlarmIndex != -1) {
    // A. Kelipkan LED Merah dan bunyikan Buzzer, pastikan LED Hijau padam
    digitalWrite(PIN_LED_GREEN, LOW);
    
    unsigned long currentMillis = millis();
    if (currentMillis - lastBlinkTime >= blinkInterval) {
      lastBlinkTime = currentMillis;
      ledState = !ledState;
      
      digitalWrite(PIN_LED_RED, ledState ? HIGH : LOW);
      digitalWrite(PIN_BUZZER, ledState ? HIGH : LOW);
    }

    // B. Semak sensor pintu (Limit Switch)
    // Jika kotak DIBUKA (membaca HIGH kerana tuas dilepaskan)
    if (digitalRead(PIN_SENSOR) == HIGH) {
      // Matikan penggera & hidupkan LED Hijau (Sedia semula)
      alarmActive = false;
      digitalWrite(PIN_LED_RED, LOW);
      digitalWrite(PIN_LED_GREEN, HIGH);
      digitalWrite(PIN_BUZZER, LOW);
      
      Serial.println("✅ Kotak dibuka. Penggera dimatikan.");
      
      // Hantar mesej pengesahan ke Telegram
      String successMsg = "✅ Alhamdulillah! Ubat slot " + String(alarms[activeAlarmIndex].name) + " telah diambil oleh pesakit.";
      bot.sendMessage(CHAT_ID, successMsg, "");
      
      activeAlarmIndex = -1;
    } 
    // C. Jika belum dibuka, semak sekiranya telah melebihi had masa (ALERT_DELAY_SECONDS)
    else {
      unsigned long elapsedSeconds = currentEpoch - alarmStartTime;
      if (elapsedSeconds >= ALERT_DELAY_SECONDS && !alarms[activeAlarmIndex].alertSent) {
        // Hantar mesej amaran kecemasan ke Telegram
        String alertMsg = "⚠️ AMARAN KECEMASAN: Kotak ubat belum dibuka untuk slot " 
                          + String(alarms[activeAlarmIndex].name) 
                          + " selepas " + String(ALERT_DELAY_SECONDS / 60) + " minit! Sila periksa pesakit.";
        
        Serial.println("⚠️ Menghantar amaran Telegram (Pesakit tidak buka kotak).");
        if (bot.sendMessage(CHAT_ID, alertMsg, "")) {
          alarms[activeAlarmIndex].alertSent = true;
        }
      }
    }
  }
}

// ==========================================
// 🛠️ 5. FUNGSI SOKONGAN (HELPER FUNCTIONS)
// ==========================================

// Fungsi menyambung ke WiFi
void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  
  Serial.print("Menghubungkan ke WiFi: ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(1000);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected to WiFi!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nGagal menyambung ke WiFi. Akan cuba lagi...");
  }
}

// Fungsi mendapatkan masa dari NTP dan set RTC dalaman Arduino
void syncTimeWithNTP() {
  Serial.println("Mendapatkan waktu dari NTP Server...");
  timeClient.begin();
  
  int attempts = 0;
  bool success = false;
  while (attempts < 5) {
    if (timeClient.update()) {
      success = true;
      break;
    }
    delay(1000);
    attempts++;
  }

  if (success) {
    unsigned long epochTime = timeClient.getEpochTime();
    RTCTime timeToSet(epochTime);
    RTC.setTime(timeToSet);
    Serial.print("RTC berjaya disegerakkan! Waktu RTC sekarang: ");
    Serial.println(timeClient.getFormattedTime());
  } else {
    Serial.println("Gagal mendapatkan waktu dari NTP. RTC menggunakan waktu lalai.");
  }
}

// Fungsi format paparan masa
void printTwoDigits(int number) {
  if (number < 10) {
    Serial.print("0");
  }
  Serial.print(number);
}
