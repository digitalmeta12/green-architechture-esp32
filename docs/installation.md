# Installation & Setup Guide — Sistem Pencahayaan Otomatis 8 LED ESP32 & Panel Surya

Panduan ini menjelaskan langkah-langkah perakitan perangkat keras, instalasi perangkat lunak, upload firmware, hingga pengujian rangkaian **ESP32 + HC-SR04 + 8 LED + Panel Surya 6V 2W**.

---

## 1. Persiapan Awal

### Perangkat Lunak
* **Arduino IDE 2.x** (terpasang di komputer/laptop).
* **Driver USB-to-Serial** sesuai chip board ESP32 kamu (`CP2102` atau `CH340`).
* **Kabel USB Data** (pastikan mendukung transfer data, bukan kabel *charging-only*).

### Perangkat Keras
* 1× ESP32 DevKit V1 (30-pin)
* 1× Sensor Ultrasonik HC-SR04
* 8× LED 5mm + 8× Resistor 220 Ω
* 1 set Pembagi Tegangan ECHO (`1 kΩ + 2 kΩ`, atau rasio 1:2 seperti `3×220 Ω + 6×220 Ω`)
* 1× Panel Surya Mini 6V 2W + 1× Dioda Schottky 1N5819
* 1× 18650 Battery Shield V3 + 1× Baterai Li-Ion 18650 (3.7V)
* Breadboard & kabel jumper secukupnya

> **Keamanan:** Pastikan saklar pada **18650 Battery Shield V3** dalam posisi **OFF** dan kabel USB terlepas dari komputer selama proses merakit kabel.

---

## 2. Perakitan Perangkat Keras

### Langkah 1 — Sistem Daya Panel Surya
1. Hubungkan kabel positif (`+`) panel surya 6V 2W ke kaki **anoda** dioda **1N5819** (sisi tanpa garis perak).
2. Hubungkan kaki **katoda** dioda **1N5819** (sisi bergaris perak) ke jalur positif (`+`) kabel input Micro-USB/Type-C yang masuk ke port *charging* **18650 Battery Shield V3**.
3. Hubungkan kabel negatif (`−`) panel surya langsung ke jalur negatif (`−`) kabel input tersebut.
4. Pasang baterai **18650 3.7V** ke holder Battery Shield V3. **Perhatikan tanda `+` dan `−` pada holder** agar polaritas tidak terbalik.

### Langkah 2 — Sensor HC-SR04 & Pembagi Tegangan ECHO
1. Sambungkan pin sensor HC-SR04 ke ESP32 sesuai tabel berikut:
   * `VCC` → `VIN` (5V) pada ESP32
   * `GND` → `GND` pada ESP32 (rel GND bersama)
   * `TRIG` → `GPIO 5`
2. Buat rangkaian **pembagi tegangan 5V → 3,3V** untuk pin `ECHO`:
   * Hubungkan pin `ECHO` HC-SR04 → **R1 (1 kΩ)** → **titik cabang (node)** → **GPIO 18** ESP32.
   * Dari **titik cabang (node)** yang sama → **R2 (2 kΩ)** → **GND** bersama.
   * *(Alternatif jika hanya memiliki resistor 220 Ω: gunakan 3 resistor 220 Ω seri untuk R1 = 660 Ω dan 6 resistor 220 Ω seri untuk R2 = 1,32 kΩ).*
3. *(Opsional untuk deteksi lebih lurus)* Pasang dua tabung kecil terpisah (panjang 2–3 cm, dilapisi tisu/busa tipis di bagian dalam) pada mata pemancar `T` dan penerima `R` HC-SR04.

### Langkah 3 — Rangkaian 8 LED
1. Pasang 8 buah LED di breadboard.
2. Sambungkan masing-masing kaki panjang (**Anoda `+`**) melalui resistor seri **220 Ω** ke pin GPIO berikut:
   * LED 1 → `GPIO 13`
   * LED 2 → `GPIO 14`
   * LED 3 → `GPIO 26`
   * LED 4 → `GPIO 27`
   * LED 5 → `GPIO 25`
   * LED 6 → `GPIO 33`
   * LED 7 → `GPIO 32`
   * LED 8 → `GPIO 19`
3. Gabungkan semua kaki pendek (**Katoda `−`**) dari ke-8 LED ke satu rel **GND** bersama yang terhubung ke pin `GND` ESP32.

---

## 3. Konfigurasi Arduino IDE & Upload Firmware

1. Buka **Arduino IDE**, lalu masuk ke **File → Preferences**.
2. Pada kolom **Additional Boards Manager URLs**, tambahkan:
   ```text
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. Buka **Tools → Board → Boards Manager**, cari **`esp32`** (by Espressif Systems), lalu klik **Install**.
4. Hubungkan ESP32 ke komputer menggunakan kabel USB data.
5. Pilih konfigurasi board di menu **Tools**:
   * **Board:** `DOIT ESP32 DEVKIT V1`
   * **Port:** pilih port COM/USB yang muncul untuk ESP32.
6. Buat sketch baru, tempelkan kode firmware 8 LED kelap-kelip (jarak `2–60 cm`, filter median + konfirmasi `3×`, durasi `10 detik`), lalu klik tombol **Upload**.
   * *Catatan:* Jika muncul pesan `Connecting........_____` di konsol, tekan dan tahan tombol **BOOT** pada board ESP32 selama 1–2 detik hingga proses upload berjalan.

---

## 4. Pengujian & Aktivasi Mode Mandiri (Panel Surya)

1. **Uji lewat USB Komputer & Serial Monitor:**
   * Buka **Tools → Serial Monitor** dan atur baud rate ke **`115200`**.
   * Tekan tombol **EN** (Reset) pada ESP32. Pastikan ke-8 LED menyala penuh selama **1 detik** saat boot.
   * Letakkan tangan atau objek lurus di depan sensor HC-SR04 pada jarak **2–60 cm**. Pastikan Serial Monitor mencetak jarak stabil dan ke-8 LED berkedip bersamaan selama **10 detik**, lalu mati otomatis.
2. **Pindah ke Sumber Daya Panel Surya (Mandiri):**
   * Cabut kabel USB ESP32 dari komputer.
   * Colokkan kabel USB ESP32 ke port output **USB-A 5V** pada **18650 Battery Shield V3**.
   * Geser saklar Battery Shield V3 ke posisi **ON**.
   * Tempatkan panel surya 6V 2W di area yang terkena cahaya matahari untuk pengisian daya baterai otomatis.

---

## 5. Troubleshooting Cepat

| Gejala | Kemungkinan Penyebab | Solusi |
| :--- | :--- | :--- |
| Serial Monitor menampilkan `Di luar jangkauan / tidak ada pantulan` terus-menerus | Kabel `TRIG`/`ECHO` tertukar, kabel `VCC` masuk ke `3V3` (bukan `VIN`), atau pembagi tegangan putus | Pastikan `VCC` ke `VIN` (5V), `TRIG` ke GPIO 5, `ECHO` melewati pembagi tegangan ke GPIO 18 |
| Salah satu atau semua LED tidak menyala | Polaritas LED terbalik atau jalur GND belum tersambung ke ESP32 | Pastikan kaki panjang (`+`) ke resistor/GPIO dan kaki pendek (`−`) ke rel GND bersama |
| LED menyala tetapi terasa redup | Nilai resistor terlalu besar (misalnya 1 kΩ) atau baterai 18650 lemah | Gunakan resistor 100–220 Ω untuk tiap LED dan isi penuh baterai 18650 |
| Sensor masih terpicu objek di samping | Ada dinding/benda dekat di kiri-kanan sensor dalam sudut ~15° | Pasang tabung peredam 2–3 cm terpisah di mata `T` dan `R`, atau naikkan `KONFIRMASI_MIN` di kode |
| Gagal upload di Arduino IDE | Driver USB belum terpasang atau kabel hanya untuk cas | Instal driver CP2102/CH340, ganti kabel USB data, dan tahan tombol `BOOT` saat *Connecting...* |
