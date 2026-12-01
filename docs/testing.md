# Testing & Verification Guide — Sistem Pencahayaan Otomatis 8 LED ESP32 & Panel Surya

Dokumen ini berisi prosedur pengujian terstruktur untuk memverifikasi keamanan rangkaian, akurasi sensor ultrasonik **HC-SR04**, fungsi kelap-kelip **8 LED selama 10 detik**, serta kestabilan sistem daya **panel surya 6V 2W + 18650 Battery Shield V3**.

---

## 1. Peralatan Pengujian
* Komputer/laptop dengan **Arduino IDE Serial Monitor** (`115200` baud).
* Penggaris atau meteran (minimal 100 cm).
* Objek uji datar (karton, buku, atau telapak tangan).
* Stopwatch (bisa dari ponsel).
* *(Opsional)* Multimeter digital untuk memeriksa tegangan pembagi `ECHO` dan keluaran panel surya.

---

## 2. Checklist Keamanan Sebelum Menyalakan Daya
Lakukan pemeriksaan berikut sebelum mencolokkan USB atau menyalakan saklar **18650 Battery Shield V3**:

- [ ] Polaritas baterai **18650** di holder Battery Shield V3 sudah sesuai tanda `+` dan `−`.
- [ ] Garis perak (katoda) dioda **1N5819** menghadap ke input **Battery Shield V3**, bukan ke panel surya.
- [ ] Pin `ECHO` HC-SR04 sudah melewati **pembagi tegangan 5V → 3,3V** sebelum masuk ke `GPIO 18`.
- [ ] Seluruh jalur **GND** (ESP32, HC-SR04, R2 pembagi tegangan, dan 8 katoda LED) terhubung bersama.
- [ ] Tidak ada kaki resistor atau kaki LED yang saling bersentuhan (*short circuit*) di breadboard.

---

## 3. Skenario Uji Fungsional (Test Cases)

| ID | Pengujian | Langkah Pengujian | Hasil yang Diharapkan |
| :--- | :--- | :--- | :--- |
| **TC-01** | **Tes Boot 8 LED** | Hubungkan ESP32 ke USB, buka Serial Monitor (`115200`), lalu tekan tombol `EN` (Reset). | Semua 8 LED (`GPIO 13, 14, 26, 27, 25, 33, 32, 19`) menyala terang bersamaan selama **1 detik**, lalu mati. Serial mencetak pesan `=== SIAP! ===`. |
| **TC-02** | **Isolasi Hardware LED** | Set `MODE_KEDIP_TERUS = true` sementara, upload, lalu amati selama 30 detik. *(Kembalikan ke `false` setelah selesai).* | Semua 8 LED berkedip serentak dengan interval `200 ms`, kecerahan merata, dan ESP32 tidak mengalami reset mendadak. |
| **TC-03** | **Akurasi Jarak HC-SR04** | Letakkan objek datar tegak lurus di depan sensor pada jarak **10 cm**, **30 cm**, dan **60 cm** menggunakan penggaris. | Nilai `[HC-SR04] Jarak stabil` di Serial Monitor sesuai dengan penggaris (toleransi wajar **±1–2 cm**). |
| **TC-04** | **Pemicuan & Durasi 10 Detik** | Letakkan objek di jarak **30 cm** selama ~1 detik hingga LED mulai berkedip, segera jauhkan objek, lalu mulai stopwatch. | Serial mencetak `>>> TERPICU!`, ke-8 LED kelap-kelip bersamaan selama **~10 detik**, lalu mati otomatis dengan log `[LED OFF] 10 detik selesai.`. |
| **TC-05** | **Perpanjangan Timer (Re-trigger)** | Tahan objek di jarak **30 cm** selama **5 detik**, lalu jauhkan objek dan ukur waktu hingga LED mati. | Timer terus diperbarui selama objek terdeteksi; LED baru mati sekitar **10 detik setelah objek menjauh** (total ~15 detik). |
| **TC-06** | **Batas Luar Jarak (> 60 cm)** | Letakkan objek lurus di jarak **70 cm** dan **90 cm** selama 5 detik. | Serial tetap membaca jarak atau pesan di luar jangkauan, tetapi **LED tidak menyala**. |
| **TC-07** | **Filter Pantulan Samping & Gerakan Sekilas** | Lewatkan tangan sangat cepat (< 0,3 detik) di depan sensor atau letakkan objek di sisi samping sensor (di luar garis lurus). | Filter median + `KONFIRMASI_MIN = 3` menahan pemicuan palsu sehingga LED tidak menyala tanpa objek stabil di depan sensor. |
| **TC-08** | **Daya Mandiri Battery Shield V3** | Cabut USB dari komputer, sambungkan ESP32 ke output **USB-A 5V** Battery Shield V3, geser saklar ke **ON**, lalu picu sensor 3 kali berturut-turut. | ESP32 menyala normal, semua 8 LED berkedip terang tanpa *brownout/reset*, dan durasi tetap 10 detik. |
| **TC-09** | **Pengisian Panel Surya & Proteksi Arus Balik** | Arahkan panel surya 6V 2W ke cahaya matahari langsung, amati indikator *charging* di Battery Shield V3. Lalu tutup panel hingga gelap. | Lampu indikator pengisian menyala saat terkena cahaya dan mati saat panel tertutup tanpa menarik daya balik dari baterai (terlindungi dioda 1N5819). |
| **TC-10** | **Cek Tegangan Aman ECHO *(Opsional)*** | Ukur tegangan pada titik sambungan `GPIO 18` dengan multimeter saat sensor aktif. | Tegangan tidak melebihi **3,3V** (aman untuk batas maksimal pin GPIO ESP32). |

---

## 4. Log Hasil Pengujian (Template)

Gunakan tabel ini untuk mencatat hasil uji sebelum pemasangan akhir ke maket:

| Tanggal | ID Test | Hasil Aktual | Status (`PASS` / `FAIL`) | Catatan / Tindak Lanjut |
| :--- | :---: | :--- | :---: | :--- |
| | TC-01 | | | |
| | TC-02 | | | |
| | TC-03 | | | |
| | TC-04 | | | |
| | TC-05 | | | |
| | TC-06 | | | |
| | TC-07 | | | |
| | TC-08 | | | |
| | TC-09 | | | |
| | TC-10 | | | |

---

## 5. Kriteria Lulus (Acceptance Criteria)
Rangkaian dinyatakan **siap dipasang permanen pada maket** apabila:
1. Seluruh skenario **TC-01 hingga TC-09** berstatus **PASS**.
2. Tidak ada pemicuan palsu berulang saat lingkungan sekitar sensor kosong selama pengamatan minimal 2 menit.
3. Sistem dapat beroperasi stabil minimal 10 siklus pemicuan berturut-turut menggunakan daya baterai **18650 Battery Shield V3** tanpa mengalami restart.
