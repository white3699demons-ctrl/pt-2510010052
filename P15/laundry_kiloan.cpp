#include <iostream>
#include <limits>
#include <string>

using namespace std;

const int MAKS = 100;
const int TARIF_REGULER = 7000;
const int TARIF_EXPRESS = 10000;

struct Cucian {
    int nomor;
    string nama;
    double berat;
    int jenis;
    long long biaya;
    int status;
};

Cucian daftarCucian[MAKS];
int jumlahCucian = 0;
int nomorBerikutnya = 1;

void tampilkanMenu();
int bacaPilihan();
int bacaBilangan(const string &pesan);
double bacaBerat(const string &pesan);
void tambahCucian();
void bacaCucian(Cucian &data);
long long hitungBiaya(double berat, int jenis);
void simpanCucian(const Cucian &data);
void ubahStatus();
int cariCucian(int nomor);
void tampilkanDaftar();
void tampilkanDetail(const Cucian &data);
void tampilkanRekap();
string namaJenis(int jenis);
string namaStatus(int status);

int main() {
    int pilihan;

    do {
        tampilkanMenu();
        pilihan = bacaPilihan();

        switch (pilihan) {
            case 1:
                tambahCucian();
                break;
            case 2:
                ubahStatus();
                break;
            case 3:
                tampilkanDaftar();
                break;
            case 4:
                tampilkanRekap();
                break;
            case 5:
                cout << "\nTerima kasih telah menggunakan Program Laundry Kiloan.\n";
                break;
            default:
                cout << "\nPilihan tidak tersedia.\n";
        }
    } while (pilihan != 5);

    return 0;
}

void tampilkanMenu() {
    cout << "\n====================================\n";
    cout << "       SISTEM LAUNDRY KILOAN\n";
    cout << "====================================\n";
    cout << "1. Tambah cucian\n";
    cout << "2. Ubah status cucian\n";
    cout << "3. Tampilkan daftar cucian\n";
    cout << "4. Rekap pendapatan\n";
    cout << "5. Keluar\n";
    cout << "====================================\n";
}

int bacaPilihan() {
    return bacaBilangan("Masukkan pilihan: ");
}

int bacaBilangan(const string &pesan) {
    int nilai;

    while (true) {
        cout << pesan;
        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }

        cout << "Input harus berupa angka bulat.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double bacaBerat(const string &pesan) {
    double nilai;

    while (true) {
        cout << pesan;
        if (cin >> nilai && nilai > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }

        cout << "Berat harus berupa angka lebih dari 0.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void tambahCucian() {
    if (jumlahCucian >= MAKS) {
        cout << "\nPenyimpanan cucian sudah penuh.\n";
        return;
    }

    Cucian data{};
    bacaCucian(data);
    data.nomor = nomorBerikutnya++;
    data.biaya = hitungBiaya(data.berat, data.jenis);
    data.status = 1;
    simpanCucian(data);

    cout << "\nCucian berhasil ditambahkan.\n";
    tampilkanDetail(data);
}

void bacaCucian(Cucian &data) {
    cout << "\n--- INPUT DATA CUCIAN ---\n";
    cout << "Nama pelanggan: ";
    getline(cin, data.nama);

    while (data.nama.empty()) {
        cout << "Nama tidak boleh kosong: ";
        getline(cin, data.nama);
    }

    data.berat = bacaBerat("Berat cucian (kg): ");

    cout << "\nJenis layanan:\n";
    cout << "1. Reguler (Rp7.000/kg)\n";
    cout << "2. Express (Rp10.000/kg)\n";

    do {
        data.jenis = bacaBilangan("Pilih jenis layanan: ");
        if (data.jenis != 1 && data.jenis != 2) {
            cout << "Pilihan jenis layanan tidak valid.\n";
        }
    } while (data.jenis != 1 && data.jenis != 2);
}

long long hitungBiaya(double berat, int jenis) {
    const int tarif = (jenis == 1) ? TARIF_REGULER : TARIF_EXPRESS;
    return static_cast<long long>(berat * tarif + 0.5);
}

void simpanCucian(const Cucian &data) {
    daftarCucian[jumlahCucian] = data;
    jumlahCucian++;
}

void ubahStatus() {
    if (jumlahCucian == 0) {
        cout << "\nBelum ada data cucian.\n";
        return;
    }

    const int nomor = bacaBilangan("Masukkan nomor nota: ");
    const int indeks = cariCucian(nomor);

    if (indeks == -1) {
        cout << "\nData cucian tidak ditemukan.\n";
        return;
    }

    cout << "Status saat ini: " << namaStatus(daftarCucian[indeks].status) << '\n';
    cout << "1. Proses\n2. Selesai\n3. Diambil\n";

    int status;
    do {
        status = bacaBilangan("Pilih status baru: ");
        if (status < 1 || status > 3) {
            cout << "Status tidak valid.\n";
        }
    } while (status < 1 || status > 3);

    daftarCucian[indeks].status = status;
    cout << "Status berhasil diubah menjadi " << namaStatus(status) << ".\n";
}

int cariCucian(int nomor) {
    for (int i = 0; i < jumlahCucian; i++) {
        if (daftarCucian[i].nomor == nomor) {
            return i;
        }
    }
    return -1;
}

void tampilkanDaftar() {
    if (jumlahCucian == 0) {
        cout << "\nBelum ada data cucian.\n";
        return;
    }

    cout << "\n========== DAFTAR CUCIAN ==========\n";
    for (int i = 0; i < jumlahCucian; i++) {
        tampilkanDetail(daftarCucian[i]);
    }
}

void tampilkanDetail(const Cucian &data) {
    cout << "\n------------------------------------\n";
    cout << "Nomor nota : " << data.nomor << '\n';
    cout << "Nama       : " << data.nama << '\n';
    cout << "Berat      : " << data.berat << " kg\n";
    cout << "Layanan    : " << namaJenis(data.jenis) << '\n';
    cout << "Biaya      : Rp" << data.biaya << '\n';
    cout << "Status     : " << namaStatus(data.status) << '\n';
    cout << "------------------------------------\n";
}

void tampilkanRekap() {
    int proses = 0;
    int selesai = 0;
    int diambil = 0;
    long long pendapatan = 0;

    for (int i = 0; i < jumlahCucian; i++) {
        pendapatan += daftarCucian[i].biaya;

        switch (daftarCucian[i].status) {
            case 1: proses++; break;
            case 2: selesai++; break;
            case 3: diambil++; break;
            default: break;
        }
    }

    cout << "\n========== REKAP LAUNDRY ==========\n";
    cout << "Jumlah cucian : " << jumlahCucian << '\n';
    cout << "Status proses : " << proses << '\n';
    cout << "Status selesai: " << selesai << '\n';
    cout << "Sudah diambil : " << diambil << '\n';
    cout << "Total biaya   : Rp" << pendapatan << '\n';
    cout << "====================================\n";
}

string namaJenis(int jenis) {
    return (jenis == 1) ? "Reguler" : "Express";
}

string namaStatus(int status) {
    switch (status) {
        case 1: return "Proses";
        case 2: return "Selesai";
        case 3: return "Diambil";
        default: return "Tidak diketahui";
    }
}
