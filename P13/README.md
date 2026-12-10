# Tugas 13 – Struct (SiNilai v1.0)

Berkas `sinilai_v10.cpp` mengubah penyimpanan empat larik sejajar pada SiNilai v0.8 menjadi satu larik `Mahasiswa` berisi `nama`, `npm`, `nilai_akhir`, dan `huruf`.

## Deklarasi AI – Label AI 1
- **Alat:** ChatGPT.
- **Untuk apa:** Membantu menyusun/refactor kode C++ SiNilai v1.0 sesuai ketentuan Modul P13, serta menyusun deklarasi ini.
- **Cara memeriksanya:** Kompilasi dengan `g++ -std=c++20 -Wall -Wextra -Wpedantic -g sinilai_v10.cpp -o sinilai_v10`, jalankan memakai `contoh_masukan.txt`, lalu bandingkan keluaran dengan v0.8 menggunakan `diff`. Pastikan perbedaan hanya baris judul. Periksa juga tujuh fungsi TODO, `const` pada fungsi pembaca, satu `tukarMahasiswa` pada putaran selection sort, dan delapan fungsi lama tetap sama.

## Build dan uji
```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -g sinilai_v10.cpp -o sinilai_v10
./sinilai_v10 < contoh_masukan.txt
```
