// Import hook useLocation dan useNavigate dari react-router-dom untuk membaca parameter dan navigasi otomatis
import { useLocation, useNavigate } from 'react-router-dom';
// Import hook useEffect dan useState dari React untuk mengatur timer kembali dan hitung mundur real-time
import { useEffect, useState } from 'react';
// Import logo resmi Smart Parking
import logoSmartParking from '../assets/Logo.png';
// Import ikon vektor SVG standar tampilan display kiosk
import { AlertCircleIcon, WalletIcon } from '../components/KioskIcons';

// Durasi tampil pesan gagal (detik) sebelum layar otomatis kembali ke layar pembayaran / gerbang
const AUTO_RETURN_SECONDS = 15;

// Deklarasi fungsi komponen publik ExitFailedPage untuk menampilkan informasi transaksi keluar gagal (murni display TV tanpa tombol sentuh)
export default function ExitFailedPage() {
  // Mengakses state rute berisi payload respons backend, saldo e-wallet, durasi, dan plat terdeteksi
  const location = useLocation();
  // Inisialisasi fungsi navigasi rute react-router-dom
  const navigate = useNavigate();
  // Mengambil payload hasil transaksi gagal dari backend atau objek kosong sebagai fallback
  const data = location.state?.data || {};
  // Menentukan rute kembali sesuai kategori gerbang keluar (MOBIL atau MOTOR)
  const jalurKembali = location.state?.jenisKendaraan === 'MOTOR' ? '/exit/motor' : '/exit';
  // Penanda apakah layar gagal ini berasal dari sesi aktif ExitPaymentPage (agar kembali otomatis ke QRIS/Tap kartu)
  const fromExitPayment = Boolean(location.state?.fromExitPayment);

  // State hitung mundur real-time (15 -> 0 detik) selaras dengan bilah progres bawah
  const [secondsLeft, setSecondsLeft] = useState(AUTO_RETURN_SECONDS);

  // Mengekstrak total tagihan resmi dari backend secara aman
  const totalBiaya = data.totalBiaya !== undefined
    ? Number(data.totalBiaya)
    : (data.nominalTagihan !== undefined ? Number(data.nominalTagihan) : null);
  // Mengekstrak nominal saldo e-wallet yang digunakan pengguna saat transaksi gagal
  const saldoAnda = location.state?.saldo !== undefined ? Number(location.state.saldo) : null;
  // Menghitung selisih kekurangan saldo apabila kedua angka saldo dan total tagihan tersedia
  const kekuranganSaldo =
    totalBiaya !== null && saldoAnda !== null && Number.isFinite(totalBiaya) && Number.isFinite(saldoAnda)
      ? Math.max(0, totalBiaya - saldoAnda)
      : null;

  // Timer otomatis kembali ke layar pembayaran atau gerbang keluar setelah 15 detik tanpa interaksi sentuh
  useEffect(() => {
    const timer = setTimeout(() => {
      // Jika berasal dari sesi pembayaran aktif, kembalikan otomatis ke layar QRIS/Tap kartu tanpa perlu pindai ulang
      if (fromExitPayment) {
        navigate('/exit/payment', {
          replace: true,
          state: {
            session: location.state?.session || null,
            jenisKendaraan: location.state?.jenisKendaraan || 'MOBIL',
            durasiSimulasi: location.state?.durasiSimulasi,
            saldo: location.state?.saldo,
            handledFailEventId: location.state?.handledFailEventId || data?.eventId || null,
          },
        });
        return;
      }

      navigate(jalurKembali, { replace: true });
    }, AUTO_RETURN_SECONDS * 1000);

    // Perbarui angka hitung mundur setiap 1 detik
    const interval = setInterval(() => {
      setSecondsLeft((prev) => (prev > 1 ? prev - 1 : 0));
    }, 1000);

    return () => {
      clearTimeout(timer);
      clearInterval(interval);
    };
  }, [fromExitPayment, jalurKembali, location.state, data?.eventId, navigate]);

  return (
    <div className="min-h-screen w-screen overflow-y-auto flex flex-col items-center justify-center relative text-slate-100 select-none px-6 py-6">
      {/* Kartu informasi transaksi gagal murni display TV tanpa elemen tombol interaktif */}
      <main className="kiosk-surface relative z-10 w-full max-w-lg rounded-2xl p-7 sm:p-8 flex flex-col items-center text-center overflow-hidden">
        {/* Identitas brand & indikator status palang tetap tertutup */}
        <div className="flex items-center gap-2.5 mb-5">
          <img src={logoSmartParking} alt="Logo SPCT AIoT" width="28" height="28" className="w-7 h-7 object-contain" />
          <span className="inline-flex items-center gap-1.5 text-xs font-medium text-rose-400">
            <span className="w-1.5 h-1.5 rounded-full bg-rose-400" aria-hidden="true" />
            <span>Palang tetap tertutup</span>
          </span>
        </div>

        {/* Ikon peringatan kegagalan pembayaran */}
        <div className="w-16 h-16 rounded-2xl bg-rose-500/12 border border-rose-500/30 flex items-center justify-center mb-3.5">
          <AlertCircleIcon className="w-8 h-8 text-rose-400" />
        </div>

        {/* Judul tegas transaksi gagal beserta keterangan saldo tidak mencukupi */}
        <h1 className="text-3xl sm:text-4xl font-bold tracking-tight text-rose-400 uppercase">
          TRANSAKSI GAGAL
        </h1>
        <p className="mt-2 inline-flex items-center gap-2 text-sm font-semibold text-rose-200">
          <WalletIcon className="w-4 h-4 text-rose-400 shrink-0" />
          <span>Saldo tidak mencukupi</span>
        </p>
        <p className="text-xs sm:text-[13px] text-slate-300 mt-1.5 mb-5 max-w-sm leading-relaxed">
          {data.pesan || 'Saldo tidak mencukupi untuk menyelesaikan pembayaran parkir.'}
        </p>

        {/* Rincian plat nomor, total biaya, saldo Anda, kekurangan saldo, dan durasi */}
        <div className="w-full bg-[#0b1016] border border-white/[0.08] rounded-xl p-4 sm:p-5 flex flex-col items-center gap-3.5">
          <span className="text-xs font-medium text-slate-400">
            Plat Nomor Terdeteksi
          </span>
          <div className="bg-white/[0.03] border border-rose-500/30 rounded-lg px-6 py-2.5 w-full">
            <span className="font-mono text-2xl sm:text-3xl font-bold tracking-[0.16em] text-white">
              {data.platNomor || 'AB 1234 CD'}
            </span>
          </div>

          {/* Grid perbandingan nominal saldo, total tagihan, kekurangan saldo, dan durasi parkir */}
          <div className="w-full grid grid-cols-2 gap-2.5 pt-1 tabular-nums">
            <div className="bg-rose-500/[0.08] border border-rose-500/25 rounded-lg py-2.5 px-3 flex flex-col">
              <span className="text-[11px] font-medium text-rose-200/80">Total Biaya</span>
              <span className="font-mono text-sm font-bold text-rose-300 mt-0.5">
                {totalBiaya !== null ? `Rp ${totalBiaya.toLocaleString('id-ID')}` : '-'}
              </span>
            </div>

            <div className="bg-[#10151c] border border-white/[0.08] rounded-lg py-2.5 px-3 flex flex-col">
              <span className="text-[11px] font-medium text-slate-400">Saldo Anda</span>
              <span className="font-mono text-sm font-bold text-amber-300 mt-0.5">
                {saldoAnda !== null && Number.isFinite(saldoAnda)
                  ? `Rp ${saldoAnda.toLocaleString('id-ID')}`
                  : '-'}
              </span>
            </div>

            <div className="bg-rose-500/[0.12] border border-rose-500/30 rounded-lg py-2.5 px-3 flex flex-col">
              <span className="text-[11px] font-medium text-rose-200/90">Kekurangan Saldo</span>
              <span className="font-mono text-sm font-bold text-rose-200 mt-0.5">
                {kekuranganSaldo !== null ? `- Rp ${kekuranganSaldo.toLocaleString('id-ID')}` : '-'}
              </span>
            </div>

            <div className="bg-[#10151c] border border-white/[0.08] rounded-lg py-2.5 px-3 flex flex-col">
              <span className="text-[11px] font-medium text-slate-400">Durasi Parkir</span>
              <span className="font-mono text-sm font-bold text-slate-200 mt-0.5">
                {data.durasiJam !== undefined ? `${data.durasiJam} Jam` : '-'}
              </span>
            </div>
          </div>
        </div>

        {/* Instruksi teks informatif pasif (non-interaktif) bagi pengendara di gerbang keluar */}
        <div className="w-full mt-4 rounded-xl bg-amber-500/[0.08] border border-amber-500/25 px-4 py-3 text-xs text-amber-200/95 leading-relaxed">
          Silakan gunakan kartu E-Money lain, lakukan pembayaran melalui QRIS, atau hubungi petugas gerbang untuk bantuan.
        </div>

        {/* Bilah progres dan hitung mundur otomatis */}
        <div className="w-full mt-5 flex flex-col gap-2">
          <div className="w-full h-1.5 rounded-full bg-white/[0.07] overflow-hidden">
            <div className="h-full rounded-full bg-rose-500 animate-progress-15s" />
          </div>
          <span className="text-xs font-mono text-slate-400 tabular-nums">
            {fromExitPayment
              ? `Kembali ke layar pembayaran dalam ${secondsLeft} detik`
              : `Layar kembali otomatis dalam ${secondsLeft} detik`}
          </span>
        </div>
      </main>
    </div>
  );
}
