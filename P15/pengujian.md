# Pengujian Program Laundry Kiloan

## 1. Cucian Reguler
Input: nama Ahmad, berat 3 kg, layanan Reguler.
Perhitungan: 3 × Rp7.000 = Rp21.000.
Hasil yang diharapkan: transaksi tersimpan dengan biaya Rp21.000 dan status Proses.

## 2. Cucian Express
Input: nama Siti, berat 2 kg, layanan Express.
Perhitungan: 2 × Rp10.000 = Rp20.000.
Hasil yang diharapkan: transaksi tersimpan dengan biaya Rp20.000 dan status Proses.

## 3. Mengubah Status
Input: nomor nota yang terdaftar, lalu pilih status 2.
Hasil yang diharapkan: status transaksi berubah menjadi Selesai.

## 4. Nomor Nota Tidak Ditemukan
Input: nomor nota yang tidak terdaftar, misalnya 999.
Hasil yang diharapkan: program menampilkan pesan Data cucian tidak ditemukan.

## Pemeriksaan Tambahan
- Berat nol atau negatif harus ditolak.
- Nama kosong harus diminta ulang.
- Pilihan menu dan jenis layanan di luar pilihan harus ditangani.
- Saat belum ada transaksi, menu daftar, ubah status, dan rekap tidak boleh menyebabkan program gagal.
