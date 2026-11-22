# SiNilai v0.8 — P10 Larik

## Deklarasi AI
**Label AI 1**
- **Alat:** ChatGPT.
- **Untuk apa:** Membantu menyusun SiNilai v0.8 menggunakan larik sejajar, enam fungsi baru, validasi jumlah mahasiswa, pengurutan peringkat, dan laporan kelas.
- **Cara memeriksa:** Kode dikompilasi dengan `g++ -std=c++20 -Wall -Wextra -Wpedantic -g`, dijalankan menggunakan `contoh_masukan.txt`, output dicek untuk peringkat menurun dan pasangan nama/NPM/nilai/huruf yang tetap benar, serta diuji jumlah mahasiswa 0 dan 51.

## Berkas
- `sinilai_v08.cpp` — program SiNilai v0.8.
- `contoh_masukan.txt` — masukan uji enam mahasiswa dan beberapa input invalid.

## Build dan jalankan
```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -g sinilai_v08.cpp -o sinilai_v08
./sinilai_v08 < contoh_masukan.txt
```
