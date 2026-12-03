#include <iostream>
#include <limits>
#include <string>
using namespace std;

const int MAKS_BUKU = 8;

int bacaBilangan(const string& pesan, int bawah, int atas);
void tampilkanDaftar(const string judul[], const string pengarang[],
                     const bool tersedia[], int jumlah);
void prosesPeminjaman(const string judul[], const string pengarang[],
                      bool tersedia[], int jumlah);
void prosesPengembalian(const string judul[], const string pengarang[],
                        bool tersedia[], int jumlah);
void cariBuku(const string judul[], const string pengarang[],
              const bool tersedia[], int jumlah);
void cetakRekap(const string judul[], const bool tersedia[], int jumlah);
int cariIndeksBuku(const string judul[], int jumlah, const string kataKunci);

int main() {
    string judul[MAKS_BUKU] = {
        "Laskar Pelangi", "Bumi", "Negeri 5 Menara", "Dilan 1990",
        "Atomic Habits", "Pulang", "Perahu Kertas", "Ronggeng Dukuh Paruk"
    };
    string pengarang[MAKS_BUKU] = {
        "Andrea Hirata", "Tere Liye", "Ahmad Fuadi", "Pidi Baiq",
        "James Clear", "Tere Liye", "Dee Lestari", "Ahmad Tohari"
    };
    bool tersedia[MAKS_BUKU] = {true, true, true, true, true, true, true, true};
    const int jumlah = 8;
    int pilihan = 0;

    do {
        cout << "\n=== PERPUSTAKAAN MINI ===\n"
             << "1. Daftar buku\n"
             << "2. Pinjam buku\n"
             << "3. Kembalikan buku\n"
             << "4. Cari buku\n"
             << "5. Rekap ketersediaan\n"
             << "0. Keluar\n";
        pilihan = bacaBilangan("Pilihan", 0, 5);

        switch (pilihan) {
            case 1:
                tampilkanDaftar(judul, pengarang, tersedia, jumlah);
                break;
            case 2:
                prosesPeminjaman(judul, pengarang, tersedia, jumlah);
                break;
            case 3:
                prosesPengembalian(judul, pengarang, tersedia, jumlah);
                break;
            case 4:
                cariBuku(judul, pengarang, tersedia, jumlah);
                break;
            case 5:
                cetakRekap(judul, tersedia, jumlah);
                break;
            case 0:
                cout << "Program selesai. Terima kasih.\n";
                break;
        }
    } while (pilihan != 0);

    return 0;
}

int bacaBilangan(const string& pesan, int bawah, int atas) {
    int nilai = 0;
    while (true) {
        cout << pesan << " (" << bawah << "-" << atas << "): ";
        if (cin >> nilai && nilai >= bawah && nilai <= atas) {
            return nilai;
        }
        cout << "Input tidak valid. Masukkan bilangan dalam rentang yang benar.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void tampilkanDaftar(const string judul[], const string pengarang[],
                     const bool tersedia[], int jumlah) {
    cout << "\n--- DAFTAR BUKU ---\n";
    for (int i = 0; i < jumlah; ++i) {
        cout << i + 1 << ". " << judul[i] << " | " << pengarang[i]
             << " | " << (tersedia[i] ? "Tersedia" : "Dipinjam") << '\n';
    }
}

void prosesPeminjaman(const string judul[], const string pengarang[],
                      bool tersedia[], int jumlah) {
    tampilkanDaftar(judul, pengarang, tersedia, jumlah);
    int nomor = bacaBilangan("Nomor buku yang dipinjam", 1, jumlah);
    int indeks = nomor - 1;
    if (!tersedia[indeks]) {
        cout << "Maaf, buku tersebut sedang dipinjam.\n";
        return;
    }
    tersedia[indeks] = false;
    cout << "Peminjaman berhasil: " << judul[indeks]
         << " oleh " << pengarang[indeks] << ".\n";
}

void prosesPengembalian(const string judul[], const string pengarang[],
                        bool tersedia[], int jumlah) {
    tampilkanDaftar(judul, pengarang, tersedia, jumlah);
    int nomor = bacaBilangan("Nomor buku yang dikembalikan", 1, jumlah);
    int indeks = nomor - 1;
    if (tersedia[indeks]) {
        cout << "Buku ini tidak tercatat sedang dipinjam.\n";
        return;
    }
    tersedia[indeks] = true;
    cout << "Pengembalian berhasil: " << judul[indeks]
         << " oleh " << pengarang[indeks] << ".\n";
}

int cariIndeksBuku(const string judul[], int jumlah, const string kataKunci) {
    for (int i = 0; i < jumlah; ++i) {
        if (judul[i] == kataKunci) {
            return i;
        }
    }
    return -1;
}

void cariBuku(const string judul[], const string pengarang[],
              const bool tersedia[], int jumlah) {
    cout << "Masukkan judul persis seperti pada daftar.\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string kataKunci;
    cout << "Judul: ";
    getline(cin, kataKunci);
    int indeks = cariIndeksBuku(judul, jumlah, kataKunci);
    if (indeks == -1) {
        cout << "Buku tidak ditemukan.\n";
        return;
    }
    cout << "Ditemukan: " << judul[indeks] << " | " << pengarang[indeks]
         << " | " << (tersedia[indeks] ? "Tersedia" : "Dipinjam") << '\n';
}

void cetakRekap(const string judul[], const bool tersedia[], int jumlah) {
    int jumlahTersedia = 0;
    int jumlahDipinjam = 0;
    cout << "\n--- REKAP KETERSEDIAAN ---\n";
    for (int i = 0; i < jumlah; ++i) {
        if (tersedia[i]) {
            ++jumlahTersedia;
        } else {
            ++jumlahDipinjam;
        }
        cout << judul[i] << ": " << (tersedia[i] ? "Tersedia" : "Dipinjam") << '\n';
    }
    cout << "Total buku: " << jumlah
         << "\nTersedia: " << jumlahTersedia
         << "\nDipinjam: " << jumlahDipinjam << '\n';
}
