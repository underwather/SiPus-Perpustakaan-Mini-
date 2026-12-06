// util.cpp - fungsi bantu: string, angka, dan tanggal
#include "sipus.h"
#include <cctype>
#include <cerrno>
#include <climits>
#include <cstdlib>
#include <iomanip>
#include <sstream>

const string NAMA_KATEGORI[JML_KATEGORI] = {
    "Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"};

const char* pesanStatus(Status s) {
    switch (s) {
        case STATUS_OK:      return "Berhasil.";
        case ERR_TANGGAL:    return "Tanggal tidak valid (atau sebelum tanggal pinjam).";
        case ERR_ANGGOTA:    return "Anggota tidak ditemukan.";
        case ERR_BUKU:       return "Buku tidak ditemukan.";
        case ERR_STOK:       return "Stok buku habis.";
        case ERR_BATAS:      return "Anggota sudah meminjam 3 buku (batas maksimum).";
        case ERR_TRANSAKSI:  return "Transaksi tidak ditemukan atau sudah selesai.";
    }
    return "Kesalahan tidak dikenal.";
}

string keHurufKecil(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); i++)
        r[i] = (char)tolower((unsigned char)r[i]);
    return r;
}

bool formatKodeValid(const string& s, const string& awalan) {
    if (s.size() != awalan.size() + 3) return false;
    if (s.compare(0, awalan.size(), awalan) != 0) return false;
    for (size_t i = awalan.size(); i < s.size(); i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

bool teksAman(const string& s) {
    if (s.empty()) return false;
    return s.find_first_of("|\r\n") == string::npos;
}

bool parseInt(const string& s, int& hasil) {
    if (s.empty()) return false;
    char* akhir = nullptr;
    errno = 0;
    long v = strtol(s.c_str(), &akhir, 10);
    if (*akhir != '\0' || errno == ERANGE || v < INT_MIN || v > INT_MAX)
        return false;
    hasil = (int)v;
    return true;
}

string potong(const string& s, size_t lebar) {
    if (s.size() <= lebar) return s;
    if (lebar <= 3) return s.substr(0, lebar);
    return s.substr(0, lebar - 3) + "...";
}

// ---------- Tanggal ----------
static bool kabisat(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

int hariDalamBulan(int bulan, int tahun) {
    static const int h[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan == 2 && kabisat(tahun)) return 29;
    return h[bulan - 1];
}

bool tanggalValid(const Tanggal& t) {
    if (t.tahun < 1900 || t.tahun > 2100) return false;
    if (t.bulan < 1 || t.bulan > 12) return false;
    return t.hari >= 1 && t.hari <= hariDalamBulan(t.bulan, t.tahun);
}

// Nomor hari berurutan (hari sejak 1970-01-01), algoritma days_from_civil.
static int serialHari(const Tanggal& t) {
    int y = t.tahun, m = t.bulan, d = t.hari;
    if (m <= 2) y--;
    int era = (y >= 0 ? y : y - 399) / 400;
    int yoe = y - era * 400;
    int doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

static Tanggal dariSerial(int z) {
    z += 719468;
    int era = (z >= 0 ? z : z - 146096) / 146097;
    int doe = z - era * 146097;
    int yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    int y = yoe + era * 400;
    int doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    int mp = (5 * doy + 2) / 153;
    int d = doy - (153 * mp + 2) / 5 + 1;
    int m = mp < 10 ? mp + 3 : mp - 9;
    Tanggal hasil = {d, m, y + (m <= 2 ? 1 : 0)};
    return hasil;
}

Tanggal tambahHari(const Tanggal& t, int n) { return dariSerial(serialHari(t) + n); }

int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return serialHari(akhir) - serialHari(awal);
}

string formatTanggal(const Tanggal& t) {
    ostringstream os;
    os << setfill('0') << setw(2) << t.hari << '/' << setw(2) << t.bulan << '/'
       << setw(4) << t.tahun;
    return os.str();
}
