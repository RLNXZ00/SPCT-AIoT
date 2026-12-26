# Naskah Narasi & Panduan Rekaman Video Presentasi — SPCT AIoT
**Sistem Parkir Cerdas Terintegrasi Berbasis AIoT (Edge AI & IoT Controller)**
**Estimasi Durasi Total:** ± 7 menit 30 detik – 8 menit *(tempo bicara santai & jelas: ±130 kata/menit)*

---

## Pembagian Tugas 4 Anggota Tim

| Peran Narator | Anggota Tim (NIM) | Bagian yang Dibawakan | Estimasi Durasi |
| :---: | :--- | :--- | :---: |
| **Anggota 1** | **Antonius Rimba Adiprihartanto** (`245314036`) | Babak 1 *(Hook Masalah & Pembukaan)* + Babak 2 *(Latar Belakang & Urgensi)* | ± 1 mnt 45 dtk |
| **Anggota 2** | **Yohanes Paskalis Rafllyno** (`245314038`) | Babak 3 *(Penjelasan Aplikasi SPCT AIoT — Segmen Video Animasi)* | ± 1 mnt 45 dtk |
| **Anggota 3** | **Bintang Adistya Saputra** (`245314039`) | Babak 4 Skenario A, B, & C *(Demo Masuk, Parkir Valid, & Deteksi Anomali)* | ± 1 mnt 45 dtk |
| **Anggota 4** | **Ignatius Farrel Aditya Pratama** (`245314037`) | Babak 4 Skenario D & E *(Demo Keluar/QRIS & Manajer)* + Babak 5 & Babak 6 | ± 2 mnt 30 dtk |

> **Catatan:** Pembagian nama di atas bersifat fleksibel — blok `[ANGGOTA 1]` hingga `[ANGGOTA 4]` dirancang modular jika tim ingin menukar urutan pembicara. Saat perkenalan di Babak 1, masing-masing anggota dianjurkan menyebutkan nama dan NIM-nya sendiri secara bergantian (atau disambung dengan *lower-third* teks di layar).

---

## BABAK 1 — HOOK PEMBUKA & PENGENALAN TIM *(0:00 – 0:45)*
**Narator:** Anggota 1 — *Antonius Rimba Adiprihartanto (`245314036`)* *(+ perkenalan singkat seluruh anggota)*

### 1.1 Cold-Open Hook — Masalah Parkir Konvensional *(0:00 – 0:18)*
- **Visual / Shot:** Cuplikan cepat (*B-roll* / animasi pembuka gelap) suasana parkir *basement* konvensional: mobil berputar-putar mencari slot kosong, lampu rem menyala berderet, tangan mengambil karcis kertas di gerbang, dan ilustrasi kepulan asap knalpot/CO₂ yang menumpuk di ruang tertutup.
- **Narasi (VO):**
  > “Pernahkah Anda berputar-putar di area *basement* selama sepuluh menit hanya untuk mencari satu petak parkir kosong? *[jeda singkat]* Di saat yang sama, antrean di gerbang karcis kertas terus mengular, mesin kendaraan terus menyala, dan emisi gas buang perlahan menumpuk di ruang tertutup. *[jeda]* Pertanyaannya: di era kecerdasan buatan dan *Internet of Things* saat ini, mengapa manajemen parkir kita masih berjalan secara konvensional?”

### 1.2 Pengenalan Tim & Kalimat Pembuka *(0:18 – 0:45)*
- **Visual / Shot:** Transisi bersih ke *Title Card* resmi **SPCT AIoT** (logo + *tagline*), lalu tampil keempat anggota tim di depan kamera (atau *grid* perkenalan dengan *lower-third* Nama & NIM).
- **Narasi (VO):**
  > “Halo, salam sejahtera untuk kita semua. Kami dari Program Studi Informatika, Fakultas Sains dan Teknologi, Universitas Sanata Dharma Yogyakarta. Perkenalkan, saya **Antonius Rimba Adiprihartanto**, NIM `245314036`...”
  > *(Dilanjutkan bergantian singkat 3–4 detik per anggota:)*
  > — **Anggota 2:** “Saya **Yohanes Paskalis Rafllyno**, NIM `245314038`.”
  > — **Anggota 3:** “Saya **Bintang Adistya Saputra**, NIM `245314039`.”
  > — **Anggota 4:** “Dan saya **Ignatius Farrel Aditya Pratama**, NIM `245314037`.”
  > — **Anggota 1 (menyambung):** “Pada video ini, kami akan memaparkan konsep, arsitektur, sekaligus demonstrasi nyata dari sistem yang telah kami bangun: **SPCT AIoT — Sistem Parkir Cerdas Terintegrasi Berbasis AIoT**.”

---

## BABAK 2 — LATAR BELAKANG & URGENSI PERMASALAHAN *(0:45 – 1:45)*
**Narator:** Anggota 1 — *Antonius Rimba Adiprihartanto (`245314036`)*

- **Visual / Shot:** Infografis ringan / animasi 5 poin masalah PIECES muncul satu per satu di sisi layar (ikon jam & BBM, ikon asap CO₂/PM 2.5, ikon limbah karcis kertas, ikon denah tanda tanya/salah parkir, ikon antrean gerbang tunai).
- **Narasi (VO):**
  > “Pembangunan **SPCT AIoT** berangkat dari realita operasional pada fasilitas gedung bertingkat berkepadatan tinggi — seperti rumah sakit, pusat perbelanjaan, hingga gedung perkantoran.
  >
  > Melalui analisis kerangka kerja **PIECES**, kami memetakan lima persoalan mendasar pada sistem parkir konvensional.
  >
  > **Pertama**, pemborosan waktu dan bahan bakar — karena pengendara tidak memiliki informasi petak kosong secara *real-time* dan terpaksa berkeliling di *basement*.
  >
  > **Kedua**, dampak lingkungan dan kesehatan — kendaraan yang terus menyala di ruang tertutup memicu akumulasi gas buang **karbon dioksida (CO₂)** dan partikel berbahaya **PM 2.5**.
  >
  > **Ketiga**, limbah karcis kertas atau termal yang menimbulkan biaya cetak rutin sekaligus risiko denda saat karcis hilang.
  >
  > **Keempat**, ketiadaan pemantauan terpusat per slot — pengelola tidak mengetahui sebaran okupansi secara akurat dan sulit mendeteksi pelanggaran salah parkir yang sering memicu efek domino.
  >
  > **Dan kelima**, kemacetan di gerbang keluar akibat verifikasi manual dan transaksi tunai.
  >
  > Karena itulah dibutuhkan sebuah sistem manajemen parkir yang sepenuhnya *paperless*, terkontrol secara waktu nyata, dan terukur dampaknya bagi lingkungan. Untuk memahami bagaimana **SPCT AIoT** bekerja di balik layar, rekan saya **Rafllyno** akan menjelaskannya melalui animasi arsitektur berikut.”

---

## BABAK 3 — PENJELASAN APLIKASI SPCT AIoT *(SEGMEN VIDEO ANIMASI)* *(1:45 – 3:30)*
**Narator:** Anggota 2 — *Yohanes Paskalis Rafllyno (`245314038`)*

### Adegan 3.1 — 3 Pilar Teknologi AIoT *(1:45 – 2:15)*
- **Visual / Animasi:** Layar *Dark Slate* (`#0b1220`) menampilkan 3 blok besar menyala bergantian: **Edge AI** *(Amber — ikon mata/kamera)*, **Central Server & Aplikasi** *(Emerald — ikon otak/server)*, dan **IoT Controller ESP32** *(Cyan/Ungu — ikon mikrokontroler/sensor)*.
- **Narasi (VO):**
  > “Terima kasih, Rimba. Secara teknis, **SPCT AIoT** dibangun di atas sinergi **tiga elemen teknologi utama** yang kami analogikan seperti tubuh manusia.
  >
  > Elemen pertama adalah **Edge AI Computer Vision** sebagai *‘mata’* sistem. Deteksi dan pembacaan plat nomor otomatis — menggunakan **YOLOv11s** dan **TrOCR** — kami jalankan langsung pada perangkat **Edge Node ber-GPU** di gerbang. Tujuannya agar pembacaan berlangsung instan di bawah satu detik, hemat *bandwidth*, dan Server Pusat tidak perlu dibebani GPU.
  >
  > Elemen kedua adalah **Central Server dan Aplikasi Monitoring** sebagai *‘otak’* sistem, yang ditenagai **Java Spring Boot** dan **PostgreSQL** untuk mengelola alokasi rute, transaksi, Kiosk pengendara, serta *Command Center* bagi Petugas dan Manajer.
  >
  > Elemen ketiga adalah **Perangkat IoT Controller berbasis ESP32** sebagai *‘saraf dan otot’* di lapangan — membaca sensor ultrasonik **HC-SR04** dan tombol gerbang, serta mengendalikan **12 LED indikator slot**, **4 palang servo**, dan **4 layar OLED** melalui protokol **MQTT**.”

### Adegan 3.2 — Animasi Alur Paket Data End-to-End *(2:15 – 3:00)*
- **Visual / Animasi:** Diagram arsitektur interaktif dengan garis sinyal bercahaya bergerak mengikuti perjalanan 1 mobil animasi dari gerbang masuk → slot → gerbang keluar.
- **Narasi (VO):**
  > “Mari kita lihat alur datanya secara menyeluruh.
  >
  > Ketika kendaraan tiba di gerbang masuk dan tombol ditekan, kamera gerbang menangkap gambar dan **Edge AI Microservice** pada port `5001` langsung mendeteksi kotak plat dengan **YOLOv11s**, mengekstrak teks menggunakan **TrOCR**, lalu memvalidasinya dengan pola **Regex TNKB Indonesia**.
  >
  > Hasil plat nomor dikirim via REST API ke **Central Server Spring Boot** pada port `8081`. Server segera mencari slot kosong terdekat, menghitung jalur optimal menggunakan **algoritma Graf A-Star**, lalu mengunci status slot menjadi *Dipesan*.
  >
  > Secara bersamaan, server mengirim peta rute panah hijau ke **Terminal Kiosk Masuk**, sekaligus mempublikasikan perintah lewat **Broker MQTT Mosquitto** ke **ESP32** untuk menyalakan **LED slot berwarna kuning** dan mengangkat **palang servo masuk**.
  >
  > Begitu kendaraan tiba di petak parkir, sensor ultrasonik mengirimkan telemetri tiap **500 milidetik**. Jika parkir sesuai alokasi, LED berubah menjadi **hijau**; namun jika kendaraan menyerobot slot kosong tanpa alokasi, LED langsung menyala **merah berkedip** dan mendorong peringatan *real-time* via **WebSocket** ke Dashboard Petugas.
  >
  > Terakhir di gerbang keluar, sistem membaca plat, menghitung durasi serta tarif otomatis — termasuk aturan gratis **Grace Period di bawah 10 menit** — lalu membangkitkan **QR Code QRIS** serentak ke Kiosk, layar **OLED fisik**, dan Dashboard Petugas, yang dapat dilunasi lewat **Midtrans Sandbox**, **Scan HP**, atau **Tap E-Money** hingga palang keluar terbuka otomatis.”

### Adegan 3.3 — Kartu Ringkas Tech Stack *(3:00 – 3:20)*
- **Visual / Animasi:** Muncul 4 *overlay card* rapi (*Edge AI*, *Backend & DB*, *IoT Hardware*, *Frontend Web & Kiosk*) beserta badge teknologi tanpa teks menumpuk.
- **Narasi (VO):**
  > “Seluruh ekosistem ini dirangkai menggunakan tumpukan teknologi modern: **Python, PyTorch, YOLOv11s, dan TrOCR** di sisi Edge AI; **Java Spring Boot, PostgreSQL, Eclipse Paho MQTT, OpenPDF, JFreeChart, dan Apache POI** di sisi Server Pusat; **ESP32, Mosquitto, HC-SR04, Shift Register 74HC595N, Servo SG90, serta OLED SSD1306** di sisi perangkat keras; dan **React 19, Vite, serta Tailwind CSS** berstandar aksesibilitas **WCAG 2.1 AA** pada antarmuka Web dan Kiosk.”

### Adegan 3.4 — Transisi Animasi ke Demo Nyata *(3:20 – 3:30)*
- **Visual / Animasi:** *Zoom-in* pada animasi denah 4 slot diorama (`B1-01`, `B1-02`, `M1-01`, `M1-02`) lalu *fade/morph transition* langsung ke rekaman kamera nyata diorama fisik di atas meja.
- **Narasi (VO):**
  > “Sistem kami bahkan mendukung dua mode operasi: mode **FULL_APP** berkapasitas 96 slot pada 3 lantai, serta mode **IOT_DIORAMA** yang terhubung langsung ke 4 slot fisik. Sekarang, mari kita buktikan mekanismenya secara langsung pada diorama bersama **Bintang**.”

---

## BABAK 4 — SIMULASI & DEMONSTRASI END-TO-END *(3:30 – 6:15)*
> **Format Visual Utama:** **Split-Screen** *(60% kamera menyorot diorama fisik ESP32 + 40% rekaman layar Kiosk/Web dalam Dark Mode 1920×1080)*.

### Bagian 1 Demo — Skenario A, B, & C *(3:30 – 5:15)*
**Narator:** Anggota 3 — *Bintang Adistya Saputra (`245314039`)*

#### Skenario A — Gerbang Masuk & Edge ALPR *(3:30 – 4:05)*
- **Cue Aksi Diorama & Layar:**
  1. Letakkan mobil miniatur di depan Gate 1 (Masuk Mobil), arahkan plat ke kamera Edge ALPR.
  2. Tekan **Push Button Gate 1** → perlihatkan Kiosk Masuk (`AllocatingSlotPage` → `NavigationPage` rute A\*), Servo Gate 1 terbuka, OLED Ch 0 terupdate, dan LED slot `B1-01` menyala **KUNING**.
- **Narasi (VO):**
  > “Terima kasih, Rafllyno. Sekarang kita berada dalam mode **IOT_DIORAMA** dengan 4 slot fisik aktif: dua slot mobil dan dua slot motor.
  >
  > Pada **skenario pertama**, sebuah mobil berhenti di Gerbang Masuk dan menekan tombol fisik gerbang. *[cue: tekan tombol Gate 1]*
  >
  > Perhatikan di layar Kiosk — kamera Edge AI langsung mengenali plat nomor secara otomatis kurang dari satu detik. Sistem segera mengalokasikan petak terdekat, yaitu slot **B1-01**, lalu menampilkan **rute navigasi panah hijau Graf A-Star** di Kiosk sekaligus informasi slot pada layar **OLED fisik**. Di saat bersamaan, **palang servo masuk terbuka otomatis** selama lima detik dan **LED pada slot B1-01 menyala kuning** sebagai tanda sedang dipesan.”

#### Skenario B — Parkir Valid & Sinkronisasi Sensor IoT *(4:05 – 4:35)*
- **Cue Aksi Diorama & Layar:**
  1. Jalankan mobil miniatur masuk ke petak `B1-01` (di depan sensor HC-SR04 `< 6 cm`).
  2. *Close-up* singkat LED berubah **KUNING → HIJAU** sambil layar sebelah kanan menampilkan Peta Slot Live Dashboard Petugas berubah otomatis menjadi *Terisi* tanpa *refresh*.
- **Narasi (VO):**
  > “Selanjutnya pada **skenario kedua**, pengemudi mengikuti panduan rute dan memarkirkan kendaraannya tepat di slot **B1-01**. *[cue: masukkan mobil ke B1-01]*
  >
  > Begitu sensor ultrasonik **HC-SR04** mendeteksi keberadaan mobil di bawah ambang jarak enam sentimeter, **LED indikator slot langsung berubah dari kuning menjadi hijau** — menandakan kendaraan terparkir valid. Dan lihat pada **Live Dashboard Petugas** di samping: status petak **B1-01** langsung diperbarui secara *real-time* melalui WebSocket tanpa perlu memuat ulang halaman.”

#### Skenario C — Deteksi Anomali Salah Parkir & Tombol Tangani *(4:35 – 5:15)*
- **Cue Aksi Diorama & Layar:**
  1. Letakkan mobil kedua langsung ke slot `B1-02` (berstatus KOSONG tanpa melalui gerbang/alokasi).
  2. *Close-up* LED `B1-02` menyala **MERAH KEDIP** + sorotan merah Anomali di Live Dashboard Petugas.
  3. Klik petak `B1-02` → tampil **Modal Kamera Pemantau** → klik tombol **`Tangani →`** → halaman berpindah ke `AnomalyLogsPage` → klik Selesai/Validasi.
- **Narasi (VO):**
  > “Namun bagaimana jika ada pengendara yang melanggar aturan dan langsung menyerobot slot kosong tanpa alokasi? Ini **skenario ketiga**, salah satu fitur unggulan kami. *[cue: taruh mobil langsung di B1-02]*
  >
  > Seketika sensor mendeteksi kejanggalan pada slot **B1-02**, **LED langsung berkedip merah** dan peringatan anomali muncul pada Dashboard Petugas.
  >
  > Petugas cukup mengklik petak yang bermasalah untuk membuka **Modal Kamera Pemantau** guna memverifikasi kondisi fisik di lapangan secara visual. Khusus pada slot berstatus anomali, tersedia tombol cepat **‘Tangani’** yang langsung membawa petugas ke halaman **Log Anomali** untuk menindaklanjuti dan menandai kejadian selesai secara terdokumentasi.
  >
  > Berikutnya, bagaimana proses keluar, pembayaran nirkontak, hingga pemantauan di sisi Manajer? Akan dilanjutkan oleh **Farrel**.”

---

### Bagian 2 Demo — Skenario D & E *(5:15 – 6:15)*
**Narator:** Anggota 4 — *Ignatius Farrel Aditya Pratama (`245314037`)*

#### Skenario D — Gerbang Keluar & Pembayaran Nirkontak (QRIS, OLED & E-Money) *(5:15 – 5:55)*
- **Cue Aksi Diorama & Layar:**
  1. Pindahkan mobil dari `B1-01` ke Gate 3 (Keluar Mobil) dan tekan **Push Button Gate 3**.
  2. *Close-up* layar **OLED fisik** menampilkan **QR Code** tajam, sambil layar sebelah kanan menunjukkan `ExitPaymentPage` (QRIS + opsi *"Atau Tempelkan Kartu"*).
  3. Lakukan pembayaran via **Scan HP (`/p/{code}`)** atau **Midtrans Sandbox** (atau tunjukkan tap **E-Money** → layar `TRANSAKSI BERHASIL` — dan jika sempat sebutkan validasi `TRANSAKSI GAGAL · SALDO TIDAK MENCUKUPI`).
  4. Tunjukkan **Servo Gate 3 terbuka** dan **LED slot B1-01 padam (OFF)**.
- **Narasi (VO):**
  > “Terima kasih, Bintang. Pada **skenario keempat**, kendaraan dari slot **B1-01** menuju Gerbang Keluar dan menekan tombol keluar. *[cue: tekan tombol Gate 3]*
  >
  > Kamera Edge ALPR kembali membaca plat nomor, mencocokkannya dengan transaksi aktif, lalu menghitung durasi serta tarif otomatis — di mana parkir singkat di bawah sepuluh menit otomatis gratis melalui fitur **Grace Period**.
  >
  > Untuk transaksi berbayar, sistem membangkitkan **QR Code QRIS** serentak di tiga tempat: layar **Kiosk Keluar**, **Dashboard Petugas**, dan langsung pada **layar OLED fisik di gerbang**. Pengendara cukup memindai QRIS lewat ponsel, atau menempelkan kartu **E-Money** dengan pengecekan saldo otomatis — jika saldo kurang, palang tetap tertahan dengan peringatan *‘Saldo Tidak Mencukupi’*. *[cue: lakukan pelunasan QRIS/E-Money]*
  >
  > Begitu pembayaran terverifikasi lunas, Kiosk menampilkan **‘TRANSAKSI BERHASIL’**, **palang servo keluar terbuka otomatis**, dan slot **B1-01** kembali kosong dengan lampu indikator padam.”

#### Skenario E — Dashboard Manajer, Eco-Metrics CO₂, & Laporan Resmi *(5:55 – 6:15)*
- **Cue Aksi Layar:** Tampilkan *screen recording* **Dashboard Manajemen** (`DashboardManagementPage` — Revenue, Okupansi 96 slot, Grafik Reduksi Emisi CO₂) lalu sekilas halaman `ReportsPage` dan tampilan hasil ekspor **PDF bergrafik** & **Excel (`.xlsx`)**.
- **Narasi (VO):**
  > “Dan pada **skenario kelima** di sisi Manajemen, seluruh transaksi yang selesai langsung teragregasi pada **Dashboard Manajer** — menampilkan total pendapatan, rasio okupansi riil gedung dari total **96 slot**, serta **Eco-Metrics** estimasi pengurangan emisi karbon CO₂. Manajer juga dapat mengunduh laporan audit resmi dalam format **PDF lengkap dengan grafik** maupun **Excel** hanya dengan satu klik.”

---

## BABAK 5 — KEUNGGULAN, PEMBEDA, & EFISIENSI SISTEM *(6:15 – 7:15)*
**Narator:** Anggota 4 — *Ignatius Farrel Aditya Pratama (`245314037`)*

- **Visual / Shot:** Tampilkan **Tabel Perbandingan Grafis** yang rapi (*Parkir Konvensional* vs *Parkir Modern Umum* vs **SPCT AIoT**) dengan tanda centang hijau menyoroti 5 keunggulan utama.
- **Narasi (VO):**
  > “Dari demonstrasi tadi, terlihat jelas apa yang membedakan **SPCT AIoT** dibandingkan sistem parkir konvensional maupun sistem parkir modern yang umum beredar saat ini.
  >
  > Sistem parkir modern umumnya baru berhenti pada gerbang tiket otomatis atau penghitung kapasitas per lantai. Sementara **SPCT AIoT** melangkah lebih jauh dengan lima pembeda utama:
  >
  > **Pertama**, komputasi **Edge AI lokal** tanpa karcis fisik yang memangkas latensi deteksi dan menjaga beban server tetap ringan.
  > **Kedua**, panduan navigasi hingga ke **tingkat petak spesifik** menggunakan **Graf A-Star**, dipadukan deteksi **anomali salah parkir aktif** dan verifikasi kamera slot.
  > **Ketiga**, berorientasi **Green-IoT** dengan pengukuran reduksi emisi CO₂ secara kuantitatif.
  > **Keempat**, fleksibilitas **pembayaran hybrid nirkontak** mulai dari Midtrans QRIS, Scan HP lokal, QR OLED, hingga E-Money.
  > **Dan kelima**, kualitas antarmuka modern bertema gelap-terang berstandar aksesibilitas **WCAG 2.1 AA** yang terbukti meraih skor **99 hingga 100** pada audit Google Lighthouse.
  >
  > Jika diterapkan pada skala gedung nyata, efisiensi waktu pencarian slot akan langsung mengurangi kepadatan sirkulasi, menekan biaya operasional kertas, dan menciptakan lingkungan *basement* yang jauh lebih sehat.”

---

## BABAK 6 — KESIMPULAN & REKOMENDASI PENGEMBANGAN *(7:15 – 8:00)*
**Narator:** Anggota 4 — *Ignatius Farrel Aditya Pratama (`245314037`)* *(bisa ditutup bersama keempat anggota di akhir)*

- **Visual / Shot:** Ringkasan 3 poin rekomendasi pengembangan muncul di layar, lalu ditutup tampilan keempat anggota tim (atau *Outro Card* logo **SPCT AIoT**, link repositori `github.com/RLNXZ00/SPCT-AIoT`, dan nama Universitas Sanata Dharma 2026).
- **Narasi (VO):**
  > “Sebagai kesimpulan, **SPCT AIoT** membuktikan bahwa integrasi **Edge AI Computer Vision**, **Server Pusat Spring Boot**, dan **IoT Controller ESP32** mampu menjawab persoalan parkir ruang tertutup secara menyeluruh — mulai dari gerbang masuk, pemanduan petak, pengawasan anomali, pembayaran nirkontak, hingga pelaporan eksekutif.
  >
  > Untuk penerapan pada skala industri dan komersial ke depan, kami merekomendasikan tiga langkah pengembangan lanjutan:
  > **Pertama**, penggunaan sensor ultrasonik atau radar kelas industri berbasis **LoRaWAN** serta kamera IP RTSP multi-jalur yang tahan cuaca dan minim cahaya.
  > **Kedua**, integrasi *reader* fisik **NFC/RFID uang elektronik** serta aktivasi **Midtrans Production**.
  > **Dan ketiga**, pengembangan aplikasi *mobile* pengunjung untuk *booking* slot dan klasifikasi jenis serta warna kendaraan secara otomatis.
  >
  > Demikian presentasi dan demonstrasi sistem **SPCT AIoT** dari tim kami. Semoga inovasi ini dapat menjadi langkah nyata menuju ekosistem parkir modern yang cerdas, efisien, dan ramah lingkungan. Terima kasih atas perhatian Anda, dan sampai jumpa!”

---

## Checklist Singkat Persiapan Sebelum Rekaman
- [ ] Jalankan [mulai_server_pusat.bat](file:///d:/Perangkat%20Lunak/Sistem-Parkir-Cerdas-Terintegrasi-IoT/mulai_server_pusat.bat) di Laptop Server Pusat dan [alpr/jalankan_microservice_alpr.bat](file:///d:/Perangkat%20Lunak/Sistem-Parkir-Cerdas-Terintegrasi-IoT/alpr/jalankan_microservice_alpr.bat) di Laptop GPU.
- [ ] Aktifkan mode diorama & reset bersih: `.\iot-hardware-integrated\switch_mode.bat iot` lalu `.\iot-hardware-integrated\switch_mode.bat reset`.
- [ ] Setel tema **Dark Mode** pada Kiosk (`5174`) dan Dashboard Web (`5173`) dengan resolusi rekam layar `1920×1080`.
- [ ] Pastikan pencahayaan di area diorama cukup merata namun tidak terlalu silau agar warna **LED MKH** (Kuning/Hijau/Merah Kedip) dan **QR Code pada OLED** tertangkap jelas oleh kamera HP/DSLR.
