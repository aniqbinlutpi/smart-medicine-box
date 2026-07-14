# 💊 Smart Medicine Box (Kotak Ubat Pintar)

Projek ini adalah sebuah kotak ubat pintar berasaskan **Arduino Uno R4 WiFi** yang direka khas untuk membantu warga emas (terutamanya yang menghidap demensia/nyanyuk) supaya tidak terlupa makan ubat. 

---

## 🚀 Bagaimana Projek Ini Berfungsi?
1. **Pemantauan Waktu Nyata (RTC):** Arduino Uno R4 WiFi akan bersambung ke WiFi rumah anda untuk mendapatkan waktu yang tepat (menggunakan waktu internet NTP).
2. **Penggera Visual & Bunyi:** Apabila tiba waktu makan ubat yang telah ditetapkan (contohnya pagi, tengah hari, atau malam), **Buzzer** akan berbunyi secara berterusan (beep-beep) dan lampu **LED** akan berkedip.
3. **Penderiaan Kotak (Sensor):** Pesakit perlu membuka kotak ubat untuk mematikan penggera ini. Sensor magnetik (Reed Switch) dipasang pada penutup kotak untuk mengesan sekiranya kotak dibuka.
4. **Notifikasi Telegram (Amaran Jauh):** Sekiranya kotak ubat **TIDAK dibuka** selepas **5 minit** penggera berbunyi, Arduino akan menghantar mesej amaran ke telefon bimbit penjaga/pesakit menerusi **Telegram Bot**:
   > *"⚠️ AMARAN: Kotak ubat masih belum dibuka untuk slot [Pagi/Tengah Hari/Malam]! Sila periksa pesakit."*

---

## 🔌 1. Rajah Penyambungan Wayar (Hardware Wiring)

Sambungkan komponen anda pada Arduino Uno R4 WiFi seperti di bawah menggunakan **Breadboard** dan **Wayar Jumper**:

| Komponen | Pin Komponen | Sambung ke Pin Arduino | Nota |
| :--- | :--- | :--- | :--- |
| **LED Merah** | Kaki Panjang (+) | **Pin D8** (melalui Perintang) | Lampu amaran (makan ubat) |
| **LED Hijau** | Kaki Panjang (+) | **Pin D7** (melalui Perintang) | Lampu kejayaan / sistem sedia |
| **Kedua-dua LED** | Kaki Pendek (-) | **GND** | Sambung ke baris Ground (-) |
| **Buzzer** | Pin (+) | **Pin D9** | Pin positif |
| | Pin (-) | **GND** | Ground |
| **Limit Switch (Micro Switch)** | Pin **COM** | **GND** | Pin bawah/tengah (Common) |
| (Penderia Pintu) | Pin **NO** (Normally Open) | **Pin D2** | Pin hujung dekat tuas besi |

### Penjelasan Sambungan Limit Switch (Penderia Pintu):
* **Limit Switch** anda mempunyai 3 kaki/pin yang biasanya dilabel sebagai **COM**, **NO**, dan **NC**. 
* Kita hanya akan menggunakan 2 kaki sahaja iaitu **COM** dan **NO** (biarkan pin **NC** kosong tanpa wayar).
* Pasang limit switch ini di bahagian tepi dalam kotak ubat.
* Apabila kotak **DITUTUP**, penutup kotak akan **menekan tuas besi** pada limit switch tersebut. Ini akan menyambungkan litar (menghantar isyarat `LOW` ke Pin D2).
* Apabila kotak **DIBUKA**, tuas besi akan dilepaskan. Litar terputus (menghantar isyarat `HIGH` ke Pin D2). Arduino akan tahu kotak telah dibuka!

---

## 🤖 2. Cara Menyediakan Telegram Bot (Percuma)

Kita menggunakan Telegram kerana ia percuma dan sangat mudah disetup. Ikuti langkah ini untuk mendapatkan **Token Bot** dan **Chat ID**:

### Langkah A: Buat Telegram Bot (Dapatkan Bot Token)
1. Buka aplikasi Telegram di telefon atau komputer anda.
2. Cari `@BotFather` (pastikan ada tanda *verified* biru) dan mulakan perbualan (*Start*).
3. Hantar mesej: `/newbot`
4. Masukkan nama bot anda (contoh: `Kotak Ubat Pintar Bot`).
5. Masukkan *username* unik untuk bot anda yang berakhir dengan perkataan `bot` (contoh: `smart_med_box_123_bot`).
6. `@BotFather` akan menghantar mesej tahniah yang mengandungi **HTTP API Token** (contoh: `6789101112:AAHjdfg...`). Salin token ini!

### Langkah B: Dapatkan Chat ID Anda (ID Penerima Mesej)
1. Cari `@userinfobot` di Telegram dan mulakan perbualan (*Start*).
2. Bot tersebut akan membalas dengan menghantar maklumat akaun anda, termasuk **Id** (nombor siri, contoh: `123456789`).
3. Salin nombor **Id** ini. Ini adalah `CHAT_ID` anda.
4. Pergi semula ke Telegram Bot anda yang baru dibuat tadi (cari username bot anda), dan tekan butang **Start** (Mula). *Langkah ini wajib supaya bot dibenarkan menghantar mesej kepada anda.*

---

## 💻 3. Cara Memasang Perisian & Library (Software Setup)

Memandangkan anda bermula dari sifar (zero basic), ikuti langkah-langkah mudah ini:

### Langkah A: Pasang Arduino IDE
1. Muat turun perisian **Arduino IDE** secara percuma dari laman web rasmi: [https://www.arduino.cc/en/software](https://www.arduino.cc/en/software) (Pilih versi untuk Mac/Windows mengikut komputer anda).
2. Pasang (install) perisian tersebut seperti biasa.

### Langkah B: Pasang Board Arduino Uno R4 WiFi
1. Buka Arduino IDE.
2. Klik ikon **Boards Manager** di menu sebelah kiri (ikon berbentuk papan litar).
3. Taip `Arduino UNO R4` di ruangan carian.
4. Klik **Install** pada pakej **Arduino UNO R4 Boards** by Arduino. Tunggu sehingga selesai.

### Langkah C: Pasang Library yang Diperlukan
Projek ini menggunakan beberapa *library* sedia ada untuk memudahkan komunikasi WiFi, Masa, dan Telegram.
1. Klik ikon **Library Manager** di menu sebelah kiri (ikon berbentuk buku bertindih).
2. Cari dan **Install** library berikut satu persatu:
   * **UniversalTelegramBot** (oleh *Brian Lough*) - Apabila ditanya untuk memasang "dependencies" (seperti `ArduinoJson`), pilih **Install All**.
   * **NTPClient** (oleh *Fabrice Weinberg*)
   * **ArduinoJson** (oleh *Benoit Blanchon*) - Biasanya sudah dipasang sekali semasa anda memasang UniversalTelegramBot.

---

## 📝 4. Cara Menggunakan Kod Pengaturcaraan

1. Buka fail [smart_medicine_box.ino](file:///Users/mechanize/Documents/smart-medicine-box/smart_medicine_box/smart_medicine_box.ino) (fail ini akan dicipta dalam langkah seterusnya).
2. Salin kod tersebut dan tampal (paste) ke dalam Arduino IDE anda.
3. Anda perlu mengubah beberapa maklumat penting dalam kod di bahagian atas:
   ```cpp
   const char* ssid = "NAMA_WIFI_ANDA";       // Ganti dengan nama WiFi rumah / Hotspot anda
   const char* password = "PASSWORD_WIFI";    // Ganti dengan kata laluan WiFi anda
   #define BOTtoken "TOKEN_BOT_TELEGRAM"      // Ganti dengan Token dari BotFather
   #define CHAT_ID "CHAT_ID_TELEGRAM"         // Ganti dengan Chat ID dari userinfobot
   ```
4. Hubungkan papan Arduino Uno R4 WiFi ke komputer menggunakan kabel USB-C.
5. Di Arduino IDE, pilih board yang betul: **Tools > Board > Arduino UNO R4 Boards > Arduino UNO R4 WiFi**.
6. Pilih Port yang betul: **Tools > Port** (Pilih port USB yang sepadan dengan Arduino anda).
7. Klik butang **Upload** (ikon anak panah ke kanan `->` di penjuru atas kiri).
8. Tunggu sehingga paparan menunjukkan *"Done uploading"*.

---

## 🛠️ 5. Cara Menguji Projek (Testing)

1. Buka **Serial Monitor** di Arduino IDE (ikon kanta pembesar di penjuru kanan atas) dan set baud rate kepada `115200`. Anda akan melihat status penyambungan WiFi dan waktu semasa internet dipaparkan.
2. Untuk menguji sistem amaran dengan cepat, anda boleh menukar waktu makan ubat di dalam kod kepada beberapa minit dari waktu semasa anda sekarang.
3. Apabila waktu tersebut tiba:
   * Buzzer akan berbunyi dan **LED Merah** akan berkedip.
   * **Ujian A (Pesakit makan ubat):** Lepaskan tuas besi pada limit switch (simulasi kotak dibuka). Penggera (Buzzer & LED Merah) sepatutnya mati serta-merta, dan **LED Hijau** akan menyala.
   * **Ujian B (Pesakit lupa makan ubat):** Biarkan kotak ditutup (tuas besi ditekan). Selepas tempoh masa yang ditetapkan (lalai: 1 minit untuk ujian, atau 5 minit untuk kegunaan sebenar), anda sepatutnya menerima mesej amaran di Telegram anda!

---

## 🌐 6. Simulasi Atas Talian (Wokwi Simulator)

Jika anda ingin menguji kod dan litar ini secara maya tanpa menyambung perkakasan fizikal dahulu, ikuti langkah ini:

1. Layari laman web **[Wokwi](https://wokwi.com)** dan daftar akaun percuma.
2. Cipta projek baharu dan pilih board **Arduino UNO R4 WiFi**.
3. Tambah komponen berikut di panel lukisan:
   * **LED (Merah & Hijau)** + **Resistors** (Set nilai perintang kepada `220` ohm).
   * **Buzzer**
   * **Slide Switch** atau **Push Button** (sebagai ganti Limit Switch).
4. Sambungkan wayar mengikut pin yang diterangkan dalam [diagram.md](file:///Users/mechanize/Documents/smart-medicine-box/diagram.md).
5. Salin kod dari [smart_medicine_box.ino](file:///Users/mechanize/Documents/smart-medicine-box/smart_medicine_box/smart_medicine_box.ino) dan tampalkan ke dalam tab editor kod Wokwi.
6. **Untuk WiFi di Wokwi, gunakan maklumat khas ini:**
   ```cpp
   const char* ssid     = "Wokwi-GUEST"; // WiFi khas simulator Wokwi
   const char* password = "";            // Kosongkan password
   ```
7. Masukkan **Telegram Bot Token** dan **Chat ID** anda yang sebenar.
8. Tekan butang **Play (Start Simulation)**. Litar maya anda akan bersambung ke internet Wokwi dan anda akan menerima mesej Telegram sebenar di telefon anda!

