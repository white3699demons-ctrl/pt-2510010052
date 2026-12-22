#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;
const string BERKAS = "sinilai.txt";

struct Mahasiswa {
    string nama;
    string npm;
    double nilai_akhir;
    string huruf;
};

// Fungsi lama SiNilai v1.0.
int bacaJumlah(int sisa);
string bacaNama();
double bacaKomponen(string label);
void bacaData(string& nama, string& npm, double& kehadiran,
              double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan,
                        double uts, double uas);
string hurufMutu(double nilai_akhir);
void perbaruiPenghitung(char awal, int& jumlah_a, int& jumlah_b,
                        int& jumlah_c, int& jumlah_d, int& jumlah_e);
void cetakSebaran(int jumlah_a, int jumlah_b, int jumlah_c,
                  int jumlah_d, int jumlah_e);

// Fungsi SiNilai v1.0 yang mengolah struct.
Mahasiswa bacaMahasiswa();
void cetakBaris(Mahasiswa m);
double rerataKelas(const Mahasiswa daftar[], int jumlah);
int hitungLulus(const Mahasiswa daftar[], int jumlah);
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah);
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b);
void urutkanMenurun(Mahasiswa daftar[], int jumlah);
void cetakPeringkat(const Mahasiswa daftar[], int jumlah);
void hitungSebaran(const Mahasiswa daftar[], int jumlah,
                   int& a, int& b, int& c, int& d, int& e);

// Fungsi baru untuk menyimpan dan memuat daftar.
bool simpanDaftar(const Mahasiswa daftar[], int jumlah, string nama_berkas);
int muatDaftar(Mahasiswa daftar[], string nama_berkas);

int main() {
    cout << "=== SiNilai v1.1 ===\n";

    Mahasiswa daftar[MAKS];
    int jumlah_mahasiswa = muatDaftar(daftar, BERKAS);
    if (jumlah_mahasiswa > 0) {
        cout << "Dimuat " << jumlah_mahasiswa << " mahasiswa dari " << BERKAS << ".\n";
    } else {
        cout << BERKAS << " belum ada; mulai dari daftar kosong.\n";
    }

    int tambahan = bacaJumlah(MAKS - jumlah_mahasiswa);
    cout << fixed << setprecision(2);
    for (int i = 0; i < tambahan; i++) {
        cout << "\n--- Mahasiswa ke-" << i + 1 << " dari " << tambahan << " ---\n";
        daftar[jumlah_mahasiswa] = bacaMahasiswa();
        cetakBaris(daftar[jumlah_mahasiswa]);
        jumlah_mahasiswa++;
    }

    if (jumlah_mahasiswa == 0) {
        cout << "Belum ada data mahasiswa.\n";
        return 0;
    }

    urutkanMenurun(daftar, jumlah_mahasiswa);
    cetakPeringkat(daftar, jumlah_mahasiswa);

    int jumlah_lulus = hitungLulus(daftar, jumlah_mahasiswa);
    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;
    hitungSebaran(daftar, jumlah_mahasiswa, jumlah_a, jumlah_b,
                  jumlah_c, jumlah_d, jumlah_e);

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : " << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas : " << rerataKelas(daftar, jumlah_mahasiswa) << "\n";
    cout << "Tertinggi        : " << daftar[0].nama << " (" << daftar[0].nilai_akhir
         << ")\n";
    cetakSebaran(jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    if (simpanDaftar(daftar, jumlah_mahasiswa, BERKAS)) {
        cout << "\nTersimpan " << jumlah_mahasiswa << " mahasiswa ke " << BERKAS << ".\n";
    } else {
        cout << "\nGagal menyimpan ke " << BERKAS << ".\n";
    }
    return 0;
}

// Meminta jumlah mahasiswa tambahan, termasuk 0, sesuai kapasitas tersisa.
int bacaJumlah(int sisa) {
    int jumlah = -1;
    cout << "Tambah mahasiswa (0 sampai " << sisa << "): ";
    cin >> jumlah;
    while (cin.fail() || jumlah < 0 || jumlah > sisa) {
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Harus bilangan bulat 0 sampai " << sisa << ". Coba lagi: ";
        cin >> jumlah;
    }
    cin.ignore(1000, '\n');
    return jumlah;
}

string bacaNama() {
    string nama;
    bool nama_sah = false;

    do {
        cout << "Nama      : ";
        getline(cin, nama);

        bool ada_huruf = false;
        bool ada_angka = false;
        const int panjang_nama = static_cast<int>(nama.length());

        for (int i = 0; i < panjang_nama; ++i) {
            const unsigned char karakter =
                static_cast<unsigned char>(nama[i]);
            if (!isspace(karakter)) {
                ada_huruf = true;
            }
            if (isdigit(karakter)) {
                ada_angka = true;
            }
        }

        if (!ada_huruf) {
            cout << "Nama tidak boleh kosong.\n";
        } else if (ada_angka) {
            cout << "Nama tidak boleh mengandung angka.\n";
        } else {
            nama_sah = true;
        }
    } while (!nama_sah);

    bool awal_kata = true;
    const int panjang_nama = static_cast<int>(nama.length());
    for (int i = 0; i < panjang_nama; ++i) {
        const unsigned char karakter =
            static_cast<unsigned char>(nama[i]);
        if (isspace(karakter)) {
            awal_kata = true;
        } else if (awal_kata) {
            nama[i] = static_cast<char>(toupper(karakter));
            awal_kata = false;
        } else {
            nama[i] = static_cast<char>(tolower(karakter));
        }
    }

    return nama;
}

double bacaKomponen(string label) {
    double nilai = 0.0;

    cout << label;
    cin >> nilai;
    while (cin.fail() || nilai < 0.0 || nilai > 100.0) {
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Harus angka 0 sampai 100. ";
        cout << label;
        cin >> nilai;
    }
    return nilai;
}

void bacaData(string& nama, string& npm, double& kehadiran,
              double& mingguan, double& uts, double& uas) {
    nama = bacaNama();

    cout << "NPM       : ";
    getline(cin, npm);

    kehadiran = bacaKomponen("Kehadiran : ");
    mingguan = bacaKomponen("Mingguan  : ");
    uts = bacaKomponen("UTS       : ");
    uas = bacaKomponen("UAS       : ");
    cin.ignore(1000, '\n');
}

double hitungNilaiAkhir(double kehadiran, double mingguan,
                        double uts, double uas) {
    const double bobot_kehadiran = 0.10;
    const double bobot_mingguan = 0.45;
    const double bobot_uts = 0.25;
    const double bobot_uas = 0.20;

    return kehadiran * bobot_kehadiran
         + mingguan * bobot_mingguan
         + uts * bobot_uts
         + uas * bobot_uas;
}

string hurufMutu(double nilai_akhir) {
    if (nilai_akhir >= 80.0) {
        return "A";
    } else if (nilai_akhir >= 75.0) {
        return "B+";
    } else if (nilai_akhir >= 70.0) {
        return "B";
    } else if (nilai_akhir >= 65.0) {
        return "C+";
    } else if (nilai_akhir >= 60.0) {
        return "C";
    } else if (nilai_akhir >= 40.0) {
        return "D";
    }
    return "E";
}

void perbaruiPenghitung(char awal, int& jumlah_a, int& jumlah_b,
                        int& jumlah_c, int& jumlah_d, int& jumlah_e) {
    switch (awal) {
        case 'A':
            ++jumlah_a;
            break;
        case 'B':
            ++jumlah_b;
            break;
        case 'C':
            ++jumlah_c;
            break;
        case 'D':
            ++jumlah_d;
            break;
        case 'E':
            ++jumlah_e;
            break;
        default:
            break;
    }
}

Mahasiswa bacaMahasiswa() {
    Mahasiswa m{};
    double kehadiran = 0.0;
    double mingguan = 0.0;
    double uts = 0.0;
    double uas = 0.0;
    bacaData(m.nama, m.npm, kehadiran, mingguan, uts, uas);
    m.nilai_akhir = hitungNilaiAkhir(kehadiran, mingguan, uts, uas);
    m.huruf = hurufMutu(m.nilai_akhir);
    return m;
}

void cetakBaris(Mahasiswa m) {
    const bool lulus = m.nilai_akhir >= 60.0;
    cout << left << setw(22) << m.nama
         << right << setw(10) << m.nilai_akhir
         << "  " << left << setw(8) << m.huruf
         << (lulus ? "Lulus" : "Belum lulus") << '\n';
}

double rerataKelas(const Mahasiswa daftar[], int jumlah) {
    double total = 0.0;
    for (int i = 0; i < jumlah; i++) {
        total += daftar[i].nilai_akhir;
    }
    return total / jumlah;
}

int hitungLulus(const Mahasiswa daftar[], int jumlah) {
    int lulus = 0;
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nilai_akhir >= 60.0) {
            lulus++;
        }
    }
    return lulus;
}

int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah) {
    int tertinggi = mulai;
    for (int i = mulai + 1; i < jumlah; i++) {
        if (daftar[i].nilai_akhir > daftar[tertinggi].nilai_akhir) {
            tertinggi = i;
        }
    }
    return tertinggi;
}

void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b) {
    Mahasiswa sementara = a;
    a = b;
    b = sementara;
}

void urutkanMenurun(Mahasiswa daftar[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        int t = indeksTertinggi(daftar, i, jumlah);
        if (t != i) {
            tukarMahasiswa(daftar[i], daftar[t]);
        }
    }
}

void cetakPeringkat(const Mahasiswa daftar[], int jumlah) {
    cout << "\n=== Peringkat Kelas ===\n";
    for (int i = 0; i < jumlah; i++) {
        cout << right << setw(3) << i + 1 << ". "
             << daftar[i].npm << " "
             << left << setw(28) << daftar[i].nama
             << right << setw(9) << daftar[i].nilai_akhir
             << "  " << daftar[i].huruf << '\n';
    }
}

void hitungSebaran(const Mahasiswa daftar[], int jumlah,
                   int& a, int& b, int& c, int& d, int& e) {
    for (int i = 0; i < jumlah; i++) {
        perbaruiPenghitung(daftar[i].huruf[0], a, b, c, d, e);
    }
}

bool simpanDaftar(const Mahasiswa daftar[], int jumlah, string nama_berkas) {
    ofstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return false;
    }
    for (int i = 0; i < jumlah; i++) {
        berkas << daftar[i].npm << " " << daftar[i].nilai_akhir << " "
               << daftar[i].huruf << " " << daftar[i].nama << "\n";
    }
    berkas.close();
    return true;
}

int muatDaftar(Mahasiswa daftar[], string nama_berkas) {
    ifstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return 0;
    }
    int jumlah = 0;
    while (jumlah < MAKS && berkas >> daftar[jumlah].npm) {
        if (!(berkas >> daftar[jumlah].nilai_akhir >> daftar[jumlah].huruf)) {
            break;
        }
        berkas.ignore();
        getline(berkas, daftar[jumlah].nama);
        if (!daftar[jumlah].nama.empty()) {
            jumlah++;
        }
    }
    berkas.close();
    return jumlah;
}

void cetakSebaran(int jumlah_a, int jumlah_b, int jumlah_c,
                  int jumlah_d, int jumlah_e) {
    const int jumlah_per_huruf[] = {
        jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e
    };

    cout << "\nSebaran huruf mutu:\n";
    for (int i = 0; i < 5; ++i) {
        const char huruf = static_cast<char>('A' + i);
        const int banyak = jumlah_per_huruf[i];
        cout << huruf << " | ";
        for (int j = 1; j <= banyak; ++j) {
            cout << '#';
        }
        cout << ' ' << banyak << '\n';
    }
}
