/*
 * =========================================================================
 * FIRMWARE FIKS ESP32 DIORAMA 4 SLOT — ARSITEKTUR PUB/SUB MQTT (SPCT AIOT)
 * =========================================================================
 * Integrasi Penuh Sistem Parkir Cerdas Terintegrasi AIoT (SPCT AIoT)
 *
 * Arsitektur Publish / Subscribe (MQTT):
 *   1. PUBLISH  -> esp32/parkir/proyek4/event     (Instan, QoS 1)
 *      - {"event":"BTN_PRESS","gate":1..4}  : Trigger ALPR Kiosk Masuk/Keluar
 *      - {"event":"ESP_ONLINE","ip":"..."}  : Minta sinkronisasi LED & OLED
 *   2. PUBLISH  -> esp32/parkir/proyek4/telemetry (Periodik tiap 500 ms)
 *      - Jarak 4x HC-SR04 (deteksi objek & anomali < 6.0 cm di backend),
 *        status 4 LED MKH, sudut 4 servo, dan status 4 push button.
 *   3. SUBSCRIBE <- esp32/parkir/proyek4/cmd      (Perintah dari Spring Boot)
 *      - Buka/tutup cepat servo gerbang terkait + auto-close 5 detik
 *      - Update warna LED MKH (OFF / KUNING / HIJAU / MERAH_KEDIP)
 *      - Update teks 3 baris dinamis pada 4 layar OLED SSD1306
 *
 * Pemetaan 4 Slot Fisik Terkalibrasi (Mode IOT_DIORAMA):
 *   - Slot 1 (us1, LED 1) -> M1-02 (MOTOR 2) [Auto-Full M1-03..M3-16]
 *   - Slot 2 (us2, LED 2) -> M1-01 (MOTOR 1)
 *   - Slot 3 (us3, LED 3) -> B1-02 (MOBIL 2) [Auto-Full B1-03..B3-16]
 *   - Slot 4 (us4, LED 4) -> B1-01 (MOBIL 1)
 *
 * Pemetaan 4 Gerbang Fisik (Push Button + Servo + OLED Kanal 0..3):
 *   - Gate 1 -> PG-IN-MOB  (Masuk Mobil)  : BTN GPIO 2,  SERVO GPIO 25, OLED Ch 0
 *   - Gate 2 -> PG-IN-MOT  (Masuk Motor)  : BTN GPIO 16, SERVO GPIO 13, OLED Ch 1
 *   - Gate 3 -> PG-OUT-MOB (Keluar Mobil) : BTN GPIO 32, SERVO GPIO 27, OLED Ch 2
 *   - Gate 4 -> PG-OUT-MOT (Keluar Motor) : BTN GPIO 4,  SERVO GPIO 14, OLED Ch 3
 *
 * Konvensi LED MKH (Selaras Monitoring Slot Aplikasi):
 *   - OFF         : Slot KOSONG (jarak >= 6 cm, belum dipesan & belum terisi)
 *   - KUNING      : Slot DIPESAN (alokasi masuk berhasil, menunggu kendaraan tiba)
 *   - HIJAU       : Slot TERISI valid (kendaraan tiba < 6 cm di slot pesanan)
 *   - MERAH_KEDIP : ANOMALI parkir (jarak < 6 cm di slot KOSONG / gangguan sensor)
 * =========================================================================
 */

// Import pustaka WiFi untuk mengelola koneksi jaringan Wi-Fi pada mikrokontroler ESP32
#include <WiFi.h>
// Import pustaka PubSubClient untuk komunikasi publish dan subscribe protokol MQTT
#include <PubSubClient.h>
// Import pustaka ESP32Servo untuk mengendalikan 4 motor servo PWM khusus ESP32
#include <ESP32Servo.h>
// Import pustaka Wire untuk komunikasi jalur bus I2C ke multiplexer TCA9548A dan layar OLED
#include <Wire.h>
// Import pustaka Adafruit_GFX untuk fungsi penggambaran grafis dasar (teks, garis, kotak) pada OLED
#include <Adafruit_GFX.h>
// Import pustaka Adafruit_SSD1306 sebagai driver layar OLED SSD1306 beresolusi 128x64 piksel
#include <Adafruit_SSD1306.h>

// =========================================================================
// 1. KONFIGURASI WIFI & BROKER MQTT LOKAL (SESUAIKAN DENGAN JARINGAN AKTIF)
// =========================================================================

// Deklarasi konstanta WIFI_SSID bertipe const char* untuk menyimpan nama jaringan Wi-Fi lokal diorama
const char* WIFI_SSID   = "Kost Pandawa";
// Deklarasi konstanta WIFI_PASS bertipe const char* untuk menyimpan kata sandi jaringan Wi-Fi lokal
const char* WIFI_PASS   = "KostPandawa4";

// Deklarasi konstanta MQTT_BROKER bertipe const char* untuk menyimpan alamat IP Wi-Fi PC broker Mosquitto lokal
const char* MQTT_BROKER = "192.168.100.15";
// Deklarasi konstanta MQTT_PORT bertipe int dengan inisialisasi nilai 1883 sebagai port standar MQTT
const int   MQTT_PORT   = 1883;
// Deklarasi konstanta BASE_TOPIC bertipe const char* untuk menyimpan awalan topik dasar MQTT diorama
const char* BASE_TOPIC  = "esp32/parkir/proyek4";

// Deklarasi variabel topik komunikasi dua arah bertipe String antara ESP32 dan Backend Spring Boot
String topicTelemetry = String(BASE_TOPIC) + "/telemetry"; // Topik untuk publish data telemetri sensor tiap 500 ms
String topicEvent     = String(BASE_TOPIC) + "/event";     // Topik untuk publish event tombol & gerbang secara instan
String topicCmd       = String(BASE_TOPIC) + "/cmd";       // Topik untuk subscribe perintah servo, LED, dan OLED dari backend

// Deklarasi objek espClient dari kelas WiFiClient sebagai klien soket TCP Wi-Fi
WiFiClient espClient;
// Deklarasi objek mqtt dari kelas PubSubClient yang dihubungkan dengan objek espClient
PubSubClient mqtt(espClient);

// =========================================================================
// 2. PIN 4 SENSOR HC-SR04 (TRIG & ECHO TERPISAH PENUH)
// =========================================================================

// Deklarasi konstanta array TRIG_PIN bertipe int[4] untuk menyimpan nomor pin Trigger HC-SR04 Slot 1 sampai 4
const int TRIG_PIN[4] = {5, 19, 26, 33};
// Deklarasi konstanta array ECHO_PIN bertipe int[4] untuk menyimpan nomor pin Echo HC-SR04 Slot 1 sampai 4
const int ECHO_PIN[4] = {18, 21, 34, 35};

// Struktur data HasilSensor untuk menyimpan hasil pengukuran jarak dari satu sensor ultrasonik
struct HasilSensor {
  long durasiUs;      // Deklarasi atribut durasiUs bertipe long untuk menyimpan durasi pulsa gema dalam mikrodetik
  float jarakCm;      // Deklarasi atribut jarakCm bertipe float untuk menyimpan hasil jarak objek dalam sentimeter
  const char* status; // Deklarasi atribut status bertipe const char* untuk menyimpan status baca ("OK", "TIMEOUT", dll.)
};

// Deklarasi array dataUS bertipe HasilSensor[4] untuk menyimpan data pengukuran 4 sensor HC-SR04
HasilSensor dataUS[4];
// Deklarasi variabel indeksSensorGiliran bertipe int dengan inisialisasi 0 untuk giliran pemindaian sensor agar bebas interferensi
int indeksSensorGiliran = 0;
// Deklarasi variabel waktuSebelumnyaSensor bertipe unsigned long dengan inisialisasi 0 untuk mencatat waktu baca sensor terakhir (ms)
unsigned long waktuSebelumnyaSensor = 0;
// Deklarasi konstanta INTERVAL_SCAN_MS bertipe unsigned long sebesar 100 sebagai jeda pembacaan antar sensor (100 ms)
const unsigned long INTERVAL_SCAN_MS = 100;

// =========================================================================
// 3. PIN 4 SERVO 180° (SUDUT FIKS) & 4 PUSH BUTTON (INPUT_PULLUP)
// =========================================================================

// Deklarasi konstanta array PIN_SERVO bertipe int[4] untuk menyimpan pin PWM 4 servo gerbang
const int PIN_SERVO[4] = {25, 13, 27, 14};
// Deklarasi konstanta array PIN_BTN bertipe int[4] untuk menyimpan pin 4 tombol gerbang mode INPUT_PULLUP
const int PIN_BTN[4]   = {2, 16, 32, 4};

// Deklarasi konstanta array SUDUT_TURUN bertipe int[4] untuk menyimpan posisi sudut palang TERTUTUP (mendatar)
const int SUDUT_TURUN[4] = {180, 180, 0,  0};
// Deklarasi konstanta array SUDUT_NAIK bertipe int[4] untuk menyimpan posisi sudut palang TERBUKA (terangkat ke atas)
const int SUDUT_NAIK[4]  = {90,  90,  90, 90};

// Deklarasi konstanta INTERVAL_GERAK_SERVO_MS bertipe unsigned long sebesar 6 ms sebagai jeda per langkah gerak servo
const unsigned long INTERVAL_GERAK_SERVO_MS = 6;
// Deklarasi konstanta LANGKAH_DERAJAT bertipe int sebesar 10 derajat untuk kenaikan/penurunan sudut per langkah
const int LANGKAH_DERAJAT = 10;

// Deklarasi konstanta array NAMA_GERBANG bertipe const char*[4] untuk label nama 4 gerbang pada OLED dan Serial Monitor
const char* NAMA_GERBANG[4] = {
  "MASUK MOBIL",  // Indeks 0: Gate 1 -> PG-IN-MOB
  "MASUK MOTOR",  // Indeks 1: Gate 2 -> PG-IN-MOT
  "KELUAR MOBIL", // Indeks 2: Gate 3 -> PG-OUT-MOB
  "KELUAR MOTOR"  // Indeks 3: Gate 4 -> PG-OUT-MOT
};

// Deklarasi array objek servos bertipe Servo[4] untuk mengendalikan 4 motor servo palang gerbang
Servo servos[4];
// Deklarasi array gerbangTerbuka bertipe bool[4] dengan inisialisasi false untuk status buka/tutup tiap palang
bool gerbangTerbuka[4]            = {false, false, false, false};
// Deklarasi array servoMenungguResetOled bertipe bool[4] untuk menandai reset OLED saat palang selesai menutup penuh
bool servoMenungguResetOled[4]    = {false, false, false, false};
// Deklarasi array sudutSekarang bertipe int[4] untuk menyimpan posisi sudut aktual servo saat ini
int sudutSekarang[4]              = {180, 180, 0, 0};
// Deklarasi array sudutTarget bertipe int[4] untuk menyimpan posisi sudut target yang dituju servo
int sudutTarget[4]                = {180, 180, 0, 0};
// Deklarasi variabel waktuGerakServo bertipe unsigned long dengan inisialisasi 0 untuk timestamp gerak servo terakhir
unsigned long waktuGerakServo     = 0;
// Deklarasi array waktuTutupOtomatis bertipe unsigned long[4] untuk jadwal penutupan otomatis (auto-close) tiap gerbang
unsigned long waktuTutupOtomatis[4] = {0, 0, 0, 0};

// Deklarasi array statusBtn bertipe bool[4] untuk menyimpan status tombol yang sudah stabil setelah debounce
bool statusBtn[4]                 = {false, false, false, false};
// Deklarasi array lastRawBtn bertipe bool[4] dengan inisialisasi HIGH untuk menyimpan bacaan mentah tombol sebelumnya
bool lastRawBtn[4]                = {HIGH, HIGH, HIGH, HIGH};
// Deklarasi array lastDebounceMs bertipe unsigned long[4] untuk menyimpan waktu perubahan bacaan tombol terakhir
unsigned long lastDebounceMs[4]   = {0, 0, 0, 0};
// Deklarasi array lastBtnEventMs bertipe unsigned long[4] untuk mencegah pengiriman event BTN_PRESS berulang (double-trigger)
unsigned long lastBtnEventMs[4]   = {0, 0, 0, 0};
// Deklarasi array waktuMulaiTekan bertipe unsigned long[4] untuk mencatat awal penekanan tombol (deteksi tahan lama)
unsigned long waktuMulaiTekan[4]  = {0, 0, 0, 0};
// Deklarasi array overrideTerkirim bertipe bool[4] agar aksi override darurat hanya dieksekusi satu kali per penekanan
bool overrideTerkirim[4]          = {false, false, false, false};
// Deklarasi konstanta DEBOUNCE_DELAY sebesar 50 ms sebagai batas waktu penyaringan getaran tombol
const unsigned long DEBOUNCE_DELAY = 50;
// Deklarasi konstanta COOLDOWN_BTN_MQTT_MS sebesar 1500 ms (1,5 detik) sebagai jeda minimal antar trigger ALPR per gerbang
const unsigned long COOLDOWN_BTN_MQTT_MS = 1500;
// Deklarasi konstanta LONG_PRESS_OVERRIDE_MS sebesar 3000 ms (3 detik) untuk memicu override palang manual darurat
const unsigned long LONG_PRESS_OVERRIDE_MS = 3000;

// =========================================================================
// 4. MULTIPLEXER I2C TCA9548A (0x70) + 4 LAYAR OLED SSD1306 (0x3C)
// =========================================================================
#define I2C_SDA_PIN    23   // Definisi pin SDA I2C pada GPIO 23 ESP32 menuju TCA9548A
#define I2C_SCL_PIN    22   // Definisi pin SCL I2C pada GPIO 22 ESP32 menuju TCA9548A
#define TCA9548A_ADDR  0x70 // Definisi alamat I2C Multiplexer TCA9548A (0x70)
#define OLED_ADDR      0x3C // Definisi alamat I2C layar OLED SSD1306 (0x3C)
#define SCREEN_WIDTH   128  // Definisi lebar layar OLED sebesar 128 piksel
#define SCREEN_HEIGHT  64   // Definisi tinggi layar OLED sebesar 64 piksel

// Deklarasi objek oled dari kelas Adafruit_SSD1306 untuk mengontrol ke-4 layar OLED secara bergantian via multiplexer
Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
// Deklarasi array oledSiap bertipe bool[4] untuk menandai apakah inisialisasi masing-masing OLED berhasil
bool oledSiap[4]           = {false, false, false, false};
// Deklarasi array oledPerluUpdate bertipe bool[4] dengan inisialisasi true agar tiap OLED digambar saat perubahan terjadi
bool oledPerluUpdate[4]    = {true, true, true, true};
// Deklarasi array oledPakaiKustom bertipe bool[4] untuk menandai apakah OLED menampilkan pesan kustom dari MQTT
bool oledPakaiKustom[4]    = {false, false, false, false};
// Deklarasi array oledModeQr bertipe bool[4] untuk menandai apakah OLED sedang dalam mode tampilan QR Code QRIS
bool oledModeQr[4]         = {false, false, false, false};
// Deklarasi array oledQrSize bertipe int[4] untuk menyimpan ukuran sisi matriks QR Code (misal 25 atau 29 modul)
int  oledQrSize[4]         = {0, 0, 0, 0};
// Deklarasi array oledQrHex bertipe String[4] untuk menyimpan string heksadesimal bit-packed matriks QR Code dari backend
String oledQrHex[4]        = {"", "", "", ""};
// Deklarasi array oledLine1 bertipe String[4] untuk menyimpan teks baris 1 dinamis pada tiap OLED
String oledLine1[4]        = {"", "", "", ""};
// Deklarasi array oledLine2 bertipe String[4] untuk menyimpan teks baris 2 dinamis pada tiap OLED
String oledLine2[4]        = {"", "", "", ""};
// Deklarasi array oledLine3 bertipe String[4] untuk menyimpan teks baris 3 dinamis pada tiap OLED
String oledLine3[4]        = {"", "", "", ""};

// =========================================================================
// 5. 2x IC SHIFT REGISTER SN74HC595N (SERI) UNTUK 12 LED MKH
// =========================================================================

// Deklarasi konstanta PIN_SR_DATA bertipe int sebesar 15 untuk pin DS (Pin 14 IC #1)
const int PIN_SR_DATA  = 15;
// Deklarasi konstanta PIN_SR_CLOCK bertipe int sebesar 17 (TX2) untuk pin SHCP (Pin 11 IC #1 & IC #2)
const int PIN_SR_CLOCK = 17;
// Deklarasi konstanta PIN_SR_LATCH bertipe int sebesar 12 untuk pin STCP (Pin 12 IC #1 & IC #2, cabut saat upload)
const int PIN_SR_LATCH = 12;

// Deklarasi konstanta array pemetaan bit output (0..7 = IC #1 Q0..Q7, 8..11 = IC #2 Q0..Q3) untuk 12 LED MKH
const uint8_t BIT_MERAH[4]  = {9,  6, 3, 0}; // Posisi bit LED Merah untuk Slot 1 sampai 4
const uint8_t BIT_KUNING[4] = {10, 7, 4, 1}; // Posisi bit LED Kuning untuk Slot 1 sampai 4
const uint8_t BIT_HIJAU[4]  = {11, 8, 5, 2}; // Posisi bit LED Hijau untuk Slot 1 sampai 4

// Deklarasi array statusMkhSlot bertipe String[4] dengan inisialisasi "OFF" (semua slot awal berstatus KOSONG)
String statusMkhSlot[4] = {"OFF", "OFF", "OFF", "OFF"};
// Deklarasi variabel jumlahSlotKosong bertipe int dengan inisialisasi 4 untuk menghitung jumlah slot kosong diorama
int jumlahSlotKosong = 4;

// Deklarasi variabel waktuKedipMerah bertipe unsigned long dengan inisialisasi 0 untuk interval kedipan LED merah anomali
unsigned long waktuKedipMerah = 0;
// Deklarasi variabel stateKedipMerah bertipe bool dengan inisialisasi false sebagai status nyala/mati kedip merah
bool stateKedipMerah = false;
// Deklarasi variabel lastShiftMask bertipe uint16_t dengan inisialisasi 0xFFFF sebagai cache bitmask shift register terakhir
uint16_t lastShiftMask = 0xFFFF;

// Deklarasi variabel waktuSebelumnyaMqtt bertipe unsigned long dengan inisialisasi 0 untuk timestamp publish telemetri terakhir
unsigned long waktuSebelumnyaMqtt = 0;
// Deklarasi konstanta INTERVAL_MQTT bertipe unsigned long sebesar 500 ms sebagai interval pengiriman telemetri MQTT
const unsigned long INTERVAL_MQTT = 500;
// Deklarasi variabel waktuCekKoneksi bertipe unsigned long dengan inisialisasi 0 untuk interval pemeriksaan koneksi Wi-Fi/MQTT
unsigned long waktuCekKoneksi = 0;
// Deklarasi variabel wifiSudahTersambung bertipe bool dengan inisialisasi false untuk status keterhubungan Wi-Fi
bool wifiSudahTersambung = false;
// Deklarasi variabel mqttSebelumnyaTersambung bertipe bool dengan inisialisasi false untuk mendeteksi perubahan status MQTT
bool mqttSebelumnyaTersambung = false;

// =========================================================================
// FUNGSI HELPER PARSING JSON RINGAN (TAHAN SPASI SETELAH TITIK DUA)
// =========================================================================

// Method ekstrakJsonString(const String&, const String&) untuk mengambil nilai string berdasarkan key pada payload JSON
String ekstrakJsonString(const String& json, const String& key) {
  // Deklarasi variabel pola bertipe String untuk membentuk pola pencarian kunci JSON dengan tanda kutip ganda
  String pola = "\"" + key + "\"";
  // Deklarasi variabel idxKey bertipe int untuk menyimpan posisi indeks ditemukannya pola kunci pada string json
  int idxKey = json.indexOf(pola);
  // Jika idxKey bernilai < 0 (kunci tidak ditemukan), maka kembalikan string kosong
  if (idxKey < 0) return "";

  // Deklarasi variabel idxColon bertipe int untuk mencari posisi karakter titik dua ':' setelah kunci
  int idxColon = json.indexOf(':', idxKey + pola.length());
  // Jika idxColon bernilai < 0 (titik dua tidak ditemukan), maka kembalikan string kosong
  if (idxColon < 0) return "";

  // Deklarasi variabel pos bertipe int dimulai satu karakter setelah tanda titik dua
  int pos = idxColon + 1;
  // Selama pos < panjang json dan karakter pada indeks pos berupa spasi atau tab, lakukan increment sebesar 1
  while (pos < (int)json.length() && (json.charAt(pos) == ' ' || json.charAt(pos) == '\t')) {
    pos++; // Geser posisi ke karakter berikutnya
  }
  // Jika pos sudah mencapai akhir string atau karakter pada indeks pos bukan tanda kutip '"', kembalikan string kosong
  if (pos >= (int)json.length() || json.charAt(pos) != '"') return "";

  // Deklarasi variabel q1 bertipe int untuk menyimpan indeks tanda kutip pembuka nilai string
  int q1 = pos;
  // Deklarasi variabel q2 bertipe int untuk mencari indeks tanda kutip penutup nilai string
  int q2 = json.indexOf('"', q1 + 1);
  // Jika q2 <= q1 (tanda kutip penutup tidak valid), maka kembalikan string kosong
  if (q2 <= q1) return "";

  // Kembalikan potongan substring di antara tanda kutip pembuka q1 dan penutup q2
  return json.substring(q1 + 1, q2);
}

// Method ekstrakJsonInt(const String&, const String&, int) untuk mengambil nilai bilangan bulat dari payload JSON
int ekstrakJsonInt(const String& json, const String& key, int nilaiDefault) {
  // Deklarasi variabel pola bertipe String untuk membentuk pola pencarian kunci JSON
  String pola = "\"" + key + "\"";
  // Deklarasi variabel idxKey bertipe int untuk menyimpan posisi indeks kunci pada string json
  int idxKey = json.indexOf(pola);
  // Jika idxKey < 0 (kunci tidak ditemukan), maka kembalikan nilaiDefault
  if (idxKey < 0) return nilaiDefault;

  // Deklarasi variabel idxColon bertipe int untuk mencari posisi karakter titik dua ':' setelah kunci
  int idxColon = json.indexOf(':', idxKey + pola.length());
  // Jika idxColon < 0, maka kembalikan nilaiDefault
  if (idxColon < 0) return nilaiDefault;

  // Deklarasi variabel pos bertipe int dimulai satu indeks setelah titik dua
  int pos = idxColon + 1;
  // Selama pos < panjang json dan karakter pada indeks pos berupa spasi atau tab, lakukan increment sebesar 1
  while (pos < (int)json.length() && (json.charAt(pos) == ' ' || json.charAt(pos) == '\t')) {
    pos++; // Lewati karakter spasi atau tab
  }
  // Jika pos sudah melampaui panjang json, maka kembalikan nilaiDefault
  if (pos >= (int)json.length()) return nilaiDefault;

  // Deklarasi variabel c bertipe char untuk mengambil karakter pertama dari nilai angka
  char c = json.charAt(pos);
  // Jika c bukan tanda minus '-' dan bukan digit angka '0' sampai '9', maka kembalikan nilaiDefault
  if (c != '-' && (c < '0' || c > '9')) return nilaiDefault;

  // Konversi potongan substring mulai dari indeks pos menjadi tipe int lalu kembalikan nilainya
  return json.substring(pos).toInt();
}

// Method punyaJsonKey(const String&, const String&) untuk memeriksa apakah suatu kunci terdapat di dalam string JSON
bool punyaJsonKey(const String& json, const String& key) {
  // Kembalikan nilai true jika pola "key" ditemukan (indeks >= 0), dan false jika tidak ditemukan
  return json.indexOf("\"" + key + "\"") >= 0;
}

// =========================================================================
// FUNGSI MULTIPLEXER TCA9548A & TAMPILAN 4 OLED DINAMIS
// =========================================================================

// Method pilihKanalOLED(uint8_t) untuk mengaktifkan salah satu kanal I2C (0..7) pada multiplexer TCA9548A
void pilihKanalOLED(uint8_t kanal) {
  // Jika nomor kanal > 7 (di luar batas kanal TCA9548A), hentikan eksekusi method
  if (kanal > 7) return;
  // Memulai transmisi I2C ke alamat multiplexer TCA9548A (0x70)
  Wire.beginTransmission(TCA9548A_ADDR);
  // Mengirim bitmask (1 digeser ke kiri sebanyak nilai kanal) untuk memilih jalur kanal OLED aktif
  Wire.write(1 << kanal);
  // Mengakhiri transmisi I2C
  Wire.endTransmission();
}

// Method hexNibble(char) untuk mengonversi satu karakter heksadesimal ('0'-'9', 'A'-'F', 'a'-'f') menjadi nilai 4-bit (0..15)
uint8_t hexNibble(char c) {
  // Jika karakter c berada di rentang '0' sampai '9', kembalikan selisih kode ASCII-nya terhadap '0'
  if (c >= '0' && c <= '9') return (uint8_t)(c - '0');
  // Jika karakter c berada di rentang huruf kapital 'A' sampai 'F', kembalikan nilai 10 sampai 15
  if (c >= 'A' && c <= 'F') return (uint8_t)(c - 'A' + 10);
  // Jika karakter c berada di rentang huruf kecil 'a' sampai 'f', kembalikan nilai 10 sampai 15
  if (c >= 'a' && c <= 'f') return (uint8_t)(c - 'a' + 10);
  // Jika karakter bukan heksadesimal yang valid, kembalikan 0
  return 0;
}

// Method setPesanOled(int, const String&, const String&, const String&) untuk mengatur pesan teks 3 baris pada OLED gerbang tertentu
void setPesanOled(int idx, const String& l1, const String& l2, const String& l3) {
  // Jika indeks gerbang idx berada di luar rentang 0 sampai 3, hentikan eksekusi method
  if (idx < 0 || idx > 3) return;

  // Reset status mode QRIS setiap kali pesan teks biasa dikirim ke layar OLED
  oledModeQr[idx] = false; // Matikan flag mode tampilan QR
  oledQrSize[idx] = 0;     // Reset ukuran matriks QR menjadi 0
  oledQrHex[idx]  = "";    // Kosongkan string heksadesimal data QR

  // Jika seluruh parameter l1, l2, dan l3 kosong, maka kembalikan layar ke tampilan default status palang:
  if (l1.length() == 0 && l2.length() == 0 && l3.length() == 0) {
    oledPakaiKustom[idx] = false; // Nonaktifkan mode tampilan teks kustom
    oledLine1[idx] = "";          // Kosongkan baris 1
    oledLine2[idx] = "";          // Kosongkan baris 2
    oledLine3[idx] = "";          // Kosongkan baris 3
  } else { // Jika tidak (terdapat teks yang dikirim), maka:
    oledPakaiKustom[idx] = true;  // Aktifkan mode tampilan teks kustom
    oledLine1[idx] = l1;          // Simpan teks baris 1
    oledLine2[idx] = l2;          // Simpan teks baris 2
    oledLine3[idx] = l3;          // Simpan teks baris 3
  }
  // Tandai flag oledPerluUpdate[idx] = true agar layar digambar ulang pada iterasi loop berikutnya
  oledPerluUpdate[idx] = true;
}

// Method setQrOled(int, int, const String&, const String&, const String&, const String&) untuk mengatur tampilan QR Code QRIS pada OLED gerbang keluar
void setQrOled(int idx, int qrSize, const String& qrHex, const String& l1, const String& l2, const String& l3) {
  // Jika indeks gerbang idx di luar rentang 0 sampai 3, hentikan eksekusi method
  if (idx < 0 || idx > 3) return;
  // Jika ukuran qrSize tidak valid (< 21 atau > 58) atau string qrHex kosong, maka:
  if (qrSize < 21 || qrSize > 58 || qrHex.length() == 0) {
    // Panggil method setPesanOled sebagai fallback untuk menampilkan teks l1, l2, l3 saja
    setPesanOled(idx, l1, l2, l3);
    return; // Keluar dari method
  }

  // Simpan seluruh konfigurasi QR Code dan informasi teks transaksi ke array OLED indeks idx
  oledModeQr[idx]      = true;  // Aktifkan mode penggambaran bitmap QR Code
  oledPakaiKustom[idx] = true;  // Tandai layar memakai tampilan kustom
  oledQrSize[idx]      = qrSize; // Simpan dimensi matriks QR (baris x kolom)
  oledQrHex[idx]       = qrHex;  // Simpan payload heksadesimal bit-packed QR
  oledLine1[idx]       = l1;     // Simpan teks baris 1 (plat nomor)
  oledLine2[idx]       = l2;     // Simpan teks baris 2 (nominal tarif)
  oledLine3[idx]       = l3;     // Simpan teks baris 3 (instruksi scan)
  oledPerluUpdate[idx] = true;   // Jadwalkan penggambaran ulang layar OLED
}

// Method setOledTampilanAwal(int) untuk mengembalikan layar OLED ke pesan standby awal setelah palang selesai menutup
void setOledTampilanAwal(int idx) {
  // Jika indeks idx berada di luar rentang 0 sampai 3, hentikan eksekusi method
  if (idx < 0 || idx > 3) return;
  // Jika idx bernilai 2 atau 3 (Gerbang Keluar Mobil / Motor), maka:
  if (idx == 2 || idx == 3) {
    // Panggil method setPesanOled dengan ucapan perpisahan gerbang keluar
    setPesanOled(idx, "Sampai Jumpa", "Hati-hati dijalan", "SPCT AIoT");
  } else { // Jika tidak (idx 0 atau 1 / Gerbang Masuk Mobil / Motor), maka:
    // Panggil method setPesanOled dengan ucapan selamat datang gerbang masuk
    setPesanOled(idx, "Selamat Datang", "SPCT AIoT", "SIAP DIGUNAKAN");
  }
}

// Method renderOledGerbang(int) untuk menggambar tampilan teks status atau QR Code QRIS pada salah satu layar OLED SSD1306
void renderOledGerbang(int idx) {
  // Jika indeks idx tidak valid atau layar OLED pada kanal idx belum siap, hentikan eksekusi method
  if (idx < 0 || idx > 3 || !oledSiap[idx]) return;

  // Panggil method pilihKanalOLED untuk mengarahkan jalur I2C ke layar OLED indeks idx
  pilihKanalOLED(idx);
  // Deklarasi variabel terbuka bertipe bool untuk membaca status gerbang terbuka/tertutup saat ini
  bool terbuka = gerbangTerbuka[idx];

  // Bersihkan buffer gambar layar OLED dan atur warna piksel aktif menjadi putih
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);

  // Jika mode QRIS aktif serta ukuran dan data heksadesimal QR tersedia, maka gambar tampilan QR Code:
  if (oledModeQr[idx] && oledQrSize[idx] > 0 && oledQrHex[idx].length() > 0) {
    // Deklarasi variabel qrSize bertipe int untuk menyimpan ukuran sisi matriks QR
    int qrSize = oledQrSize[idx];
    // Menentukan skala piksel per modul: 2x2 piksel jika qrSize <= 29 agar mudah dipindai kamera HP, selain itu 1x1 piksel
    int scale = (qrSize <= 29) ? 2 : 1;
    // Menghitung total ukuran sisi area QR dalam piksel
    int qrPx = qrSize * scale;
    // Menghitung ketebalan margin putih (quiet zone) agar muat dalam tinggi layar 64 piksel
    int quiet = (qrPx + 6 <= SCREEN_HEIGHT) ? 3 : ((qrPx + 4 <= SCREEN_HEIGHT) ? 2 : 1);
    // Menghitung ukuran kotak latar putih QR secara keseluruhan tanpa melebihi SCREEN_HEIGHT
    int boxSize = min(SCREEN_HEIGHT, qrPx + (quiet * 2));
    // Menentukan koordinat X awal kotak QR di sisi paling kiri layar (0)
    int boxX = 0;
    // Menentukan koordinat Y agar kotak QR berada tepat di tengah secara vertikal
    int boxY = max(0, (SCREEN_HEIGHT - boxSize) / 2);

    // Menggambar kotak persegi berlatar putih sebagai quiet zone berkontras tinggi untuk kamera pemindai QR
    oled.fillRect(boxX, boxY, boxSize, boxSize, SSD1306_WHITE);

    // Deklarasi referensi hex dan variabel hexLen untuk membaca data bit-packed heksadesimal matriks QR
    const String& hex = oledQrHex[idx];
    int hexLen = hex.length();
    // Selama y < qrSize (baris matriks QR), lakukan increment sebesar 1 dan jalankan:
    for (int y = 0; y < qrSize; y++) {
      // Selama x < qrSize (kolom matriks QR), lakukan increment sebesar 1 dan jalankan:
      for (int x = 0; x < qrSize; x++) {
        // Menghitung indeks bit ke-n secara berurutan per baris (row-major)
        int bitIdx = (y * qrSize) + x;
        // Menentukan indeks byte dengan menggeser bitIdx ke kanan 3 bit (dibagi 8)
        int byteIdx = bitIdx >> 3;
        // Menentukan posisi karakter heksadesimal (1 byte diwakili 2 karakter hex)
        int hexPos = byteIdx << 1;
        // Jika hexPos + 1 >= hexLen (data hex habis), lewati ke iterasi berikutnya
        if (hexPos + 1 >= hexLen) continue;
        // Menggabungkan 2 karakter heksadesimal menjadi 1 byte penuh melalui method hexNibble()
        uint8_t b = (hexNibble(hex.charAt(hexPos)) << 4) | hexNibble(hex.charAt(hexPos + 1));
        // Menentukan posisi bit yang dibaca dari MSB (bit ke-7) ke LSB (bit ke-0)
        int bitPos = 7 - (bitIdx & 7);
        // Jika bit modul QR bernilai 1 (modul gelap), maka gambar kotak hitam berukuran scale x scale:
        if ((b >> bitPos) & 1) {
          oled.fillRect(boxX + quiet + (x * scale), boxY + quiet + (y * scale), scale, scale, SSD1306_BLACK);
        }
      }
    }

    // Deklarasi variabel infoX bertipe int sebagai titik mulai panel teks transaksi di sisi kanan kotak QR
    int infoX = boxX + boxSize + 4;
    // Jika masih tersedia ruang horizontal (infoX < 120), maka tampilkan detail transaksi di sisi kanan:
    if (infoX < 120) {
      // Menghitung jumlah maksimal karakter per baris berdasarkan lebar font 6 piksel
      int maxChars = max(1, (SCREEN_WIDTH - infoX) / 6);
      oled.setTextSize(1);             // Atur ukuran teks menjadi 1 (kecil)
      oled.setCursor(infoX, 1);        // Posisikan kursor di header kanan atas
      oled.print("QRIS");              // Cetak judul "QRIS"
      oled.setCursor(121, 1);          // Posisikan kursor di sudut kanan atas
      oled.print(mqtt.connected() ? "M" : "X"); // Cetak indikator MQTT: "M" jika terhubung, "X" jika terputus
      oled.drawLine(infoX, 11, 127, 11, SSD1306_WHITE); // Gambar garis pemisah horizontal header

      // Cetak Baris 1: Nomor plat kendaraan (dipotong maksimal sepanjang maxChars)
      oled.setCursor(infoX, 16);
      oled.print(oledLine1[idx].substring(0, maxChars));

      // Cetak Baris 2: Nominal tarif parkir
      oled.setCursor(infoX, 32);
      oled.print(oledLine2[idx].substring(0, maxChars));

      // Cetak Baris 3: Instruksi singkat pemindaian QRIS
      oled.setCursor(infoX, 48);
      oled.print(oledLine3[idx].substring(0, maxChars));
    }

    // Kirim seluruh buffer gambar ke layar fisik OLED lalu keluar dari method
    oled.display();
    return;
  }

  // Menggambar header baris atas: nama gerbang di kiri dan status koneksi MQTT ("M"/"X") di kanan
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print(NAMA_GERBANG[idx]);
  oled.setCursor(116, 0);
  oled.print(mqtt.connected() ? "M" : "X");
  oled.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  // Jika flag oledPakaiKustom[idx] bernilai true (ada pesan dinamis aktif), maka:
  if (oledPakaiKustom[idx]) {
    // Jika panjang teks oledLine1 <= 10 karakter, gunakan font besar (ukuran 2), jika lebih gunakan font kecil (ukuran 1)
    if (oledLine1[idx].length() <= 10) {
      oled.setTextSize(2);
      oled.setCursor(0, 16);
      oled.println(oledLine1[idx]);
    } else {
      oled.setTextSize(1);
      oled.setCursor(0, 18);
      oled.println(oledLine1[idx]);
    }

    // Cetak Baris 2: informasi slot tujuan, nominal tarif, atau kapasitas parkir
    oled.setTextSize(1);
    oled.setCursor(0, 38);
    oled.println(oledLine2[idx]);

    // Cetak Baris 3: instruksi tambahan atau status gerbang
    oled.setCursor(0, 52);
    oled.println(oledLine3[idx]);
  } else { // Jika tidak (tidak ada pesan kustom), tampilkan layar status bawaan palang & kapasitas slot:
    oled.setTextSize(2);
    oled.setCursor(0, 18);
    oled.println(terbuka ? "TERBUKA" : "TERTUTUP"); // Cetak status palang terbuka/tertutup

    oled.setTextSize(1);
    oled.setCursor(0, 42);
    oled.print("Slot Kosong: ");
    oled.print(jumlahSlotKosong); // Cetak jumlah slot kosong saat ini
    oled.println(" / 4");

    oled.setCursor(0, 54);
    oled.print("Sudut Servo: ");
    oled.print(sudutTarget[idx]); // Cetak sudut target servo gerbang saat ini
    oled.print(" deg");
  }

  // Tampilkan isi buffer ke layar fisik OLED SSD1306
  oled.display();
}

// =========================================================================
// FUNGSI 2x IC SN74HC595N (12 LED MKH) — SESUAI KONVENSI TIM SPCT AIOT
// =========================================================================

// Method kirimKe74HC595(uint16_t) untuk menggeser data bitmask 16-bit ke 2 buah IC Shift Register SN74HC595N seri
void kirimKe74HC595(uint16_t mask16) {
  // Jika nilai bitmask mask16 sama dengan lastShiftMask (tidak ada perubahan LED), hentikan eksekusi method
  if (mask16 == lastShiftMask) return;
  // Perbarui nilai cache lastShiftMask dengan bitmask terbaru
  lastShiftMask = mask16;

  // Turunkan pin LATCH ke LOW sebelum mulai menggeser bit data ke register
  digitalWrite(PIN_SR_LATCH, LOW);
  // Geser 8 bit tinggi (byte kedua) untuk IC #2 (output Q0..Q3) dengan urutan MSB pertama
  shiftOut(PIN_SR_DATA, PIN_SR_CLOCK, MSBFIRST, (mask16 >> 8) & 0xFF);
  // Geser 8 bit rendah (byte pertama) untuk IC #1 (output Q0..Q7) dengan urutan MSB pertama
  shiftOut(PIN_SR_DATA, PIN_SR_CLOCK, MSBFIRST, mask16 & 0xFF);
  // Naikkan pin LATCH ke HIGH untuk mengunci dan menyalakan keluaran 12 LED secara serentak
  digitalWrite(PIN_SR_LATCH, HIGH);
}

// Method updateOutputMkhDariDashboard() untuk memetakan status warna 4 slot ke bitmask 12 LED MKH
void updateOutputMkhDariDashboard() {
  // Deklarasi variabel sekarang bertipe unsigned long untuk menyimpan waktu berjalan sistem saat ini (ms)
  unsigned long sekarang = millis();
  // Jika selisih waktu sejak kedipan terakhir >= 200 ms, balikkan state kedip merah untuk indikator anomali:
  if (sekarang - waktuKedipMerah >= 200) {
    waktuKedipMerah = sekarang;       // Perbarui timestamp kedip merah
    stateKedipMerah = !stateKedipMerah; // Balikkan status nyala/mati LED merah berkedip
  }

  // Deklarasi variabel mask bertipe uint16_t dengan inisialisasi 0 untuk menampung gabungan bit 12 LED
  uint16_t mask = 0;
  // Deklarasi variabel hitungKosong bertipe int dengan inisialisasi 0 untuk menghitung jumlah slot berstatus OFF
  int hitungKosong = 0;

  // Selama slot < 4 (4 slot diorama), lakukan increment sebesar 1 dan jalankan:
  for (int slot = 0; slot < 4; slot++) {
    // Ambil nomor posisi bit LED Merah, Kuning, dan Hijau milik slot ke-i dari array pemetaan
    uint8_t bitMerah  = BIT_MERAH[slot];
    uint8_t bitKuning = BIT_KUNING[slot];
    uint8_t bitHijau  = BIT_HIJAU[slot];

    // Jika status LED slot adalah "ALL_HIGH", nyalakan ketiga LED (Merah, Kuning, Hijau) sekaligus:
    if (statusMkhSlot[slot] == "ALL_HIGH") {
      mask |= (1 << bitMerah) | (1 << bitKuning) | (1 << bitHijau);
    } else if (statusMkhSlot[slot] == "MERAH") { // Selain itu jika "MERAH", nyalakan bit LED Merah:
      mask |= (1 << bitMerah);
    } else if (statusMkhSlot[slot] == "MERAH_KEDIP") { // Selain itu jika "MERAH_KEDIP" (anomali), nyalakan LED Merah saat stateKedipMerah true:
      if (stateKedipMerah) mask |= (1 << bitMerah);
    } else if (statusMkhSlot[slot] == "HIJAU") { // Selain itu jika "HIJAU" (terisi valid), nyalakan bit LED Hijau:
      mask |= (1 << bitHijau);
    } else if (statusMkhSlot[slot] == "KUNING") { // Selain itu jika "KUNING" (dipesan), nyalakan bit LED Kuning:
      mask |= (1 << bitKuning);
    } else { // Jika tidak ("OFF" atau status tidak dikenali), seluruh LED slot mati (slot kosong):
      hitungKosong++; // Tambah penghitung slot kosong sebesar 1
    }
  }

  // Jika jumlah slot kosong berubah dibandingkan nilai jumlahSlotKosong sebelumnya, maka:
  if (hitungKosong != jumlahSlotKosong) {
    jumlahSlotKosong = hitungKosong; // Perbarui nilai jumlahSlotKosong
    // Selama i < 4, lakukan increment sebesar 1 dan jadwalkan update OLED yang memakai tampilan default:
    for (int i = 0; i < 4; i++) {
      if (!oledPakaiKustom[i]) oledPerluUpdate[i] = true;
    }
  }

  // Panggil method kirimKe74HC595 dengan argumen mask untuk memperbarui fisik 12 LED MKH
  kirimKe74HC595(mask);
}

// =========================================================================
// FUNGSI KONTROL 4 SERVO 180° (SUDUT FIKS + AUTO-CLOSE) & 4 PUSH BUTTON
// =========================================================================

// Method setStatusGerbang(int, bool, unsigned long) untuk membuka atau menutup palang servo dengan opsi auto-close non-blocking
void setStatusGerbang(int idx, bool buka, unsigned long autoCloseMs = 0) {
  // Jika indeks gerbang idx berada di luar rentang 0 sampai 3, hentikan eksekusi method
  if (idx < 0 || idx > 3) return;

  // Deklarasi variabel targetBaru bertipe int dengan membatasi sudut servo secara aman di rentang 0 sampai 180 derajat
  int targetBaru = constrain(buka ? SUDUT_NAIK[idx] : SUDUT_TURUN[idx], 0, 180);
  // Simpan status gerbang sebelumnya untuk mendeteksi transisi dari terbuka menjadi tertutup
  bool sebelumnyaTerbuka = gerbangTerbuka[idx];

  // Jika perintah membuka palang dan durasi autoCloseMs > 0, jadwalkan waktu tutup otomatis:
  if (buka && autoCloseMs > 0) {
    waktuTutupOtomatis[idx] = millis() + autoCloseMs; // Hitung timestamp tutup otomatis
    servoMenungguResetOled[idx] = false;              // Batalkan pending reset OLED
  } else if (buka) { // Selain itu jika membuka tanpa auto-close:
    servoMenungguResetOled[idx] = false;              // Batalkan pending reset OLED
  } else { // Jika tidak (perintah menutup palang):
    waktuTutupOtomatis[idx] = 0;                      // Kosongkan jadwal auto-close
    // Jika sebelumnya palang memang sedang terbuka, tandai agar OLED di-reset setelah palang selesai menutup penuh
    if (sebelumnyaTerbuka) {
      servoMenungguResetOled[idx] = true;
    }
  }

  // Jika status buka/tutup dan sudut target sudah sama dengan kondisi saat ini, hentikan eksekusi method
  if (gerbangTerbuka[idx] == buka && sudutTarget[idx] == targetBaru) return;

  // Perbarui status gerbang, sudut target, dan tandai layar OLED perlu digambar ulang
  gerbangTerbuka[idx]  = buka;
  sudutTarget[idx]     = targetBaru;
  oledPerluUpdate[idx] = true;

  // Dorong langkah gerak pertama seketika agar respon servo terasa instan saat perintah diterima
  if (sudutSekarang[idx] < sudutTarget[idx]) { // Jika sudut sekarang lebih kecil dari sudut target, naikkan sebesar LANGKAH_DERAJAT:
    sudutSekarang[idx] = min(sudutSekarang[idx] + LANGKAH_DERAJAT, sudutTarget[idx]);
    servos[idx].write(sudutSekarang[idx]); // Kirim sudut baru ke motor servo
  } else if (sudutSekarang[idx] > sudutTarget[idx]) { // Selain itu jika sudut sekarang lebih besar, turunkan sebesar LANGKAH_DERAJAT:
    sudutSekarang[idx] = max(sudutSekarang[idx] - LANGKAH_DERAJAT, sudutTarget[idx]);
    servos[idx].write(sudutSekarang[idx]); // Kirim sudut baru ke motor servo
  }
}

// Method publikasikanEventGerbangTertutup(int) untuk mengirim event GATE_CLOSED ke backend saat palang tertutup penuh
void publikasikanEventGerbangTertutup(int gateIndex1Based) {
  // Deklarasi array karakter eventJson berukuran 96 byte untuk menampung payload JSON
  char eventJson[96];
  // Format string JSON event GATE_CLOSED dengan nomor gerbang 1 sampai 4
  snprintf(eventJson, sizeof(eventJson), "{\"event\":\"GATE_CLOSED\",\"gate\":%d}", gateIndex1Based);
  // Publikasikan payload JSON ke topik event MQTT
  mqtt.publish(topicEvent.c_str(), eventJson);
  // Cetak log publikasi event ke Serial Monitor
  Serial.printf("[MQTT EVENT] Publish %s -> %s\n", topicEvent.c_str(), eventJson);
}

// Method updateAutoCloseServo() untuk memeriksa dan menutup palang secara otomatis jika waktu buka telah habis
void updateAutoCloseServo() {
  // Deklarasi variabel sekarang bertipe unsigned long untuk mengambil waktu berjalan sistem saat ini
  unsigned long sekarang = millis();
  // Selama i < 4 (memeriksa 4 gerbang), lakukan increment sebesar 1 dan jalankan:
  for (int i = 0; i < 4; i++) {
    // Jika gerbang ke-i terbuka, memiliki jadwal auto-close aktif, dan waktu sekarang sudah melewati batas jadwal, maka:
    if (gerbangTerbuka[i] && waktuTutupOtomatis[i] > 0 && (long)(sekarang - waktuTutupOtomatis[i]) >= 0) {
      Serial.printf("[SERVO AUTO-CLOSE] Menutup %s otomatis.\n", NAMA_GERBANG[i]); // Cetak log penutupan otomatis
      setStatusGerbang(i, false, 0); // Panggil method setStatusGerbang untuk menutup palang ke-i
    }
  }
}

// Method updateGerakServo() untuk menggerakkan ke-4 servo secara bertahap dan halus tanpa memblokir loop utama
void updateGerakServo() {
  // Deklarasi variabel sekarang bertipe unsigned long untuk membaca waktu millis() saat ini
  unsigned long sekarang = millis();
  // Jika selisih waktu sejak langkah gerak terakhir belum mencapai INTERVAL_GERAK_SERVO_MS, hentikan eksekusi method
  if (sekarang - waktuGerakServo < INTERVAL_GERAK_SERVO_MS) return;
  // Perbarui waktuGerakServo dengan timestamp sekarang
  waktuGerakServo = sekarang;

  // Selama i < 4 (4 motor servo gerbang), lakukan increment sebesar 1 dan jalankan:
  for (int i = 0; i < 4; i++) {
    // Jika sudutSekarang[i] masih lebih kecil daripada sudutTarget[i], tambahkan sebesar LANGKAH_DERAJAT:
    if (sudutSekarang[i] < sudutTarget[i]) {
      sudutSekarang[i] = min(sudutSekarang[i] + LANGKAH_DERAJAT, sudutTarget[i]);
      servos[i].write(sudutSekarang[i]); // Gerakkan servo ke sudut baru
    } else if (sudutSekarang[i] > sudutTarget[i]) { // Selain itu jika sudutSekarang[i] lebih besar, kurangkan sebesar LANGKAH_DERAJAT:
      sudutSekarang[i] = max(sudutSekarang[i] - LANGKAH_DERAJAT, sudutTarget[i]);
      servos[i].write(sudutSekarang[i]); // Gerakkan servo ke sudut baru
    }

    // Jika servo sedang menunggu reset OLED dan palang telah selesai mencapai posisi sudut tertutup penuh, maka:
    if (servoMenungguResetOled[i] && !gerbangTerbuka[i] && sudutSekarang[i] == sudutTarget[i]) {
      servoMenungguResetOled[i] = false; // Matikan flag penunggu reset OLED
      setOledTampilanAwal(i);            // Panggil method setOledTampilanAwal untuk mengembalikan tampilan standby OLED
      // Jika klien MQTT terhubung ke broker, kirim laporan event GATE_CLOSED ke backend
      if (mqtt.connected()) {
        publikasikanEventGerbangTertutup(i + 1);
      }
      // Cetak informasi penutupan penuh gerbang ke Serial Monitor
      Serial.printf("[GATE CLOSED] %s tertutup penuh -> OLED kembali ke tampilan awal.\n", NAMA_GERBANG[i]);
    }
  }
}

// Method publikasikanEventTombol(int) untuk mengirim event BTN_PRESS ke backend saat tombol fisik gerbang ditekan
void publikasikanEventTombol(int gateIndex1Based) {
  // Deklarasi array karakter eventJson berukuran 96 byte untuk menyimpan string JSON event tombol
  char eventJson[96];
  // Format string JSON event BTN_PRESS beserta indeks gerbang (1..4)
  snprintf(eventJson, sizeof(eventJson), "{\"event\":\"BTN_PRESS\",\"gate\":%d}", gateIndex1Based);
  // Publikasikan payload JSON ke topik event MQTT
  mqtt.publish(topicEvent.c_str(), eventJson);
  // Cetak log pengiriman event tombol ke Serial Monitor
  Serial.printf("[MQTT EVENT] Publish %s -> %s\n", topicEvent.c_str(), eventJson);
}

// Method bacaPushButtons() untuk membaca 4 tombol gerbang dengan debounce, mengirim event MQTT, dan mendeteksi long-press darurat
void bacaPushButtons() {
  // Deklarasi variabel sekarang bertipe unsigned long untuk mengambil timestamp millis() saat ini
  unsigned long sekarang = millis();

  // Selama i < 4 (memindai 4 tombol gerbang), lakukan increment sebesar 1 dan jalankan:
  for (int i = 0; i < 4; i++) {
    // Membaca status logika pin tombol ke-i (bernilai LOW saat tombol ditekan karena mode INPUT_PULLUP)
    bool bacaan = digitalRead(PIN_BTN[i]);

    // Jika hasil bacaan berubah dibandingkan iterasi sebelumnya, reset timer debounce:
    if (bacaan != lastRawBtn[i]) {
      lastDebounceMs[i] = sekarang; // Catat waktu perubahan sinyal tombol
      lastRawBtn[i] = bacaan;       // Simpan kondisi mentah tombol terbaru
    }

    // Jika kondisi bacaan sudah stabil minimal selama DEBOUNCE_DELAY (50 ms), maka proses status tombol:
    if ((sekarang - lastDebounceMs[i]) >= DEBOUNCE_DELAY) {
      // Deklarasi variabel ditekanSekarang bertipe bool (true jika pin bernilai LOW)
      bool ditekanSekarang = (bacaan == LOW);

      // Jika tombol baru saja ditekan (transisi dari tidak ditekan menjadi ditekan / falling edge), maka:
      if (ditekanSekarang && !statusBtn[i]) {
        statusBtn[i] = true;          // Tandai tombol sedang ditekan
        waktuMulaiTekan[i] = sekarang; // Catat waktu mulai penekanan untuk deteksi long-press
        overrideTerkirim[i] = false;  // Reset flag override darurat

        // Jika ESP32 terhubung ke broker MQTT (mode terintegrasi), maka:
        if (mqtt.connected()) {
          // Jika jeda sejak penekanan terakhir pada gerbang ini >= COOLDOWN_BTN_MQTT_MS (1,5 detik), maka:
          if (sekarang - lastBtnEventMs[i] >= COOLDOWN_BTN_MQTT_MS) {
            lastBtnEventMs[i] = sekarang; // Perbarui timestamp event terakhir gerbang ini
            // Panggil method publikasikanEventTombol agar backend memicu proses ALPR dan validasi database
            publikasikanEventTombol(i + 1);
            // Tampilkan pesan status pemindaian pada layar OLED gerbang ke-i
            setPesanOled(i, "MEMINDAI...", "PLAT NOMOR", "MOHON TUNGGU");
            // Cetak log pengiriman event tombol ke Serial Monitor
            Serial.printf("[BTN %d - Pin %d] %s -> Event dikirim ke Backend ALPR\n",
                          i + 1, PIN_BTN[i], NAMA_GERBANG[i]);
          } else { // Jika masih dalam masa cooldown, abaikan penekanan ganda tidak sengaja:
            Serial.printf("[BTN %d - Pin %d] Diabaikan (cooldown anti double-trigger aktif)\n",
                          i + 1, PIN_BTN[i]);
          }
        } else { // Jika tidak (broker MQTT offline), jalankan mode fallback lokal untuk pengujian darurat:
          bool bukaBaru = !gerbangTerbuka[i]; // Balikkan status palang saat ini (buka <-> tutup)
          setPesanOled(i, "", "", "");        // Kembalikan OLED ke tampilan status default
          setStatusGerbang(i, bukaBaru, 0);   // Gerakkan servo palang secara lokal tanpa auto-close
          // Cetak log aksi tombol mode offline ke Serial Monitor
          Serial.printf("[BTN %d OFFLINE - Pin %d] %s -> %s (%d deg)\n",
                        i + 1, PIN_BTN[i], NAMA_GERBANG[i],
                        bukaBaru ? "TERBUKA" : "TERTUTUP", sudutTarget[i]);
        }
      }
      // Selain itu jika tombol ditahan terus selama >= LONG_PRESS_OVERRIDE_MS (3 detik) dan override belum terkirim, maka:
      else if (ditekanSekarang && statusBtn[i] && !overrideTerkirim[i]
               && (sekarang - waktuMulaiTekan[i]) >= LONG_PRESS_OVERRIDE_MS) {
        overrideTerkirim[i] = true;         // Tandai override sudah dieksekusi agar tidak berulang
        bool bukaBaru = !gerbangTerbuka[i]; // Balikkan status palang gerbang (buka <-> tutup)
        setStatusGerbang(i, bukaBaru, 0);   // Gerakkan servo palang secara manual darurat
        // Tampilkan informasi override manual pada layar OLED gerbang ke-i
        setPesanOled(i, bukaBaru ? "TERBUKA" : "TERTUTUP", "OVERRIDE MANUAL", "TEKAN 3s TUTUP");
        // Cetak log aksi override darurat ke Serial Monitor
        Serial.printf("[BTN %d OVERRIDE DARURAT] %s -> %s\n",
                      i + 1, NAMA_GERBANG[i], bukaBaru ? "TERBUKA" : "TERTUTUP");
      }
      // Selain itu jika tombol sudah dilepas, reset status tombol dan flag override:
      else if (!ditekanSekarang) {
        statusBtn[i] = false;        // Tandai tombol tidak sedang ditekan
        overrideTerkirim[i] = false; // Reset flag override darurat
      }
    }
  }
}

// =========================================================================
// FUNGSI PEMBACAAN 4 SENSOR HC-SR04
// =========================================================================

// Method cekUltrasonik(int, int) untuk mengukur jarak objek (cm) menggunakan satu pasang pin sensor HC-SR04
HasilSensor cekUltrasonik(int trigPin, int echoPin) {
  // Deklarasi variabel hasil bertipe struct HasilSensor untuk menampung hasil pengukuran
  HasilSensor hasil;

  // Pastikan pin Trigger LOW selama 5 mikrodetik, lalu pancarkan pulsa HIGH 10 mikrodetik untuk memicu gelombang ultrasonik
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Ukur durasi pulsa pantulan pada pin Echo dengan batas timeout 6000 us (~100 cm) agar loop MQTT tidak terblokir lama
  hasil.durasiUs = pulseIn(echoPin, HIGH, 6000);

  // Jika durasiUs bernilai 0 (tidak ada pantulan hingga timeout), maka:
  if (hasil.durasiUs == 0) {
    hasil.jarakCm = -1.0;     // Set jarak menjadi -1.0 sebagai penanda tidak terukur
    hasil.status = "TIMEOUT"; // Set status sensor menjadi "TIMEOUT"
  } else { // Jika tidak (pulsa gema diterima), maka:
    // Hitung jarak dalam sentimeter berdasarkan kecepatan suara (0,0343 cm/us) dibagi 2 (pulang-pergi)
    hasil.jarakCm = (hasil.durasiUs * 0.0343) / 2.0;
    // Tandai "DI LUAR JANGKAUAN" jika jarak > 400 cm, selain itu "OK"
    hasil.status = (hasil.jarakCm > 400.0) ? "DI LUAR JANGKAUAN" : "OK";
  }
  // Kembalikan struct hasil pengukuran sensor
  return hasil;
}

// =========================================================================
// CALLBACK PERINTAH MQTT DARI BACKEND SPRING BOOT (<baseTopic>/cmd)
// =========================================================================

// Method onMqttMessage(char*, byte*, unsigned int) sebagai callback untuk memproses perintah LED, OLED, dan Servo dari topik cmd
void onMqttMessage(char* topic, byte* payload, unsigned int length) {
  // Deklarasi variabel pesan bertipe String untuk menyusun payload byte menjadi teks utuh
  String pesan = "";
  pesan.reserve(length + 1); // Alokasi kapasitas memori awal String agar lebih efisien
  // Selama i < length, lakukan increment sebesar 1 dan salin tiap byte payload menjadi karakter ke dalam pesan:
  for (unsigned int i = 0; i < length; i++) {
    pesan += (char)payload[i];
  }
  // Cetak payload perintah MQTT yang diterima ke Serial Monitor
  Serial.printf("[MQTT CMD] %s\n", pesan.c_str());

  // 1. Cek perintah batch 4 LED MKH berbentuk array JSON: {"leds":["OFF","KUNING","HIJAU","MERAH_KEDIP"]}
  int idxLedsKey = pesan.indexOf("\"leds\"");
  // Jika kunci "leds" ditemukan pada pesan, maka:
  if (idxLedsKey >= 0) {
    // Cari posisi kurung siku pembuka '[' setelah kunci "leds"
    int idxBracket = pesan.indexOf('[', idxLedsKey);
    // Jika kurung siku pembuka ditemukan, ekstrak status warna untuk 4 slot secara berurutan:
    if (idxBracket >= 0) {
      int pos = idxBracket + 1;
      // Selama s < 4 (4 slot diorama), lakukan increment sebesar 1 dan ambil string di antara tanda kutip:
      for (int s = 0; s < 4; s++) {
        int q1 = pesan.indexOf('"', pos);
        int q2 = pesan.indexOf('"', q1 + 1);
        // Jika pasangan kutip pembuka dan penutup valid, simpan warna LED ke statusMkhSlot[s]
        if (q1 >= 0 && q2 > q1) {
          statusMkhSlot[s] = pesan.substring(q1 + 1, q2);
          pos = q2 + 1; // Geser posisi pencarian ke setelah kutip penutup
        }
      }
    }
  }

  // 2. Cek perintah pembaruan LED MKH per satu slot: {"slot":1,"led":"HIJAU"}
  if (punyaJsonKey(pesan, "slot") && punyaJsonKey(pesan, "led")) {
    // Ekstrak nomor slot (1..4) lalu konversi ke indeks array 0..3
    int nomorSlot = ekstrakJsonInt(pesan, "slot", 0) - 1;
    // Ekstrak nama warna LED yang diperintahkan
    String warnaLed = ekstrakJsonString(pesan, "led");
    // Jika nomorSlot berada di rentang 0 sampai 3 dan warnaLed tidak kosong, simpan ke statusMkhSlot[nomorSlot]
    if (nomorSlot >= 0 && nomorSlot <= 3 && warnaLed.length() > 0) {
      statusMkhSlot[nomorSlot] = warnaLed;
    }
  }

  // Jika terdapat perintah LED batch maupun per slot, segera perbarui shift register 74HC595 tanpa menunggu loop berikutnya
  if (idxLedsKey >= 0 || (punyaJsonKey(pesan, "slot") && punyaJsonKey(pesan, "led"))) {
    updateOutputMkhDariDashboard();
  }

  // 3. Cek perintah pembaruan layar OLED dinamis (mode TEXT 3 baris atau mode QRIS bitmap QR Code)
  if (punyaJsonKey(pesan, "oled")) {
    // Ekstrak nomor kanal OLED (1..4) lalu konversi ke indeks array 0..3
    int nomorOled = ekstrakJsonInt(pesan, "oled", 0) - 1;
    // Ekstrak mode OLED dan ubah ke huruf kapital untuk pencocokan yang konsisten
    String modeOled = ekstrakJsonString(pesan, "mode");
    modeOled.toUpperCase();
    // Ekstrak teks baris 1, baris 2, dan baris 3 dari payload JSON
    String l1 = ekstrakJsonString(pesan, "line1");
    String l2 = ekstrakJsonString(pesan, "line2");
    String l3 = ekstrakJsonString(pesan, "line3");
    // Jika nomorOled valid (0 sampai 3), maka tentukan mode tampilannya:
    if (nomorOled >= 0 && nomorOled <= 3) {
      // Jika modeOled bernilai "QRIS" dan terdapat data "qrHex", panggil method setQrOled:
      if (modeOled == "QRIS" && punyaJsonKey(pesan, "qrHex")) {
        int qrSize = ekstrakJsonInt(pesan, "qrSize", 25); // Ambil ukuran sisi matriks QR (default 25)
        String qrHex = ekstrakJsonString(pesan, "qrHex"); // Ambil data heksadesimal QR Code
        setQrOled(nomorOled, qrSize, qrHex, l1, l2, l3);  // Tampilkan QR Code dan detail transaksi pada OLED
      } else { // Jika tidak (mode teks standar), panggil method setPesanOled:
        setPesanOled(nomorOled, l1, l2, l3);
      }
    }
  }

  // 4. Cek perintah kontrol Servo gerbang: action ("BUKA"/"TUTUP"/"NAIK"/"TURUN") atau parameter "angle"
  String aksiServo = ekstrakJsonString(pesan, "action");
  aksiServo.toUpperCase(); // Ubah teks aksi ke huruf kapital

  // Deklarasi flag penanda jenis perintah servo yang terdeteksi pada payload JSON
  bool cmdNaik  = (aksiServo == "BUKA" || aksiServo == "NAIK" || pesan.indexOf("\"NAIK\"") >= 0);
  bool cmdTurun = (aksiServo == "TUTUP" || aksiServo == "TURUN" || pesan.indexOf("\"TURUN\"") >= 0);
  bool adaAngle = punyaJsonKey(pesan, "angle");

  // Deklarasi variabel perintahBuka dan adaPerintahServo untuk mengevaluasi arah gerak servo
  bool perintahBuka = false;
  bool adaPerintahServo = false;

  // Jika terdeteksi perintah naik/buka, maka set perintahBuka = true:
  if (cmdNaik) {
    perintahBuka = true;
    adaPerintahServo = true;
  } else if (cmdTurun) { // Selain itu jika perintah turun/tutup, maka set perintahBuka = false:
    perintahBuka = false;
    adaPerintahServo = true;
  } else if (adaAngle) { // Selain itu jika perintah memakai nilai sudut "angle", tentukan buka/tutup dari rentang 60..120 deg:
    int valAngle = ekstrakJsonInt(pesan, "angle", 180);
    perintahBuka = (valAngle >= 60 && valAngle <= 120);
    adaPerintahServo = true;
  }

  // Jika terdapat perintah servo yang valid, maka eksekusi gerak servo sesuai nomor gerbang:
  if (adaPerintahServo) {
    // Ekstrak durasi penutupan otomatis autoCloseMs (default 0 jika tidak disertakan)
    int autoCloseMs = ekstrakJsonInt(pesan, "autoCloseMs", 0);
    // Pastikan nilai autoCloseMs tidak negatif
    if (autoCloseMs < 0) autoCloseMs = 0;

    // Jika payload menyertakan kunci "servo" spesifik, gerakkan hanya servo gerbang tersebut:
    if (punyaJsonKey(pesan, "servo")) {
      int nomorServo = ekstrakJsonInt(pesan, "servo", 0) - 1;
      setStatusGerbang(nomorServo, perintahBuka, (unsigned long)autoCloseMs);
    } else { // Jika tidak (tanpa nomor servo spesifik), terapkan perintah ke seluruh 4 gerbang:
      // Selama i < 4, lakukan increment sebesar 1 dan jalankan setStatusGerbang:
      for (int i = 0; i < 4; i++) {
        setStatusGerbang(i, perintahBuka, (unsigned long)autoCloseMs);
      }
    }
  }
}

// =========================================================================
// MANAJEMEN KONEKSI WIFI & BROKER MQTT NON-BLOCKING
// =========================================================================

// Method kelolaKoneksiNonBlocking() untuk memantau dan menyambung ulang Wi-Fi serta broker MQTT secara berkala
void kelolaKoneksiNonBlocking() {
  // Deklarasi variabel sekarang bertipe unsigned long untuk mengambil timestamp millis() saat ini
  unsigned long sekarang = millis();
  // Jika selisih waktu pemeriksaan koneksi belum mencapai 2500 ms (2,5 detik), hentikan eksekusi method
  if (sekarang - waktuCekKoneksi < 2500) return;
  // Perbarui waktuCekKoneksi dengan timestamp sekarang
  waktuCekKoneksi = sekarang;

  // Jika status Wi-Fi belum terhubung (WL_CONNECTED), maka:
  if (WiFi.status() != WL_CONNECTED) {
    wifiSudahTersambung = false; // Tandai Wi-Fi tidak terhubung
    // Jika sebelumnya MQTT tersambung, perbarui indikator status MQTT menjadi offline pada 4 layar OLED
    if (mqttSebelumnyaTersambung) {
      mqttSebelumnyaTersambung = false;
      // Selama i < 4, lakukan increment sebesar 1 dan tandai OLED perlu diperbarui:
      for (int i = 0; i < 4; i++) oledPerluUpdate[i] = true;
    }
    return; // Keluar dari method karena belum ada jaringan Wi-Fi
  }

  // Jika Wi-Fi baru saja berhasil tersambung, cetak alamat IP lokal ESP32 ke Serial Monitor:
  if (!wifiSudahTersambung) {
    wifiSudahTersambung = true;
    Serial.print("[WiFi] Terhubung! IP ESP32: ");
    Serial.println(WiFi.localIP());
  }

  // Jika klien MQTT belum terhubung ke broker, lakukan upaya penyambungan ulang:
  if (!mqtt.connected()) {
    // Jika sebelumnya MQTT sempat terhubung, perbarui flag dan jadwalkan pembaruan indikator "X" pada 4 OLED
    if (mqttSebelumnyaTersambung) {
      mqttSebelumnyaTersambung = false;
      for (int i = 0; i < 4; i++) oledPerluUpdate[i] = true;
    }
    // Membentuk clientId unik menggunakan chip MAC address ESP32 dalam format heksadesimal
    String clientId = "ESP32-ParkirFinal-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    // Jika upaya koneksi ke broker MQTT berhasil, maka:
    if (mqtt.connect(clientId.c_str())) {
      mqttSebelumnyaTersambung = true;            // Tandai status MQTT terhubung
      Serial.println("[MQTT] Terhubung ke Broker!"); // Cetak status koneksi ke Serial Monitor
      mqtt.subscribe(topicCmd.c_str());           // Berlangganan ke topik perintah cmd dari Spring Boot

      // Kirim sinyal event ESP_ONLINE berisi IP ESP32 agar backend langsung mengirim sinkronisasi 4 LED & 4 OLED terbaru
      char onlineJson[96];
      snprintf(onlineJson, sizeof(onlineJson), "{\"event\":\"ESP_ONLINE\",\"ip\":\"%s\"}", WiFi.localIP().toString().c_str());
      mqtt.publish(topicEvent.c_str(), onlineJson);

      // Selama i < 4, lakukan increment sebesar 1 dan jadwalkan pembaruan indikator "M" pada ke-4 OLED:
      for (int i = 0; i < 4; i++) oledPerluUpdate[i] = true;
    }
  }
}

// =========================================================================
// SETUP & LOOP UTAMA ESP32
// =========================================================================

// Method setup() yang dijalankan satu kali saat ESP32 menyala untuk inisialisasi seluruh pin, perangkat keras, dan jaringan
void setup() {
  // Memulai komunikasi Serial Monitor pada kecepatan 115200 bps
  Serial.begin(115200);
  delay(300); // Jeda singkat 300 ms agar antarmuka Serial stabil
  Serial.println("\n=== SPCT AIOT DIORAMA 4 SLOT (ESP32 + MQTT INTEGRATED) ===");

  // Selama i < 4, lakukan increment sebesar 1 dan inisialisasi pin Trigger, Echo, serta data awal 4 sensor HC-SR04:
  for (int i = 0; i < 4; i++) {
    pinMode(TRIG_PIN[i], OUTPUT); // Set pin Trigger sebagai keluaran
    pinMode(ECHO_PIN[i], INPUT);  // Set pin Echo sebagai masukan
    digitalWrite(TRIG_PIN[i], LOW); // Pastikan pin Trigger awal bernilai LOW
    dataUS[i] = {0, -1.0, "INIT"};  // Inisialisasi data awal sensor dengan status "INIT"
  }

  // Selama i < 4, lakukan increment sebesar 1 dan atur 4 pin tombol gerbang menggunakan resistor internal pull-up:
  for (int i = 0; i < 4; i++) {
    pinMode(PIN_BTN[i], INPUT_PULLUP);
  }

  // Inisialisasi 3 pin pengendali IC Shift Register SN74HC595N sebagai OUTPUT dan matikan seluruh 12 LED awal
  pinMode(PIN_SR_DATA, OUTPUT);
  pinMode(PIN_SR_CLOCK, OUTPUT);
  pinMode(PIN_SR_LATCH, OUTPUT);
  kirimKe74HC595(0x0000); // Kirim bitmask 0 agar semua LED padam saat booting

  // Alokasi 4 timer PWM perangkat keras ESP32 untuk menggerakkan 4 motor servo secara independen
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  // Selama i < 4, lakukan increment sebesar 1 dan pasang 4 motor servo pada posisi awal palang tertutup:
  for (int i = 0; i < 4; i++) {
    int awal = constrain(SUDUT_TURUN[i], 0, 180); // Ambil sudut posisi tertutup yang aman (0..180 deg)
    gerbangTerbuka[i] = false;                    // Tandai status awal gerbang tertutup
    sudutSekarang[i]  = awal;                     // Inisialisasi sudut aktual dengan sudut awal
    sudutTarget[i]    = awal;                     // Inisialisasi sudut target dengan sudut awal

    servos[i].setPeriodHertz(50);            // Atur frekuensi PWM standar motor servo sebesar 50 Hz
    servos[i].attach(PIN_SERVO[i], 500, 2400); // Hubungkan objek servo ke pin GPIO dengan rentang pulsa 500..2400 us
    servos[i].write(awal);                   // Posisikan palang ke sudut awal tertutup
  }

  // Inisialisasi jalur I2C (SDA 23, SCL 22) pada clock 100 kHz yang stabil untuk multiplexer dan 4 OLED
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  Wire.setClock(100000);
  // Selama ch < 4 (4 kanal OLED pada TCA9548A), lakukan increment sebesar 1 dan inisialisasi masing-masing OLED:
  for (int ch = 0; ch < 4; ch++) {
    pilihKanalOLED(ch); // Pilih kanal multiplexer I2C ke-ch
    delay(20);          // Jeda singkat 20 ms agar perpindahan kanal stabil
    // Jika layar OLED SSD1306 pada kanal ch berhasil diinisialisasi, tandai siap lalu gambar tampilan awal:
    if (oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
      oledSiap[ch] = true;
      renderOledGerbang(ch);
    }
  }

  // Mulai koneksi Wi-Fi dalam mode Station (klien router) secara non-blocking
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  // Konfigurasi server broker MQTT, fungsi callback pesan masuk, keep-alive, dan ukuran buffer paket
  mqtt.setServer(MQTT_BROKER, MQTT_PORT); // Tetapkan alamat IP dan port broker MQTT
  mqtt.setCallback(onMqttMessage);        // Daftarkan method onMqttMessage sebagai penerima topik cmd
  mqtt.setKeepAlive(30);                  // Atur keep-alive 30 detik agar deteksi putus jaringan lebih responsif
  mqtt.setBufferSize(1536);               // Perbesar buffer MQTT menjadi 1536 byte agar payload QRIS bitmap & telemetri aman
}

// Method loop() yang berjalan berulang terus-menerus untuk menjalankan seluruh siklus operasional diorama IoT
void loop() {
  // 1. Panggil method kelolaKoneksiNonBlocking() dan jalankan mqtt.loop() bila terhubung ke broker
  kelolaKoneksiNonBlocking();
  if (mqtt.connected()) {
    mqtt.loop(); // Memproses paket masuk (subscribe) dan menjaga koneksi tetap hidup
  }

  // 2. Baca input 4 tombol gerbang, cek jadwal auto-close, dan jalankan gerak bertahap 4 motor servo
  bacaPushButtons();
  updateAutoCloseServo();
  updateGerakServo();

  // Deklarasi variabel sekarang bertipe unsigned long untuk mengambil timestamp millis() saat ini
  unsigned long sekarang = millis();

  // 3. Jika selisih waktu baca sensor >= INTERVAL_SCAN_MS (100 ms), pindai satu sensor HC-SR04 secara bergiliran:
  if (sekarang - waktuSebelumnyaSensor >= INTERVAL_SCAN_MS) {
    waktuSebelumnyaSensor = sekarang; // Perbarui waktu pemindaian sensor terakhir
    // Panggil method cekUltrasonik untuk sensor pada indeksSensorGiliran dan simpan hasilnya ke array dataUS
    dataUS[indeksSensorGiliran] = cekUltrasonik(
      TRIG_PIN[indeksSensorGiliran],
      ECHO_PIN[indeksSensorGiliran]
    );
    // Pindahkan giliran ke sensor berikutnya secara melingkar (0 -> 1 -> 2 -> 3 -> 0) menggunakan operator modulo 4
    indeksSensorGiliran = (indeksSensorGiliran + 1) % 4;
  }

  // 4. Panggil method updateOutputMkhDariDashboard() untuk memperbarui nyala 12 LED MKH pada 2x SN74HC595N
  updateOutputMkhDariDashboard();

  // 5. Selama i < 4, lakukan increment sebesar 1 dan gambar ulang hanya layar OLED yang mengalami perubahan:
  for (int i = 0; i < 4; i++) {
    if (oledPerluUpdate[i]) {
      oledPerluUpdate[i] = false; // Reset flag agar tidak menggambar ulang berulang kali
      renderOledGerbang(i);       // Panggil method renderOledGerbang untuk memperbarui layar fisik OLED ke-i
    }
  }

  // 6. Jika selisih waktu sejak publikasi MQTT terakhir >= INTERVAL_MQTT (500 ms), kirim paket telemetri gabungan:
  if (sekarang - waktuSebelumnyaMqtt >= INTERVAL_MQTT) {
    waktuSebelumnyaMqtt = sekarang; // Perbarui timestamp publikasi telemetri terakhir

    // Deklarasi array karakter jsonBuffer berukuran 768 byte untuk menyusun payload JSON telemetri lengkap
    char jsonBuffer[768];
    // Susun data jarak 4 HC-SR04, status 4 LED MKH, sudut 4 servo, status 4 tombol, slot kosong, dan uptime ke format JSON
    snprintf(
      jsonBuffer,
      sizeof(jsonBuffer),
      "{\"us1_cm\":%.1f,\"us1_us\":%ld,\"us1_status\":\"%s\","
      "\"us2_cm\":%.1f,\"us2_us\":%ld,\"us2_status\":\"%s\","
      "\"us3_cm\":%.1f,\"us3_us\":%ld,\"us3_status\":\"%s\","
      "\"us4_cm\":%.1f,\"us4_us\":%ld,\"us4_status\":\"%s\","
      "\"led1\":\"%s\",\"led2\":\"%s\",\"led3\":\"%s\",\"led4\":\"%s\","
      "\"s1_deg\":%d,\"s2_deg\":%d,\"s3_deg\":%d,\"s4_deg\":%d,"
      "\"btn\":[%d,%d,%d,%d],\"slot_kosong\":%d,\"uptime_s\":%lu}",
      dataUS[0].jarakCm, dataUS[0].durasiUs, dataUS[0].status,
      dataUS[1].jarakCm, dataUS[1].durasiUs, dataUS[1].status,
      dataUS[2].jarakCm, dataUS[2].durasiUs, dataUS[2].status,
      dataUS[3].jarakCm, dataUS[3].durasiUs, dataUS[3].status,
      statusMkhSlot[0].c_str(), statusMkhSlot[1].c_str(),
      statusMkhSlot[2].c_str(), statusMkhSlot[3].c_str(),
      sudutSekarang[0], sudutSekarang[1], sudutSekarang[2], sudutSekarang[3],
      statusBtn[0] ? 1 : 0, statusBtn[1] ? 1 : 0, statusBtn[2] ? 1 : 0, statusBtn[3] ? 1 : 0,
      jumlahSlotKosong,
      sekarang / 1000
    );

    // Jika klien MQTT sedang terhubung ke broker, publikasikan jsonBuffer ke topik telemetri
    if (mqtt.connected()) {
      mqtt.publish(topicTelemetry.c_str(), jsonBuffer);
    }
  }
}

/**
 *
 * @author © 2026 Rafllyno
 */
