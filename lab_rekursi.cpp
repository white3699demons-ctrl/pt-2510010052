#include <iostream>
#include <string>
using namespace std;

int pangkat(int basis, int n);
bool palindrom(const string& s, int kiri, int kanan);
void hanoi(int n, char dari, char ke, char bantu, int& langkah);
int cariBiner(const int a[], int kiri, int kanan, int dicari);

int main() {
    int pilihan = 0;

    do {
        cout << "\n=== LABORATORIUM REKURSI ===\n";
        cout << "1. Pangkat\n";
        cout << "2. Palindrom\n";
        cout << "3. Menara Hanoi\n";
        cout << "4. Pencarian Biner\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        if (!(cin >> pilihan)) {
            cerr << "Masukan tidak valid.\n";
            return 1;
        }

        if (pilihan == 1) {
            int basis, n;
            cout << "Basis: ";
            cin >> basis;
            cout << "Pangkat (n >= 0): ";
            cin >> n;
            if (n < 0) {
                cout << "Pangkat harus >= 0.\n";
            } else {
                cout << basis << "^" << n << " = " << pangkat(basis, n) << "\n";
            }
        } else if (pilihan == 2) {
            string s;
            cout << "Teks: ";
            cin >> s;
            cout << s << (palindrom(s, 0, static_cast<int>(s.length()) - 1)
                          ? " adalah palindrom.\n" : " bukan palindrom.\n");
        } else if (pilihan == 3) {
            int n, langkah = 0;
            cout << "Banyak cakram (1 sampai 8): ";
            cin >> n;
            if (n < 1 || n > 8) {
                cout << "Jumlah cakram harus 1 sampai 8.\n";
            } else {
                hanoi(n, 'A', 'C', 'B', langkah);
                cout << "Total " << langkah << " langkah\n";
            }
        } else if (pilihan == 4) {
            const int data[] = {3, 8, 15, 21, 27, 34, 42, 50};
            const int jumlah = static_cast<int>(sizeof(data) / sizeof(data[0]));
            int dicari;
            cout << "Larik terurut: 3 8 15 21 27 34 42 50\n";
            cout << "Angka yang dicari: ";
            cin >> dicari;
            int indeks = cariBiner(data, 0, jumlah - 1, dicari);
            if (indeks == -1) {
                cout << dicari << " tidak ditemukan\n";
            } else {
                cout << dicari << " ada di indeks " << indeks << "\n";
            }
        } else if (pilihan != 0) {
            cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilihan != 0);

    return 0;
}

// Base case: basis^0 = 1. Recursive case: basis * basis^(n-1).
int pangkat(int basis, int n) {
    if (n == 0) {
        return 1;
    }
    return basis * pangkat(basis, n - 1);
}

// Base case: indeks bertemu/bersilang, atau karakter tidak sama.
// Recursive case: periksa bagian dalam string.
bool palindrom(const string& s, int kiri, int kanan) {
    if (kiri >= kanan) {
        return true;
    }
    if (s[kiri] != s[kanan]) {
        return false;
    }
    return palindrom(s, kiri + 1, kanan - 1);
}

// Base case n == 0: tidak ada cakram yang dipindahkan.
void hanoi(int n, char dari, char ke, char bantu, int& langkah) {
    if (n == 0) {
        return;
    }
    hanoi(n - 1, dari, bantu, ke, langkah);
    ++langkah;
    cout << "Langkah " << langkah << ": pindahkan cakram " << n
         << " dari " << dari << " ke " << ke << "\n";
    hanoi(n - 1, bantu, ke, dari, langkah);
}

// Larik wajib terurut naik. Rentang kosong berarti angka tidak ditemukan.
int cariBiner(const int a[], int kiri, int kanan, int dicari) {
    if (kiri > kanan) {
        return -1;
    }
    int tengah = kiri + (kanan - kiri) / 2;
    if (a[tengah] == dicari) {
        return tengah;
    }
    if (dicari < a[tengah]) {
        return cariBiner(a, kiri, tengah - 1, dicari);
    }
    return cariBiner(a, tengah + 1, kanan, dicari);
}
