const int TRIG_PIN = 5;
const int ECHO_PIN = 18;
const int JUMLAH_LED = 8;
const int LED_PINS[JUMLAH_LED] = {13, 14, 26, 27, 25, 33, 32, 19};

const float JARAK_MIN_CM  = 2.0;
const float JARAK_MAKS_CM = 50.0;
const unsigned long DURASI_NYALA_MS   = 1000;
const unsigned long INTERVAL_KEDIP_MS = 100; 

const bool MODE_KEDIP_TERUS = false;

unsigned long ledMatiPadaMs = 0;
bool ledAktif = false;

void setSemuaLed(bool nyala) {
  for (int i = 0; i < JUMLAH_LED; i++) {
    digitalWrite(LED_PINS[i], nyala ? HIGH : LOW);
  }
}

void jalankanKelapKelip(unsigned long now) {
  bool nyala = ((now / INTERVAL_KEDIP_MS) % 2) == 0;
  setSemuaLed(nyala);
}

float bacaJarakMentahCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long durasi = pulseIn(ECHO_PIN, HIGH, 26000);
  if (durasi == 0) return -1.0;
  return (durasi * 0.0343f) / 2.0f;
}

void setup() {
  Serial.begin(115200);
  delay(300);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  for (int i = 0; i < JUMLAH_LED; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }

  Serial.println("\n=== TES BOOT: SEMUA 8 LED NYALA 1 DETIK ===");
  setSemuaLed(true);
  delay(1000);
  setSemuaLed(false);

  Serial.println("=== SIAP! Sensor aktif untuk jarak 2 - 10 cm (kelap-kelip 5 detik) ===\n");
}

void loop() {
  unsigned long now = millis();

  if (MODE_KEDIP_TERUS) {
    jalankanKelapKelip(now);
    return;
  }

  // Cek HC-SR04 tiap 300 ms
  static unsigned long lastBacaMs = 0;
  if (now - lastBacaMs >= 300) {
    lastBacaMs = now;
    float jarak = bacaJarakMentahCm();

    if (jarak < 0) {
      Serial.println("[HC-SR04] Tidak ada pantulan (-1) -> cek kabel VCC/GND/TRIG/ECHO");
    } else {
      Serial.printf("[HC-SR04] Jarak terbaca: %.1f cm\n", jarak);
      if (jarak >= JARAK_MIN_CM && jarak <= JARAK_MAKS_CM) {
        if (!ledAktif) {
          Serial.println(">>> TERPICU! Semua 8 LED kelap-kelip 5 detik.");
        }
        ledAktif = true;
        ledMatiPadaMs = now + DURASI_NYALA_MS;
      }
    }
  }

  if (ledAktif) {
    if ((long)(now - ledMatiPadaMs) >= 0) {
      ledAktif = false;
      setSemuaLed(false);
      Serial.println("[LED OFF] 1 detik selesai.");
    } else {
      jalankanKelapKelip(now);
    }
  }
}
