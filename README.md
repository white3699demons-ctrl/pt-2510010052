# Praktikum P14 – SiNilai v1.1

**Nama:** Muhammad Nur Asikin  
**NPM:** 2510010052  
**Kelas:** 3A

## Deklarasi AI — Label AI 1
- **Alat:** ChatGPT (OpenAI).
- **Untuk apa:** Membantu menyusun dan meninjau implementasi penyimpanan/pemuatan data SiNilai v1.1, berkas masukan pengujian, dan dokumentasi.
- **Cara memeriksa:** Kode dikompilasi dengan `g++ -std=c++20 -Wall -Wextra -Wpedantic -g`; jalankan sesi pertama menggunakan `contoh_masukan.txt`, periksa enam baris `sinilai.txt`, lalu jalankan sesi kedua menggunakan `contoh_masukan_2.txt` dan pastikan laporan menunjukkan tujuh mahasiswa serta `sinilai.txt` berisi tujuh baris. Periksa juga isi berkas dengan editor teks.

## Build dan uji

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -g sinilai_v11.cpp -o sinilai_v11
./sinilai_v11 < contoh_masukan.txt
./sinilai_v11 < contoh_masukan_2.txt
```

Jalankan kedua sesi dari folder yang sama agar `sinilai.txt` yang dibuat pada sesi pertama dapat dimuat pada sesi kedua.
