# Development Guide — Firmware ESP32 8 LED + HC-SR04 + Panel Surya

Dokumen ini menjelaskan struktur firmware, alur logika non-blocking, pemrosesan sinyal sensor, panduan kustomisasi, serta prosedur debugging untuk pengembangan lanjutan proyek **Sistem Pencahayaan Otomatis 8 LED Berbasis ESP32 & Panel Surya**.

---

## 1. Arsitektur & Struktur Fungsi Firmware

Firmware ditulis menggunakan framework **Arduino untuk ESP32** dalam satu berkas utama (`.ino`) dengan pemisahan fungsi yang modular:

| Fungsi | Tanggung Jawab |
| :--- | :--- |
| `setSemuaLed(bool nyala)` | Mengatur status `HIGH`/`LOW` secara serempak pada seluruh pin di array `LED_PINS[8]`. |
| `jalankanKelapKelip(unsigned long now)` | Menghitung fase nyala/mati LED berbasis `millis()` dan `INTERVAL_KEDIP_MS` tanpa memblokir eksekusi program. |
| `bacaJarakSekaliCm()` | Memicu pulsa `TRIG` (10 µs), membaca durasi pantulan `ECHO` dengan timeout `6000 µs`, lalu mengonversinya ke sentimeter. |
| `bacaJarakStabilCm()` | Mengambil 3 sampel berurutan (jeda 10 ms) dan mengembalikan **nilai tengah (median)** untuk menyaring pantulan liar. |
| `setup()` | Inisialisasi Serial (`115200` baud), konfigurasi mode pin GPIO, dan menjalankan tes boot (semua 8 LED menyala 1 detik). |
| `loop()` | Menjalankan polling sensor tiap `150 ms`, logika konfirmasi deteksi, serta timer non-blocking `10 detik` untuk animasi kelap-kelip. |

---

## 2. Alur Logika & Timer Non-Blocking

Firmware menghindari penggunaan `delay()` panjang di dalam `loop()` agar pembacaan sensor tetap responsif saat LED sedang berkedip.

```text
[IDLE: LED Mati]
       │
       ▼ (Setiap 150 ms: bacaJarakStabilCm())
  Jarak 2–60 cm? ──Tidak──► Reset hitunganDeteksi = 0
       │ Ya
       ▼
  hitunganDeteksi++
  (Sudah >= 3x berturut-turut?) ──Tidak──► Tunggu siklus baca berikutnya
       │ Ya
       ▼
[AKTIF: ledAktif = true, ledMatiPadaMs = now + 10000]
       │
       ├──► Selama now < ledMatiPadaMs : jalankanKelapKelip(now)
       │    (Jika objek masih di 2–60 cm, ledMatiPadaMs otomatis diperpanjang +10 dtk)
       │
       └──► Saat (long)(now - ledMatiPadaMs) >= 0 :
            Matikan semua LED, reset ledAktif & hitunganDeteksi -> kembali ke IDLE
```

* **Keamanan Rollover `millis()`:** Perbandingan waktu menggunakan `(long)(now - ledMatiPadaMs) >= 0` agar timer tetap bekerja akurat meskipun perangkat menyala terus-menerus melewati batas rollover `unsigned long` (~49 hari).

---

## 3. Pemrosesan Sinyal Sensor HC-SR04

1. **Konversi Jarak:**
   $$\text{Jarak (cm)} = \frac{\text{durasi (µs)} \times 0{,}0343}{2}$$
   Angka `0.0343 cm/µs` adalah kecepatan suara di udara (~343 m/s), dibagi 2 untuk perjalanan pulang-pergi gelombang.
2. **Optimasi Timeout `pulseIn`:**
   Batas waktu baca diatur ke **`6000 µs`** (~103 cm). Nilai ini jauh lebih cepat dibanding timeout bawaan (`26000 µs`), sehingga saat tidak ada objek di depan sensor, siklus kedip LED `200 ms` tetap terasa halus.
3. **Filter Median + Konfirmasi Berturut-turut:**
   * **Filter Median (3 sampel):** Membuang lonjakan angka ekstrem (glitch) yang sering muncul dari pantulan miring atau gangguan listrik.
   * **Konfirmasi (`KONFIRMASI_MIN = 3`):** Membutuhkan 3 pembacaan valid berturut-turut (~450 ms) sebelum memicu LED, efektif meredam pemicuan palsu dari objek yang hanya lewat di tepi sudut baca ~15°.

---

## 4. Panduan Kustomisasi & Tuning

Seluruh parameter perilaku berada di bagian atas kode agar mudah diubah saat eksperimen:

| Konstanta | Default | Cara Menyesuaikan |
| :--- | :---: | :--- |
| `LED_PINS[JUMLAH_LED]` | `{13, 14, 26, 27, 25, 33, 32, 19}` | Ubah pin jika layout breadboard berubah (hindari GPIO 6–11 dan pin *input-only* 34–39 untuk LED). |
| `JARAK_MIN_CM` / `JARAK_MAKS_CM` | `2.0` / `60.0` | Sesuaikan rentang deteksi. Jika `JARAK_MAKS_CM` dinaikkan > 90 cm, naikkan juga timeout `pulseIn` (rumus aman: `JARAK_MAKS_CM * 65`). |
| `DURASI_NYALA_MS` | `10000` | Lama LED menyala setelah pemicuan terakhir (dalam milidetik). |
| `INTERVAL_KEDIP_MS` | `200` | Perkecil (misal `100`) untuk kedip cepat/strobo, atau perbesar (misal `400`) untuk kedip santai. |
| `KONFIRMASI_MIN` | `3` | Naikkan ke `4` atau `5` jika lingkungan banyak gangguan pantulan; turunkan ke `1` atau `2` jika ingin respons instan. |
| `MODE_KEDIP_TERUS` | `false` | Set ke `true` saat ingin menguji rangkaian 8 LED dan kestabilan daya baterai tanpa melibatkan sensor. |

---

## 5. Debugging & Verifikasi Saat Pengembangan

### Membaca Log Serial Monitor (`115200` baud)
* `=== TES BOOT: SEMUA 8 LED NYALA 1 DETIK ===` → Memastikan semua 8 pin GPIO dan LED aktif sejak startup.
* `[HC-SR04] Jarak stabil: XX.X cm` → Menampilkan hasil median yang lolos filter.
* `>>> TERPICU! Semua 8 LED kelap-kelip 10 detik.` → Konfirmasi `KONFIRMASI_MIN` terpenuhi dan timer aktif.
* `[LED OFF] 10 detik selesai.` → Timer berakhir dan seluruh LED dimatikan.

### Isolasi Masalah Hardware vs Software
1. **Uji LED tanpa sensor:** Ubah `MODE_KEDIP_TERUS = true` lalu upload. Jika ada LED yang mati atau redup, masalah ada di kabel, polaritas LED, atau nilai resistor (bukan di logika sensor).
2. **Uji sensor tanpa beban LED:** Pantau nilai `[HC-SR04] Jarak stabil` di Serial Monitor sambil menggerakkan objek datar (karton/tangan) di jarak 10 cm, 30 cm, dan 60 cm.
3. **Uji kestabilan daya baterai & panel surya:** Jalankan rangkaian lewat output 5V **18650 Battery Shield V3** dan pastikan ESP32 tidak mengalami *brownout reset* saat 8 LED menyala serentak.

---

## 6. Ide Pengembangan Lanjutan (Roadmap)

* **Efisiensi Daya Baterai:** Menambahkan mode *Light Sleep* ESP32 di antara jeda pembacaan sensor atau mematikan radio Wi-Fi/Bluetooth (`WiFi.mode(WIFI_OFF)`) untuk memperpanjang durasi pakai baterai 18650.
* **Deteksi Garis Lurus Presisi:** Mengganti HC-SR04 dengan sensor laser Time-of-Flight **VL53L0X** (I2C) apabila maket membutuhkan sudut baca sangat sempit tanpa pantulan samping.
* **Kontrol Kecerahan PWM (`analogWrite` / LEDC):** Menambahkan efek *fade-in / fade-out* halus pada ke-8 LED menggunakan kanal PWM ESP32.
* **Monitoring Baterai:** Membaca tegangan baterai 18650 lewat pembagi tegangan ke pin ADC ESP32 (misalnya `GPIO 34`) untuk memberi indikator saat baterai perlu diisi ulang.
