# 🌐 Panduan Lengkap Menggunakan Simulator Wokwi (ESP32)

Memandangkan Wokwi tidak menyokong **Arduino Uno R4 WiFi** secara rasmi (hanya ada Uno R3 lama yang tiada WiFi), jalan penyelesaian terbaik untuk mencuba sistem WiFi & Telegram ini adalah dengan menggunakan board **ESP32**. 

Logik penyambungan dan kod adalah **100% sama**, cuma ia menggunakan nama pin yang sepadan dengan ESP32.

Ikuti langkah-langkah di bawah untuk memulakan simulasi:

---

## 1. Mendaftar dan Membuka Wokwi
1. Layari laman web **[wokwi.com](https://wokwi.com)**.
2. Klik butang **Sign up** di penjuru atas kanan (paling mudah masuk menggunakan akaun Google anda).
3. Setelah masuk, scroll ke bawah sehingga anda menemui bahagian **Boards**.
4. Klik pada papan **ESP32** (pilih yang biasa: *ESP32*).

---

## 2. Mengenali Paparan Wokwi
Skrin anda akan terbahagi kepada dua bahagian:
* **Sebelah Kiri (Editor Kod):** Tempat anda menulis kod (fail `sketch.ino`).
* **Sebelah Kanan (Kanvas Litar):** Tempat anda meletakkan perkakasan secara visual (ESP32, LED, wayar).

---

## 3. Menambah Komponen
Di bahagian atas Kanvas Litar (sebelah kanan), terdapat butang **"+" berwarna ungu**. Klik butang tersebut untuk menambah komponen:
1. **LED (Merah):** Klik **"+"** -> Pilih **LED**. Klik pada LED tersebut untuk menukar warnanya ke *red* (jika belum).
2. **LED (Hijau):** Klik **"+"** -> Pilih **LED**. Klik pada LED tersebut, tukar warna kepada *green* di bahagian atas.
3. **Resistor (2 biji):** Klik **"+"** -> Pilih **Resistor**. 
   * *Penting:* Tukar nilai perintang kepada **220** ohm (klik pada perintang, taip `220` dan tukar unit kepada `ohm` di bar pilihan).
4. **Buzzer:** Klik **"+"** -> Pilih **Buzzer** (silinder hitam tanda +).
5. **Slide Switch:** Klik **"+"** -> Pilih **Slide Switch** (ini bertindak sebagai penderia pintu/limit switch kita).

---

## 4. Menyambung Wayar (Wiring ESP32)
Untuk menyambung wayar, anda hanya perlu **klik pada kaki komponen** dan **heret wayar ke pin ESP32**:

* **LED Merah:**
  1. Sambung kaki **Anode (+ / kaki bengkak)** LED Merah ke **Resistor 1**.
  2. Sambung kaki perintang sebelah lagi ke pin **D18** pada ESP32.
  3. Sambung kaki **Cathode (- / kaki lurus)** LED Merah ke pin **GND** pada ESP32.
* **LED Hijau:**
  1. Sambung kaki **Anode (+)** LED Hijau ke **Resistor 2**.
  2. Sambung kaki perintang sebelah lagi ke pin **D19** pada ESP32.
  3. Sambung kaki **Cathode (-)** LED Hijau ke pin **GND** pada ESP32.
* **Buzzer:**
  1. Sambung pin **spk1 (+)** Buzzer ke pin **D21** pada ESP32.
  2. Sambung pin **GND (-)** Buzzer ke pin **GND** pada ESP32.
* **Slide Switch (Limit Switch):**
  1. Suis ini mempunyai 3 kaki. Sambung kaki tengah (**COM**) ke pin **GND** pada ESP32.
  2. Sambung kaki tepi kanan (**NO** atau **L1**) ke pin **D22** pada ESP32.
  3. Biarkan kaki satu lagi tanpa wayar.

*(Anda boleh menukar warna wayar dengan klik pada wayar tersebut dan memilih warna di menu pop-up).*

---

## 5. Memasang Library (Perpustakaan)
Dalam Wokwi, kita perlu memberitahu simulator untuk memuat turun library Telegram:
1. Di bahagian atas editor kod (sebelah kiri), cari tab bernama **Library Manager** (klik tiga titik `...` di tepi tab `sketch.ino`).
2. Klik butang **"+" (Add library)**.
3. Cari dan tambah library berikut:
   * `UniversalTelegramBot`
   * `ArduinoJson`
   * `NTPClient`

---

## 6. Memasukkan Kod & Menjalankan Simulasi
1. Salin keseluruhan kod dari fail **[smart_medicine_box_wokwi.ino](file:///Users/mechanize/Documents/smart-medicine-box/smart_medicine_box_wokwi.ino)**.
2. Padam kod sedia ada di tab `sketch.ino` Wokwi, dan tampalkan kod tadi.
3. Masukkan **Telegram Bot Token** dan **Chat ID** anda yang betul (dari Telegram bot sebenar anda).
4. Klik butang **Play** (ikon bulat hijau dengan anak panah putih) di bahagian atas untuk memulakan simulasi.
5. Lihat paparan **Serial Monitor** di bahagian bawah untuk melihat status WiFi dan waktu internet.
6. Alihkan suis (Slide Switch) untuk menguji simulasi:
   * **Suis ditolak ke kanan (DITUTUP):** Apabila tiba masa ubat, LED Merah berkedip dan Buzzer berbunyi.
   * **Suis ditolak ke kiri (DIBUKA):** Penggera akan mati serta-merta, LED Hijau menyala, dan Telegram akan menghantar notifikasi *"Ubat telah diambil"*.

