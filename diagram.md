# 🔌 Rajah Penyambungan Wayar Litar (Wiring Diagram)

Bahagian ini menunjukkan cara menyambung perkakasan **Arduino Uno R4 WiFi** dengan komponen LED Merah, LED Hijau, Buzzer, dan Limit Switch yang anda miliki.

---

## 📊 Diagram Senibina Perkakasan (Block Diagram)

Berikut adalah aliran sambungan komponen ke pin Arduino Uno R4 WiFi:

```mermaid
graph TD
    subgraph Arduino Uno R4 WiFi
        Pin8[Pin Digital D8]
        Pin7[Pin Digital D7]
        Pin9[Pin Digital D9]
        Pin2[Pin Digital D2]
        GND[Ground GND]
    end

    subgraph Komponen Output
        LEDR[LED Merah]
        LEDG[LED Hijau]
        Buzzer[Active Buzzer]
    end

    subgraph Komponen Input
        Sensor[Limit Switch / Micro Switch]
    end

    Pin8 -->|Melalui Perintang| LEDR
    Pin7 -->|Melalui Perintang| LEDG
    Pin9 --> Buzzer
    Pin2 -->|Kaki NO| Sensor

    LEDR --> GND
    LEDG --> GND
    Buzzer --> GND
    Sensor -->|Kaki COM| GND
```

---

## 🛠️ Langkah Demi Langkah Penyambungan

### 1. Lampu Amaran (LED Merah) & Lampu Bersedia (LED Hijau)
* **LED Merah (Amaran):**
  * Kaki Panjang (+) LED Merah disambungkan ke salah satu kaki **Perintang**.
  * Kaki perintang satu lagi disambungkan ke **Pin D8** pada Arduino.
  * Kaki Pendek (-) LED Merah disambungkan ke baris **GND (Ground)** pada breadboard.
* **LED Hijau (Sedia/Jaya):**
  * Kaki Panjang (+) LED Hijau disambungkan ke salah satu kaki **Perintang**.
  * Kaki perintang satu lagi disambungkan ke **Pin D7** pada Arduino.
  * Kaki Pendek (-) LED Hijau disambungkan ke baris **GND (Ground)** pada breadboard.
* *Nota:* Ambil satu wayar hitam/kelabu untuk menyambungkan baris **GND** pada breadboard ke pin **GND** pada Arduino.

### 2. Pembunyi (Buzzer)
* **Pin Positif (+) Buzzer** (bertanda '+' di atas badan atau kaki lebih panjang) disambungkan ke **Pin D9** pada Arduino.
* **Pin Negatif (-) Buzzer** disambungkan ke pin **GND** pada Arduino.

### 3. Penderia Pintu (Limit Switch)
* Cari tulisan **COM** dan **NO** pada badan Limit Switch anda.
* Sambungkan pin **COM** (selalunya kaki bahagian tengah/bawah) ke pin **GND** Arduino menggunakan wayar jumper.
* Sambungkan pin **NO** (Normally Open - selalunya kaki bahagian bawah berhampiran tuas besi) ke **Pin D2** Arduino menggunakan wayar jumper.
* Biarkan pin **NC** (Normally Closed) kosong tanpa sebarang wayar.

---

## 📌 Gambar Hiasan Reka Bentuk Fizikal Kotak

```
        +----------------------------------------+
        |                [PENUTUP]               |
        |              [Dinding Box]             |
        +----------------------------------------+
        |                                        |
        |  [= Tuas Besi =]                       |
        |  [ Limit Switch ]                      |  <-- Dipasang supaya bila penutup
        |                                        |      ditutup, tuas ditekan rapat.
        |                                        |
        |   (LED Merah)   (LED Hijau)  (Buzzer)  |
        |     [ RED ]       [ GRN ]     [ BUZ ]  |
        |                                        |
        |        +---------------------+         |
        |        | Arduino Uno R4 WiFi |         |
        |        +---------------------+         |
        +----------------------------------------+
```

* **Keadaan Kotak DITUTUP:** Penutup kotak menekan tuas besi limit switch. Litar disambungkan (Pin D2 membaca `LOW`).
* **Keadaan Kotak DIBUKA:** Penutup kotak diangkat, tuas besi terlepas. Litar terputus (Pin D2 membaca `HIGH`). Arduino akan mengesan perubahan ini untuk mematikan penggera dan menghantar notifikasi Telegram.

