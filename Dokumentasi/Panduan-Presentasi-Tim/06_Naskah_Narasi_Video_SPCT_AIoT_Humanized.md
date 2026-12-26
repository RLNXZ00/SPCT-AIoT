# Naskah Narasi & Panduan Rekaman Video Presentasi SPCT AIoT
**Sistem Parkir Cerdas Terintegrasi Berbasis AIoT (Edge AI & IoT Controller)**
**Estimasi Durasi Total:** ± 7 menit 30 detik – 8 menit *(tempo bicara santai & jelas: ±130 kata/menit)*

---

## Pembagian Tugas 4 Anggota Tim

| Peran Narator | Anggota Tim (NIM) | Bagian yang Dibawakan | Estimasi Durasi |
| :---: | :--- | :--- | :---: |
| **Anggota 1** | **Antonius Rimba Adiprihartanto** (`245314036`) | Babak 1 *(Hook Masalah & Pembukaan)* + Babak 2 *(Latar Belakang & Urgensi)* | ± 1 mnt 45 dtk |
| **Anggota 2** | **Yohanes Paskalis Rafllyno** (`245314038`) | Babak 3 *(Penjelasan Aplikasi SPCT AIoT, Segmen Video Animasi)* | ± 1 mnt 45 dtk |
| **Anggota 3** | **Bintang Adistya Saputra** (`245314039`) | Babak 4 Skenario A, B, & C *(Demo Masuk, Parkir Valid, & Deteksi Anomali)* | ± 1 mnt 45 dtk |
| **Anggota 4** | **Ignatius Farrel Aditya Pratama** (`245314037`) | Babak 4 Skenario D & E *(Demo Keluar/QRIS & Manajer)* + Babak 5 & Babak 6 | ± 2 mnt 30 dtk |

> **Catatan:** Pembagian pembicara bisa diubah jika tim ingin bertukar urutan. Saat perkenalan di Babak 1, tiap anggota sebaiknya menyebutkan nama dan NIM secara bergantian, atau tampil lewat teks *lower-third* di layar.

---

## BABAK 1: HOOK PEMBUKA & PENGENALAN TIM *(0:00 – 0:45)*
**Narator:** Anggota 1, *Antonius Rimba Adiprihartanto (`245314036`)* *(ditambah perkenalan singkat seluruh anggota)*

### 1.1 Cold-Open Hook: Masalah Parkir Konvensional *(0:00 – 0:18)*
- **Visual / Shot:** Cuplikan cepat (*B-roll* atau animasi pembuka gelap) suasana parkir *basement* konvensional: mobil berputar mencari slot kosong, lampu rem menyala berderet, tangan mengambil karcis kertas di gerbang, dan ilustrasi asap knalpot/CO₂ yang menumpuk di ruang tertutup.
- **Narasi (VO):**
  > “Pernahkah Anda berputar-putar di *basement* sampai sepuluh menit hanya untuk mencari satu slot parkir kosong? *[jeda singkat]* Di gerbang masuk, antrean karcis kertas ikut memanjang. Sementara di dalam, mesin mobil terus menyala dan asap knalpot menumpuk di ruang tertutup. *[jeda]* Kenapa pengelolaan parkir masih berjalan manual seperti itu, padahal kamera AI dan sensor IoT sudah bisa menangani prosesnya dari gerbang masuk sampai keluar?”

### 1.2 Pengenalan Tim & Kalimat Pembuka *(0:18 – 0:45)*
- **Visual / Shot:** Transisi bersih ke *Title Card* resmi **SPCT AIoT** (logo + *tagline*), lalu keempat anggota tim tampil di depan kamera (atau *grid* perkenalan dengan *lower-third* Nama & NIM).
- **Narasi (VO):**
  > “Halo, salam sejahtera untuk kita semua. Kami dari Program Studi Informatika, Fakultas Sains dan Teknologi, Universitas Sanata Dharma Yogyakarta. Perkenalkan, saya **Antonius Rimba Adiprihartanto**, NIM `245314036`...”
  > *(Dilanjutkan bergantian singkat 3–4 detik per anggota:)*
  > - **Anggota 2:** “Saya **Yohanes Paskalis Rafllyno**, NIM `245314038`.”
  > - **Anggota 3:** “Saya **Bintang Adistya Saputra**, NIM `245314039`.”
  > - **Anggota 4:** “Dan saya **Ignatius Farrel Aditya Pratama**, NIM `245314037`.”
  > - **Anggota 1 (menyambung):** “Di video ini, kami akan menjelaskan konsep, arsitektur, sekaligus mendemonstrasikan langsung sistem yang kami bangun: **Sistem Parkir Cerdas Terintegrasi Berbasis AIoT**, atau **SPCT AIoT**.”

---

## BABAK 2: LATAR BELAKANG & URGENSI PERMASALAHAN *(0:45 – 1:45)*
**Narator:** Anggota 1, *Antonius Rimba Adiprihartanto (`245314036`)*

- **Visual / Shot:** Infografis ringan atau animasi 5 poin masalah PIECES muncul satu per satu di sisi layar (ikon jam & BBM, ikon asap CO₂/PM 2.5, ikon limbah karcis kertas, ikon denah tanda tanya/salah parkir, ikon antrean gerbang tunai).
- **Narasi (VO):**
  > “Kami merancang **SPCT AIoT** dari masalah yang sering ditemui di parkiran gedung bertingkat dengan lalu lintas padat, seperti rumah sakit, pusat perbelanjaan, dan gedung perkantoran.
  >
  > Lewat analisis kerangka kerja **PIECES**, kami memetakan lima persoalan utama pada parkir konvensional.
  >
  > Pertama, pengendara membuang waktu dan bahan bakar karena harus berkeliling mencari slot kosong tanpa informasi real-time.
  >
  > Kedua, mesin yang terus menyala di ruang tertutup menghasilkan akumulasi gas buang **karbon dioksida (CO₂)** dan partikel berbahaya **PM 2.5**.
  >
  > Ketiga, pemakaian karcis kertas atau termal menghasilkan limbah setiap hari, menambah biaya cetak, dan berisiko denda saat karcis hilang.
  >
  > Keempat, pengelola tidak punya data okupansi per slot secara akurat, sehingga pelanggaran salah parkir sulit terdeteksi dan kerap memicu antrean berantai.
  >
  > Kelima, verifikasi manual serta transaksi tunai sering menimbulkan penumpukan antrean di gerbang keluar.
  >
  > Karena itulah dibutuhkan sistem parkir tanpa karcis kertas yang status tiap petaknya bisa dipantau langsung, sekaligus menghitung dampak pengurangan emisinya. Untuk melihat bagaimana **SPCT AIoT** bekerja di balik layar, rekan saya **Rafllyno** akan menjelaskannya lewat animasi arsitektur berikut.”

---

## BABAK 3: PENJELASAN APLIKASI SPCT AIoT *(SEGMEN VIDEO ANIMASI)* *(1:45 – 3:30)*
**Narator:** Anggota 2, *Yohanes Paskalis Rafllyno (`245314038`)*

### Adegan 3.1: 3 Pilar Teknologi AIoT *(1:45 – 2:15)*
- **Visual / Animasi:** Layar *Dark Slate* (`#0b1220`) menampilkan 3 blok besar menyala bergantian: **Edge AI** *(Amber, ikon mata/kamera)*, **Central Server & Aplikasi** *(Emerald, ikon otak/server)*, dan **IoT Controller ESP32** *(Cyan/Ungu, ikon mikrokontroler/sensor)*.
- **Narasi (VO):**
  > “Terima kasih, Rimba. Secara arsitektur, **SPCT AIoT** menggabungkan tiga komponen utama yang bekerja seperti mata, otak, serta saraf dan otot pada tubuh manusia.
  >
  > Bagian pertama adalah **Edge AI Computer Vision** sebagai mata sistem. Deteksi dan pembacaan plat nomor dengan **YOLOv11s** dan **TrOCR** berjalan langsung di perangkat **Edge Node ber-GPU** pada gerbang. Dengan begitu, pembacaan plat selesai di bawah satu detik, lalu lintas jaringan tetap hemat, dan Server Pusat tidak perlu dibebani GPU.
  >
  > Bagian kedua adalah **Central Server dan Aplikasi Monitoring** sebagai otak sistem. Dibangun di atas **Java Spring Boot** dan **PostgreSQL**, bagian ini mengatur alokasi rute, transaksi, layar Kiosk pengendara, serta *Command Center* untuk Petugas dan Manajer.
  >
  > Bagian ketiga adalah **IoT Controller berbasis ESP32** sebagai saraf dan otot di lapangan. Perangkat ini membaca sensor ultrasonik **HC-SR04** dan tombol gerbang, lalu mengendalikan **12 LED indikator slot**, **4 palang servo**, serta **4 layar OLED** lewat protokol **MQTT**.”

### Adegan 3.2: Animasi Alur Paket Data End-to-End *(2:15 – 3:00)*
- **Visual / Animasi:** Diagram arsitektur interaktif dengan garis sinyal bercahaya bergerak mengikuti perjalanan 1 mobil animasi dari gerbang masuk → slot → gerbang keluar.
- **Narasi (VO):**
  > “Berikut alur kerja datanya dari gerbang masuk sampai keluar.
  >
  > Ketika kendaraan berhenti di gerbang masuk dan tombol ditekan, kamera mengambil gambar plat nomor. **Edge AI Microservice** di port `5001` langsung mendeteksi kotak plat dengan **YOLOv11s**, membaca teksnya memakai **TrOCR**, lalu memvalidasinya menggunakan pola **Regex TNKB Indonesia**.
  >
  > Plat yang terbaca dikirim lewat REST API ke **Central Server Spring Boot** pada port `8081`. Server segera mencari slot kosong terdekat, menghitung rutenya dengan **algoritma Graf A-Star**, lalu mengubah status slot itu menjadi *Dipesan*.
  >
  > Pada saat yang sama, server mengirim peta rute panah hijau ke **Terminal Kiosk Masuk** dan meneruskan perintah lewat **Broker MQTT Mosquitto** ke **ESP32**. Lampu **LED slot pun menyala kuning** dan **palang servo masuk terbuka**.
  >
  > Saat kendaraan tiba di petak parkir, sensor ultrasonik mengirim telemetri setiap **500 milidetik**. Jika parkir sesuai alokasi, LED berubah menjadi **hijau**. Sebaliknya, bila kendaraan menyerobot slot kosong tanpa alokasi, LED langsung **berkedip merah** dan peringatan terkirim lewat **WebSocket** ke Dashboard Petugas.
  >
  > Di gerbang keluar, sistem kembali membaca plat nomor, menghitung durasi serta tarif otomatis, termasuk membebaskan biaya untuk **Grace Period di bawah 10 menit**. Untuk transaksi berbayar, sistem menampilkan **QR Code QRIS** serentak di Kiosk, layar **OLED fisik**, dan Dashboard Petugas. Pengendara bisa melunasinya via **Midtrans Sandbox**, **Scan HP**, atau **Tap E-Money** sampai palang keluar terbuka.”

### Adegan 3.3: Kartu Ringkas Tech Stack *(3:00 – 3:20)*
- **Visual / Animasi:** Muncul 4 *overlay card* rapi (*Edge AI*, *Backend & DB*, *IoT Hardware*, *Frontend Web & Kiosk*) beserta badge teknologi tanpa teks menumpuk.
- **Narasi (VO):**
  > “Untuk menjalankan alur tersebut, kami memadukan beberapa teknologi: **Python, PyTorch, YOLOv11s, dan TrOCR** pada Edge AI; **Java Spring Boot, PostgreSQL, Eclipse Paho MQTT, OpenPDF, JFreeChart, dan Apache POI** di Server Pusat; **ESP32, Mosquitto, HC-SR04, Shift Register 74HC595N, Servo SG90, dan OLED SSD1306** untuk perangkat keras; serta **React 19, Vite, dan Tailwind CSS** berstandar aksesibilitas **WCAG 2.1 AA** pada antarmuka Web dan Kiosk.”

### Adegan 3.4: Transisi Animasi ke Demo Nyata *(3:20 – 3:30)*
- **Visual / Animasi:** *Zoom-in* pada animasi denah 4 slot diorama (`B1-01`, `B1-02`, `M1-01`, `M1-02`), lalu *fade/morph transition* langsung ke rekaman kamera nyata diorama fisik di atas meja.
- **Narasi (VO):**
  > “Sistem ini juga menyediakan dua mode operasi: mode **FULL_APP** berkapasitas 96 slot di 3 lantai, dan mode **IOT_DIORAMA** yang terhubung langsung ke 4 slot fisik. Selanjutnya, rekan saya **Bintang** akan mendemonstrasikan mekanismenya langsung pada diorama.”

---

## BABAK 4: SIMULASI & DEMONSTRASI END-TO-END *(3:30 – 6:15)*
> **Format Visual Utama:** **Split-Screen** *(60% kamera menyorot diorama fisik ESP32 + 40% rekaman layar Kiosk/Web dalam Dark Mode 1920×1080)*.

### Bagian 1 Demo: Skenario A, B, & C *(3:30 – 5:15)*
**Narator:** Anggota 3, *Bintang Adistya Saputra (`245314039`)*

#### Skenario A: Gerbang Masuk & Edge ALPR *(3:30 – 4:05)*
- **Cue Aksi Diorama & Layar:**
  1. Letakkan mobil miniatur di depan Gate 1 (Masuk Mobil), arahkan plat ke kamera Edge ALPR.
  2. Tekan **Push Button Gate 1** → perlihatkan Kiosk Masuk (`AllocatingSlotPage` → `NavigationPage` rute A\*), Servo Gate 1 terbuka, OLED Ch 0 terupdate, dan LED slot `B1-01` menyala **KUNING**.
- **Narasi (VO):**
  > “Terima kasih, Rafllyno. Saat ini kita memakai mode **IOT_DIORAMA** dengan 4 slot fisik aktif: dua slot mobil dan dua slot motor.
  >
  > Pada skenario pertama, sebuah mobil berhenti di Gerbang Masuk dan menekan tombol fisik gerbang. *[cue: tekan tombol Gate 1]*
  >
  > Lihat di layar Kiosk: kamera Edge AI membaca plat nomor dalam waktu kurang dari satu detik. Sistem langsung memilih petak terdekat, yaitu slot **B1-01**, lalu menampilkan **rute panah hijau Graf A-Star** di Kiosk beserta informasi slot di layar **OLED fisik**. Di saat bersamaan, **palang servo masuk terbuka** selama lima detik dan **LED pada slot B1-01 menyala kuning** sebagai tanda sedang dipesan.”

#### Skenario B: Parkir Valid & Sinkronisasi Sensor IoT *(4:05 – 4:35)*
- **Cue Aksi Diorama & Layar:**
  1. Jalankan mobil miniatur masuk ke petak `B1-01` (di depan sensor HC-SR04 `< 6 cm`).
  2. *Close-up* singkat LED berubah **KUNING → HIJAU**, sambil layar sebelah kanan menampilkan Peta Slot Live Dashboard Petugas berubah menjadi *Terisi* tanpa *refresh*.
- **Narasi (VO):**
  > “Berikutnya pada skenario kedua, pengemudi mengikuti rute di layar lalu memarkirkan mobil tepat di slot **B1-01**. *[cue: masukkan mobil ke B1-01]*
  >
  > Begitu sensor ultrasonik **HC-SR04** mendeteksi jarak mobil di bawah enam sentimeter, **LED slot langsung berubah dari kuning menjadi hijau** sebagai tanda parkir valid. Di **Live Dashboard Petugas** sebelah kanan, status petak **B1-01** juga otomatis ikut berubah lewat WebSocket tanpa perlu memuat ulang halaman.”

#### Skenario C: Deteksi Anomali Salah Parkir & Tombol Tangani *(4:35 – 5:15)*
- **Cue Aksi Diorama & Layar:**
  1. Letakkan mobil kedua langsung ke slot `B1-02` (berstatus KOSONG tanpa melalui gerbang/alokasi).
  2. *Close-up* LED `B1-02` menyala **MERAH KEDIP** + sorotan merah Anomali di Live Dashboard Petugas.
  3. Klik petak `B1-02` → tampil **Modal Kamera Pemantau** → klik tombol **`Tangani →`** → halaman berpindah ke `AnomalyLogsPage` → klik Selesai/Validasi.
- **Narasi (VO):**
  > “Sekarang bagaimana kalau ada pengendara yang melanggar aturan dan langsung masuk ke slot kosong tanpa alokasi? Itu yang kita uji di skenario ketiga. *[cue: taruh mobil langsung di B1-02]*
  >
  > Begitu sensor menangkap objek tanpa alokasi di slot **B1-02**, **LED langsung berkedip merah** dan peringatan anomali muncul di Dashboard Petugas.
  >
  > Petugas bisa mengklik petak yang bermasalah untuk membuka **Modal Kamera Pemantau** dan mengecek kondisi fisik di lapangan. Pada slot yang berstatus anomali, tersedia tombol **‘Tangani’** yang langsung mengarahkan petugas ke halaman **Log Anomali** untuk mencatat penanganan dan menandai kasusnya selesai.
  >
  > Untuk proses keluar, pembayaran nirkontak, dan pemantauan di sisi Manajer, demonstrasi akan dilanjutkan oleh **Farrel**.”

---

### Bagian 2 Demo: Skenario D & E *(5:15 – 6:15)*
**Narator:** Anggota 4, *Ignatius Farrel Aditya Pratama (`245314037`)*

#### Skenario D: Gerbang Keluar & Pembayaran Nirkontak (QRIS, OLED & E-Money) *(5:15 – 5:55)*
- **Cue Aksi Diorama & Layar:**
  1. Pindahkan mobil dari `B1-01` ke Gate 3 (Keluar Mobil) dan tekan **Push Button Gate 3**.
  2. *Close-up* layar **OLED fisik** menampilkan **QR Code** tajam, sambil layar sebelah kanan menunjukkan `ExitPaymentPage` (QRIS + opsi *"Atau Tempelkan Kartu"*).
  3. Lakukan pembayaran via **Scan HP (`/p/{code}`)** atau **Midtrans Sandbox** (atau tunjukkan tap **E-Money** → layar `TRANSAKSI BERHASIL`, dan jika sempat sebutkan validasi `TRANSAKSI GAGAL · SALDO TIDAK MENCUKUPI`).
  4. Tunjukkan **Servo Gate 3 terbuka** dan **LED slot B1-01 padam (OFF)**.
- **Narasi (VO):**
  > “Terima kasih, Bintang. Pada skenario keempat, kendaraan dari slot **B1-01** menuju Gerbang Keluar lalu menekan tombol keluar. *[cue: tekan tombol Gate 3]*
  >
  > Kamera Edge ALPR kembali membaca plat nomor, mencocokkannya dengan transaksi aktif, lalu menghitung durasi dan tarif parkir. Jika durasi singkat di bawah sepuluh menit, biayanya otomatis gratis lewat fitur **Grace Period**.
  >
  > Untuk transaksi berbayar, sistem menampilkan **QR Code QRIS** serentak di tiga layar: **Kiosk Keluar**, **Dashboard Petugas**, dan langsung di **layar OLED fisik pada gerbang**. Pengendara cukup memindai QRIS lewat ponsel, atau menempelkan kartu **E-Money**. Jika saldo kartu kurang, palang tetap tertutup dan muncul peringatan *‘Saldo Tidak Mencukupi’*. *[cue: lakukan pelunasan QRIS/E-Money]*
  >
  > Begitu pembayaran lunas, Kiosk menampilkan **‘TRANSAKSI BERHASIL’**, **palang servo keluar terbuka**, dan lampu slot **B1-01** kembali padam.”

#### Skenario E: Dashboard Manajer, Eco-Metrics CO₂, & Laporan Resmi *(5:55 – 6:15)*
- **Cue Aksi Layar:** Tampilkan *screen recording* **Dashboard Manajemen** (`DashboardManagementPage`: Revenue, Okupansi 96 slot, Grafik Reduksi Emisi CO₂), lalu sekilas halaman `ReportsPage` dan tampilan hasil ekspor **PDF bergrafik** & **Excel (`.xlsx`)**.
- **Narasi (VO):**
  > “Terakhir pada skenario kelima, di sisi Manajemen, setiap transaksi lunas langsung masuk ke **Dashboard Manajer**. Dari halaman ini, manajer dapat melihat total pendapatan, okupansi riil dari **96 slot**, serta estimasi pengurangan emisi CO₂ pada panel **Eco-Metrics**. Laporan audit resminya juga bisa diunduh dalam format **PDF lengkap dengan grafik** maupun **Excel** dalam satu klik.”

---

## BABAK 5: KEUNGGULAN, PEMBEDA, & EFISIENSI SISTEM *(6:15 – 7:15)*
**Narator:** Anggota 4, *Ignatius Farrel Aditya Pratama (`245314037`)*

- **Visual / Shot:** Tampilkan **Tabel Perbandingan Grafis** yang rapi (*Parkir Konvensional* vs *Parkir Modern Umum* vs **SPCT AIoT**) dengan tanda centang hijau menyoroti 5 keunggulan utama.
- **Narasi (VO):**
  > “Dari demonstrasi tadi, terlihat hal-hal yang membedakan **SPCT AIoT** dari sistem parkir konvensional maupun sistem parkir modern yang umum dipakai sekarang.
  >
  > Kebanyakan sistem parkir modern masih berhenti di gerbang tiket otomatis atau penghitung kapasitas per lantai. Sementara **SPCT AIoT** menambahkan lima kemampuan inti dalam satu alur:
  >
  > Pertama, pembacaan plat dengan **Edge AI lokal** tanpa karcis kertas, sehingga latensi tetap rendah dan server pusat tidak terbebani GPU.
  > Kedua, panduan rute hingga ke **petak parkir spesifik** memakai **Graf A-Star**, digabung dengan deteksi **anomali salah parkir** dan verifikasi kamera per slot.
  > Ketiga, perhitungan pengurangan emisi CO₂ yang tercatat otomatis dari waktu tempuh nyata kendaraan.
  > Keempat, pilihan **pembayaran nirkontak beragam**, mulai dari Midtrans QRIS, Scan HP lokal, QR di OLED gerbang, hingga E-Money.
  > Dan kelima, antarmuka mode gelap-terang berstandar aksesibilitas **WCAG 2.1 AA** yang mendapat skor **99 hingga 100** pada audit Google Lighthouse.
  >
  > Pada gedung parkir skala nyata, waktu pencarian slot yang lebih singkat akan langsung mengurangi kepadatan di dalam basement, memangkas biaya cetak karcis, dan menekan penumpukan asap knalpot di ruang tertutup.”

---

## BABAK 6: KESIMPULAN & REKOMENDASI PENGEMBANGAN *(7:15 – 8:00)*
**Narator:** Anggota 4, *Ignatius Farrel Aditya Pratama (`245314037`)* *(bisa ditutup bersama keempat anggota di akhir)*

- **Visual / Shot:** Ringkasan 3 poin rekomendasi pengembangan muncul di layar, lalu ditutup tampilan keempat anggota tim (atau *Outro Card* logo **SPCT AIoT**, link repositori `github.com/RLNXZ00/SPCT-AIoT`, dan nama Universitas Sanata Dharma 2026).
- **Narasi (VO):**
  > “Sebagai penutup, **SPCT AIoT** menunjukkan bahwa gabungan **Edge AI Computer Vision**, **Server Pusat Spring Boot**, dan **IoT Controller ESP32** dapat menangani alur parkir ruang tertutup dari awal sampai akhir, mulai dari gerbang masuk, navigasi petak, pengawasan anomali, pembayaran nirkontak, hingga pelaporan manajemen.
  >
  > Untuk pengembangan ke skala komersial dan industri ke depan, kami mencatat tiga langkah lanjutan:
  > Pertama, beralih ke sensor ultrasonik atau radar kelas industri berbasis **LoRaWAN**, serta kamera IP RTSP multi-jalur yang tahan cuaca dan minim cahaya.
  > Kedua, menghubungkan *reader* fisik **NFC/RFID uang elektronik** dan mengaktifkan **Midtrans Production**.
  > Ketiga, menambah aplikasi *mobile* bagi pengunjung untuk *booking* slot serta klasifikasi jenis dan warna kendaraan secara otomatis.
  >
  > Sekian presentasi dan demonstrasi **SPCT AIoT** dari tim kami. Semoga rancangan ini bisa memberi gambaran solusi parkir yang lebih tertib dan mengurangi emisi kendaraan di area tertutup. Terima kasih atas perhatian Anda, sampai jumpa.”

---

## Checklist Singkat Persiapan Sebelum Rekaman
- [ ] Jalankan [mulai_server_pusat.bat](file:///d:/Perangkat%20Lunak/Sistem-Parkir-Cerdas-Terintegrasi-IoT/mulai_server_pusat.bat) di Laptop Server Pusat dan [alpr/jalankan_microservice_alpr.bat](file:///d:/Perangkat%20Lunak/Sistem-Parkir-Cerdas-Terintegrasi-IoT/alpr/jalankan_microservice_alpr.bat) di Laptop GPU.
- [ ] Aktifkan mode diorama & reset bersih: `.\iot-hardware-integrated\switch_mode.bat iot` lalu `.\iot-hardware-integrated\switch_mode.bat reset`.
- [ ] Setel tema **Dark Mode** pada Kiosk (`5174`) dan Dashboard Web (`5173`) dengan resolusi rekam layar `1920×1080`.
- [ ] Pastikan pencahayaan di area diorama cukup merata namun tidak terlalu silau agar warna **LED MKH** (Kuning/Hijau/Merah Kedip) dan **QR Code pada OLED** tertangkap jelas oleh kamera HP/DSLR.
