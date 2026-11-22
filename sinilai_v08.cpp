#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;
int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas);
string hurufMutu(double nilai_akhir);
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e);
void cetakBaris(string nama, double nilai_akhir, string huruf, bool lulus);
void cetakSebaran(int a, int b, int c, int d, int e);
// Fungsi baru P10
 double rerataKelas(const double nilai_akhir[], int jumlah);
int hitungLulus(const double nilai_akhir[], int jumlah);
int indeksTertinggi(const double nilai_akhir[], int mulai, int jumlah);
void urutkanMenurun(string nama[], string npm[], double nilai_akhir[], string huruf[], int jumlah);
void cetakPeringkat(const string nama[], const string npm[], const double nilai_akhir[], const string huruf[], int jumlah);
void hitungSebaran(const string huruf[], int jumlah, int& a, int& b, int& c, int& d, int& e);
void tukarAngka(double& a, double& b);
void tukarTeks(string& a, string& b);

int main() {
    cout << "=== SiNilai v0.8 ===\n";
    const int jumlah_mahasiswa = bacaJumlah();
    cout << fixed << setprecision(2);
    string nama[MAKS], npm[MAKS], huruf[MAKS];
    double nilai_akhir[MAKS] = {};
    for (int i = 0; i < jumlah_mahasiswa; ++i) {
        double kehadiran = 0, mingguan = 0, uts = 0, uas = 0;
        cout << "\n--- Mahasiswa ke-" << i + 1 << " dari " << jumlah_mahasiswa << " ---\n";
        bacaData(nama[i], npm[i], kehadiran, mingguan, uts, uas);
        nilai_akhir[i] = hitungNilaiAkhir(kehadiran, mingguan, uts, uas);
        huruf[i] = hurufMutu(nilai_akhir[i]);
        cetakBaris(nama[i], nilai_akhir[i], huruf[i], nilai_akhir[i] >= 60.0);
    }
    urutkanMenurun(nama, npm, nilai_akhir, huruf, jumlah_mahasiswa);
    cetakPeringkat(nama, npm, nilai_akhir, huruf, jumlah_mahasiswa);
    const int jumlah_lulus = hitungLulus(nilai_akhir, jumlah_mahasiswa);
    int jumlah_a = 0, jumlah_b = 0, jumlah_c = 0, jumlah_d = 0, jumlah_e = 0;
    hitungSebaran(huruf, jumlah_mahasiswa, jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);
    cout << "\n=== Laporan Kelas ===\n";
    cout << left << setw(22) << "Jumlah mahasiswa :" << jumlah_mahasiswa << '\n';
    cout << left << setw(22) << "Lulus            :" << jumlah_lulus << '\n';
    cout << left << setw(22) << "Belum lulus      :" << jumlah_mahasiswa - jumlah_lulus << '\n';
    cout << left << setw(22) << "Rata-rata kelas :" << rerataKelas(nilai_akhir, jumlah_mahasiswa) << '\n';
    cout << left << setw(22) << "Tertinggi        :" << nama[0] << " (" << nilai_akhir[0] << ")\n";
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
void cetakBaris(string nama, double nilai, string huruf, bool lulus) {
    cout << left << setw(22) << nama << right << setw(10) << nilai << "  " << left << setw(8) << huruf << (lulus ? "Lulus" : "Belum lulus") << '\n';
}
void cetakSebaran(int a, int b, int c, int d, int e) {
    const int jumlah[] = {a, b, c, d, e}; cout << "\nSebaran huruf mutu:\n";
    for (int i = 0; i < 5; ++i) { cout << static_cast<char>('A' + i) << " | "; for (int j = 0; j < jumlah[i]; ++j) cout << '#'; cout << ' ' << jumlah[i] << '\n'; }
}
double rerataKelas(const double nilai[], int jumlah) { double total = 0; for (int i = 0; i < jumlah; ++i) total += nilai[i]; return total / jumlah; }
int hitungLulus(const double nilai[], int jumlah) { int lulus = 0; for (int i = 0; i < jumlah; ++i) if (nilai[i] >= 60.0) ++lulus; return lulus; }
int indeksTertinggi(const double nilai[], int mulai, int jumlah) { int tertinggi = mulai; for (int i = mulai + 1; i < jumlah; ++i) if (nilai[i] > nilai[tertinggi]) tertinggi = i; return tertinggi; }
void tukarAngka(double& a, double& b) { const double temp = a; a = b; b = temp; }
void tukarTeks(string& a, string& b) { const string temp = a; a = b; b = temp; }
void urutkanMenurun(string nama[], string npm[], double nilai[], string huruf[], int jumlah) {
    for (int i = 0; i < jumlah - 1; ++i) { const int t = indeksTertinggi(nilai, i, jumlah); if (t != i) { tukarAngka(nilai[i], nilai[t]); tukarTeks(nama[i], nama[t]); tukarTeks(npm[i], npm[t]); tukarTeks(huruf[i], huruf[t]); } }
}
void cetakPeringkat(const string nama[], const string npm[], const double nilai[], const string huruf[], int jumlah) {
    cout << "\n=== Peringkat Kelas ===\n";
    for (int i = 0; i < jumlah; ++i) cout << right << setw(2) << i + 1 << ". " << npm[i] << "  " << left << setw(20) << nama[i] << right << setw(7) << nilai[i] << "  " << huruf[i] << '\n';
}
void hitungSebaran(const string huruf[], int jumlah, int& a, int& b, int& c, int& d, int& e) {
    for (int i = 0; i < jumlah; ++i) perbaruiPenghitung(huruf[i][0], a, b, c, d, e);
}
