# Rancangan Tugas Besar – Laundry Kiloan

## 1. Masalah dan Pengguna
Program Laundry Kiloan membantu petugas mencatat cucian pelanggan, menghitung biaya, mengubah status pengerjaan, melihat daftar cucian, dan membuat rekap pendapatan.

Pengguna: petugas atau pemilik usaha laundry.

Fitur inti:
1. Menambahkan transaksi cucian.
2. Menghitung biaya berdasarkan berat dan layanan.
3. Mengubah status cucian.
4. Menampilkan seluruh data cucian.
5. Menampilkan rekap jumlah cucian dan pendapatan.

## 2. Ruang Struct dan Format Data
Program menggunakan `struct Cucian` dengan anggota:
- `nomor`: nomor nota.
- `nama`: nama pelanggan.
- `berat`: berat cucian dalam kilogram.
- `jenis`: 1 untuk Reguler, 2 untuk Express.
- `biaya`: biaya laundry.
- `status`: 1 Proses, 2 Selesai, 3 Diambil.

Tarif:
- Reguler: Rp7.000/kg.
- Express: Rp10.000/kg.

Kapasitas array: 100 transaksi. Pada versi fitur inti ini data disimpan sementara di memori dan belum dipertahankan setelah program ditutup.

## 3. Diagram Hierarki Fungsi
```text
main
├── tampilkanMenu
├── bacaPilihan
└── pilihan menu
    ├── tambahCucian
    │   ├── bacaCucian
    │   ├── hitungBiaya
    │   └── simpanCucian
    ├── ubahStatus
    │   └── cariCucian
    ├── tampilkanDaftar
    │   └── tampilkanDetail
    └── tampilkanRekap
```

## 4. Tabel Fungsi
| Fungsi | Tugas |
|---|---|
| `main` | Mengatur perulangan menu dan pilihan pengguna |
| `tampilkanMenu` | Menampilkan daftar menu |
| `bacaPilihan` | Membaca pilihan menu |
| `tambahCucian` | Mengelola penambahan transaksi |
| `bacaCucian` | Membaca nama, berat, dan jenis layanan |
| `hitungBiaya` | Menghitung biaya berdasarkan berat dan tarif |
| `simpanCucian` | Menyimpan transaksi ke array |
| `ubahStatus` | Mengubah status transaksi |
| `cariCucian` | Mencari transaksi berdasarkan nomor nota |
| `tampilkanDaftar` | Menampilkan seluruh transaksi |
| `tampilkanDetail` | Menampilkan rincian satu transaksi |
| `tampilkanRekap` | Menghitung jumlah transaksi per status dan total biaya |
| `bacaBilangan` | Membaca input bilangan bulat dengan validasi |
| `bacaBerat` | Membaca berat positif |
| `namaJenis` | Mengubah kode layanan menjadi teks |
| `namaStatus` | Mengubah kode status menjadi teks |

## 5. Rencana Pengerjaan Bertahap
1. Membuat `struct Cucian`, array, konstanta, dan menu.
2. Membuat penerimaan cucian serta perhitungan biaya.
3. Membuat pencarian nota dan perubahan status.
4. Membuat daftar transaksi dan rekap.
5. Menguji input normal dan input tidak valid, lalu memperbaiki program.

## 6. Empat Pengujian
| No. | Skenario | Hasil yang diharapkan |
|---|---|---|
| 1 | Reguler, 3 kg | Biaya Rp21.000 |
| 2 | Express, 2 kg | Biaya Rp20.000 |
| 3 | Ubah status nota yang ada menjadi Selesai | Status berubah menjadi Selesai |
| 4 | Cari nomor nota yang tidak ada | Muncul pesan data tidak ditemukan |
