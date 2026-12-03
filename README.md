# P12 — Laboratorium Rekursi

**Nama:** Muhammad Nur Asikin  
**NPM:** 2510010052  
**Kelas:** 3A

## Berkas
- `lab_rekursi.cpp`: program menu Laboratorium Rekursi.
- `contoh_masukan.txt`: contoh input untuk pengujian.

## Implementasi TODO
- `pangkat`: base case `n == 0`; recursive case `basis * pangkat(basis, n - 1)`.
- `palindrom`: base case `kiri >= kanan` (true) atau karakter ujung berbeda (false); recursive case memeriksa bagian dalam.
- `hanoi`: base case `n == 0`; dua pemanggilan rekursif mengapit perpindahan cakram.
- `cariBiner`: base case rentang kosong menghasilkan `-1`, atau elemen tengah cocok; recursive case mempersempit setengah rentang.

Keempat fungsi tersebut tidak menggunakan perulangan.

## Build dan uji
```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -g lab_rekursi.cpp -o lab_rekursi
./lab_rekursi < contoh_masukan.txt
```

## Deklarasi AI — Label AI 1
- **Alat:** ChatGPT (OpenAI).
- **Untuk apa:** Membantu menyusun implementasi rekursif fungsi `pangkat`, `palindrom`, `hanoi`, dan `cariBiner`, serta membuat dokumentasi pengujian.
- **Cara memeriksa:** Kompilasi menggunakan `-Wall -Wextra -Wpedantic`; uji pangkat `2^9 = 512` dan `5^0 = 1`, palindrom `katak` dan `kasur`, Hanoi 3 cakram menghasilkan 7 langkah dengan urutan sesuai modul, serta pencarian biner angka 27 di indeks 4 dan angka 30 tidak ditemukan. Periksa juga bahwa keempat fungsi tidak mengandung loop.
