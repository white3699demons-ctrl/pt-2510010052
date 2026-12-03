# Rancangan Top-Down — Perpustakaan Mini

## 1. Masalah dan Pengguna
Perpustakaan mini membutuhkan program terminal untuk mengelola daftar buku, peminjaman, pengembalian, pencarian judul, serta rekap ketersediaan. Pengguna adalah petugas perpustakaan. Program dinyatakan selesai jika menu dapat digunakan berulang, status buku berubah secara tepat, pencarian dan rekap menampilkan informasi benar, serta masukan salah ditangani dengan aman.

## 2. Data
Data menggunakan tiga larik sejajar dengan kapasitas tetap `MAKS_BUKU = 8`:
- `judul[]`: judul buku (string), tidak diubah.
- `pengarang[]`: nama pengarang (string), tidak diubah.
- `tersedia[]`: status ketersediaan (bool), berubah ketika buku dipinjam atau dikembalikan.
- `jumlah`: jumlah elemen aktif (8).

Tidak ada variabel global untuk data program; konstanta kapasitas adalah konstanta global.

## 3. Bagan Hierarki
```text
main
├── bacaBilangan
├── tampilkanDaftar
├── prosesPeminjaman
│   └── tampilkanDaftar
│       └── (perulangan pencetakan)
│   └── bacaBilangan
├── prosesPengembalian
│   └── tampilkanDaftar
│   └── bacaBilangan
├── cariBuku
│   └── cariIndeksBuku
└── cetakRekap
```
Bagan menggambarkan pemanggilan fungsi; `main` mengelola menu dan memanggil fungsi fitur.

## 4. Tabel Fungsi

| Fungsi | Tugas (satu kalimat) | Parameter / larik | Kembalian | Tahap |
|---|---|---|---|---|
| `bacaBilangan(pesan,bawah,atas)` | Membaca bilangan bulat dalam rentang yang ditentukan secara aman. | string const reference, batas integer | int | 2 |
| `tampilkanDaftar(judul,pengarang,tersedia,jumlah)` | Menampilkan seluruh buku beserta pengarang dan statusnya. | judul, pengarang, tersedia: `const`; jumlah | void | 2 |
| `prosesPeminjaman(judul,pengarang,tersedia,jumlah)` | Mengubah status buku terpilih menjadi dipinjam jika tersedia. | judul/pengarang `const`; tersedia mutable | void | 3 |
| `prosesPengembalian(judul,pengarang,tersedia,jumlah)` | Mengubah status buku terpilih menjadi tersedia jika sedang dipinjam. | judul/pengarang `const`; tersedia mutable | void | 3 |
| `cariIndeksBuku(judul,jumlah,kataKunci)` | Mengembalikan indeks judul yang sama persis atau -1 jika tidak ditemukan. | judul `const`; jumlah; kata kunci | int | 2 |
| `cariBuku(judul,pengarang,tersedia,jumlah)` | Menampilkan detail buku yang cocok dengan judul pencarian. | semua larik `const` | void | 3 |
| `cetakRekap(judul,tersedia,jumlah)` | Menampilkan status setiap buku dan jumlah tersedia serta dipinjam. | judul, tersedia `const` | void | 2 |

## 5. Rencana Tahap
1. **Kerangka:** deklarasi konstanta, larik, prototipe, menu `do-while`, dan stub seluruh fungsi; lakukan commit kerangka.
2. **Fungsi dasar:** rincikan pembacaan aman, daftar buku, pencarian indeks, dan rekap.
3. **Fitur transaksi:** rincikan pinjam, kembali, dan pencarian buku; kompilasi dan uji semua menu. Perbarui rancangan bila kode berubah.

## 6. Empat Uji
| No. | Masukan / tindakan | Hasil yang diharapkan |
|---|---|---|
| 1 | Pilih menu daftar buku (1). | Menampilkan 8 buku, pengarang, status awal Tersedia. |
| 2 | Pinjam buku nomor 1, lalu tampilkan daftar. | Peminjaman berhasil; Laskar Pelangi berstatus Dipinjam. |
| 3 | Kembalikan buku nomor 1, lalu rekap (5). | Status kembali Tersedia; rekap 8 tersedia dan 0 dipinjam. |
| 4 | Masukkan huruf pada prompt menu, lalu cari judul `Bumi`. | Input huruf ditolak dan diminta ulang; pencarian menemukan Bumi. |
