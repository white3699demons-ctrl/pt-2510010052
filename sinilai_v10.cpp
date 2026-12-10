#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;

struct Mahasiswa {
    string nama;
    string npm;
    double nilai_akhir;
    string huruf;
};

int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas);
string hurufMutu(double nilai_akhir);
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e);
void cetakBaris(Mahasiswa m);
void cetakSebaran(int a, int b, int c, int d, int e);

Mahasiswa bacaMahasiswa();
double rerataKelas(const Mahasiswa daftar[], int jumlah);
int hitungLulus(const Mahasiswa daftar[], int jumlah);
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah);
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b);
void urutkanMenurun(Mahasiswa daftar[], int jumlah);
void cetakPeringkat(const Mahasiswa daftar[], int jumlah);
void hitungSebaran(const Mahasiswa daftar[], int jumlah, int& a, int& b, int& c, int& d, int& e);

int main() {
    cout << "=== SiNilai v1.0 ===\n";
    const int jumlah_mahasiswa = bacaJumlah();
    cout << fixed << setprecision(2);
    Mahasiswa daftar[MAKS] = {};

    for (int i = 0; i < jumlah_mahasiswa; ++i) {
        cout << "\n--- Mahasiswa ke-" << i + 1 << " dari " << jumlah_mahasiswa << " ---\n";
        daftar[i] = bacaMahasiswa();
        cetakBaris(daftar[i]);
    }

    urutkanMenurun(daftar, jumlah_mahasiswa);
    cetakPeringkat(daftar, jumlah_mahasiswa);

    const int jumlah_lulus = hitungLulus(daftar, jumlah_mahasiswa);
    int jumlah_a = 0, jumlah_b = 0, jumlah_c = 0, jumlah_d = 0, jumlah_e = 0;
    hitungSebaran(daftar, jumlah_mahasiswa, jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    cout << "\n=== Laporan Kelas ===\n";
    cout << left << setw(22) << "Jumlah mahasiswa :" << jumlah_mahasiswa << '\n';
    cout << left << setw(22) << "Lulus            :" << jumlah_lulus << '\n';
    cout << left << setw(22) << "Belum lulus      :" << jumlah_mahasiswa - jumlah_lulus << '\n';
    cout << left << setw(22) << "Rata-rata kelas :" << rerataKelas(daftar, jumlah_mahasiswa) << '\n';
    cout << left << setw(22) << "Tertinggi        :" << daftar[0].nama << " (" << daftar[0].nilai_akhir << ")\n";
    cetakSebaran(jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);
    return 0;
}

int bacaJumlah() {
    int jumlah = 0;
    cout << "Jumlah mahasiswa (1 sampai " << MAKS << "): ";
    cin >> jumlah;
    while (cin.fail() || jumlah < 1 || jumlah > MAKS) {
        if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); cout << "Jumlah harus berupa angka. "; }
        else cout << "Jumlah harus 1 sampai " << MAKS << ". ";
        cout << "Coba lagi: "; cin >> jumlah;
    }
    cin.ignore(1000, '\n');
    return jumlah;
}
string bacaNama() {
    string nama; bool sah = false;
    do {
        cout << "Nama      : "; getline(cin, nama);
        bool ada = false, angka = false;
        for (char ch : nama) { const unsigned char c = static_cast<unsigned char>(ch); if (!isspace(c)) ada = true; if (isdigit(c)) angka = true; }
        if (!ada) cout << "Nama tidak boleh kosong.\n";
        else if (angka) cout << "Nama tidak boleh mengandung angka.\n";
        else sah = true;
    } while (!sah);
    bool awal = true;
    for (size_t i = 0; i < nama.size(); ++i) {
        const unsigned char c = static_cast<unsigned char>(nama[i]);
        if (isspace(c)) awal = true;
        else if (awal) { nama[i] = static_cast<char>(toupper(c)); awal = false; }
        else nama[i] = static_cast<char>(tolower(c));
    }
    return nama;
}
double bacaKomponen(string label) {
    double nilai = 0;
    cout << label; cin >> nilai;
    while (cin.fail() || nilai < 0 || nilai > 100) {
        if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); }
        cout << "Harus angka 0 sampai 100. " << label; cin >> nilai;
    }
    return nilai;
}
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas) {
    nama = bacaNama(); cout << "NPM       : "; getline(cin, npm);
    kehadiran = bacaKomponen("Kehadiran : "); mingguan = bacaKomponen("Mingguan  : ");
    uts = bacaKomponen("UTS       : "); uas = bacaKomponen("UAS       : "); cin.ignore(1000, '\n');
}
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas) {
    return kehadiran * 0.10 + mingguan * 0.45 + uts * 0.25 + uas * 0.20;
}
string hurufMutu(double nilai) {
    if (nilai >= 80) return "A";
    if (nilai >= 75) return "B+";
    if (nilai >= 70) return "B";
    if (nilai >= 65) return "C+";
    if (nilai >= 60) return "C";
    if (nilai >= 40) return "D";
    return "E";
}
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e) {
    switch (awal) { case 'A': ++a; break; case 'B': ++b; break; case 'C': ++c; break; case 'D': ++d; break; case 'E': ++e; break; default: break; }
}
void cetakBaris(Mahasiswa m) {
    cout << left << setw(22) << m.nama << right << setw(10) << m.nilai_akhir << "  " << left << setw(8) << m.huruf << (m.nilai_akhir >= 60.0 ? "Lulus" : "Belum lulus") << '\n';
}
void cetakSebaran(int a, int b, int c, int d, int e) {
    const int jumlah[] = {a, b, c, d, e}; cout << "\nSebaran huruf mutu:\n";
    for (int i = 0; i < 5; ++i) { cout << static_cast<char>('A' + i) << " | "; for (int j = 0; j < jumlah[i]; ++j) cout << '#'; cout << ' ' << jumlah[i] << '\n'; }
}

// TODO 1: membaca satu mahasiswa lalu mengembalikan satu struct.
Mahasiswa bacaMahasiswa() {
    Mahasiswa m = {};
    double kehadiran = 0, mingguan = 0, uts = 0, uas = 0;
    bacaData(m.nama, m.npm, kehadiran, mingguan, uts, uas);
    m.nilai_akhir = hitungNilaiAkhir(kehadiran, mingguan, uts, uas);
    m.huruf = hurufMutu(m.nilai_akhir);
    return m;
}

// TODO 2
double rerataKelas(const Mahasiswa daftar[], int jumlah) {
    double total = 0;
    for (int i = 0; i < jumlah; ++i) total += daftar[i].nilai_akhir;
    return total / jumlah;
}

// TODO 3
int hitungLulus(const Mahasiswa daftar[], int jumlah) {
    int lulus = 0;
    for (int i = 0; i < jumlah; ++i) if (daftar[i].nilai_akhir >= 60.0) ++lulus;
    return lulus;
}

// TODO 4
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah) {
    int tertinggi = mulai;
    for (int i = mulai + 1; i < jumlah; ++i)
        if (daftar[i].nilai_akhir > daftar[tertinggi].nilai_akhir) tertinggi = i;
    return tertinggi;
}

// Tukar satu kotak struct secara utuh.
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b) {
    Mahasiswa sementara = a;
    a = b;
    b = sementara;
}

// TODO 5: tepat satu tukarMahasiswa pada tiap putaran jika diperlukan.
void urutkanMenurun(Mahasiswa daftar[], int jumlah) {
    for (int i = 0; i < jumlah - 1; ++i) {
        const int t = indeksTertinggi(daftar, i, jumlah);
        if (t != i) tukarMahasiswa(daftar[i], daftar[t]);
    }
}

// TODO 6
void cetakPeringkat(const Mahasiswa daftar[], int jumlah) {
    cout << "\n=== Peringkat Kelas ===\n";
    for (int i = 0; i < jumlah; ++i)
        cout << right << setw(2) << i + 1 << ". " << daftar[i].npm << "  "
             << left << setw(20) << daftar[i].nama << right << setw(7)
             << daftar[i].nilai_akhir << "  " << daftar[i].huruf << '\n';
}

// TODO 7
void hitungSebaran(const Mahasiswa daftar[], int jumlah, int& a, int& b, int& c, int& d, int& e) {
    for (int i = 0; i < jumlah; ++i)
        perbaruiPenghitung(daftar[i].huruf[0], a, b, c, d, e);
}
