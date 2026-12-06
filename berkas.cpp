// berkas.cpp - Penyimpanan data ke berkas teks (<fstream>) dan data contoh
#include "sipus.h"
#include <fstream>

// Memecah baris berformat "a|b|c" menjadi maks bagian; mengembalikan jumlah bagian.
static int pecah(const string& s, string out[], int maks) {
    int jumlah = 0;
    size_t awal = 0;
    while (jumlah < maks) {
        size_t p = s.find('|', awal);
        if (p == string::npos) {
            out[jumlah++] = s.substr(awal);
            break;
        }
        out[jumlah++] = s.substr(awal, p - awal);
        awal = p + 1;
    }
    return jumlah;
}

bool simpanData(const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t, const string& awalan) {
    ofstream fb(awalan + "_buku.txt"), fa(awalan + "_anggota.txt"),
        ft(awalan + "_transaksi.txt");
    if (!fb || !fa || !ft) return false;
    for (int i = 0; i < b.n; i++) {
        const Buku& x = b.data[i];
        fb << x.kode << '|' << x.judul << '|' << x.penulis << '|' << x.kategori
           << '|' << x.tahun << '|' << x.stok << '|' << x.totalDipinjam << '\n';
    }
    for (int i = 0; i < a.n; i++) {
        const Anggota& x = a.data[i];
        fa << x.id << '|' << x.nama << '|' << x.prodi << '|' << x.sedangPinjam << '\n';
    }
    for (int i = 0; i < t.n; i++) {
        const Transaksi& x = t.data[i];
        ft << x.nomor << '|' << x.idAnggota << '|' << x.kodeBuku << '|'
           << x.tglPinjam.hari << '|' << x.tglPinjam.bulan << '|' << x.tglPinjam.tahun
           << '|' << x.tglKembali.hari << '|' << x.tglKembali.bulan << '|'
           << x.tglKembali.tahun << '|' << (x.selesai ? 1 : 0) << '|' << x.denda << '\n';
    }
    return fb.good() && fa.good() && ft.good();
}

// Memuat data ke daftar yang sudah diinisialisasi. false bila berkas buku tidak ada.
bool muatData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
              const string& awalan) {
    ifstream fb(awalan + "_buku.txt");
    if (!fb) return false;
    string baris, f[12];
    while (getline(fb, baris)) {
        if (pecah(baris, f, 12) != 7) continue;
        Buku x;
        x.kode = f[0]; x.judul = f[1]; x.penulis = f[2];
        if (!parseInt(f[3], x.kategori) || !parseInt(f[4], x.tahun) ||
            !parseInt(f[5], x.stok) || !parseInt(f[6], x.totalDipinjam)) continue;
        tambahBuku(b, x); // tambahBuku memvalidasi setiap baris
    }
    ifstream fa(awalan + "_anggota.txt");
    while (fa && getline(fa, baris)) {
        if (pecah(baris, f, 12) != 4) continue;
        Anggota x;
        x.id = f[0]; x.nama = f[1]; x.prodi = f[2];
        if (!parseInt(f[3], x.sedangPinjam)) continue;
        tambahAnggota(a, x);
    }
    ifstream ft(awalan + "_transaksi.txt");
    while (ft && getline(ft, baris)) {
        if (pecah(baris, f, 12) != 11) continue;
        Transaksi x;
        int selesai = 0;
        x.idAnggota = f[1]; x.kodeBuku = f[2];
        if (!parseInt(f[0], x.nomor) || !parseInt(f[3], x.tglPinjam.hari) ||
            !parseInt(f[4], x.tglPinjam.bulan) || !parseInt(f[5], x.tglPinjam.tahun) ||
            !parseInt(f[6], x.tglKembali.hari) || !parseInt(f[7], x.tglKembali.bulan) ||
            !parseInt(f[8], x.tglKembali.tahun) || !parseInt(f[9], selesai) ||
            !parseInt(f[10], x.denda)) continue;
        x.selesai = (selesai == 1);
        tambahTransaksi(t, x);
    }
    return true;
}

// Data contoh untuk demo (6 buku > kapasitas awal 4, sehingga array membesar).
void isiDataContoh(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t) {
    tambahBuku(b, {"BK-001", "Algoritma dan Pemrograman", "Budi Santoso", 0, 2023, 3, 0});
    tambahBuku(b, {"BK-002", "Struktur Data dengan C++", "Wati Lestari", 0, 2024, 2, 0});
    tambahBuku(b, {"BK-003", "Dasar-dasar Basis Data", "Sari Dewi", 1, 2022, 2, 0});
    tambahBuku(b, {"BK-004", "Jaringan Komputer", "Andi Pratama", 2, 2021, 1, 0});
    tambahBuku(b, {"BK-005", "Kalkulus Dasar", "Rina Hartati", 3, 2020, 4, 0});
    tambahBuku(b, {"BK-006", "Panduan Menulis Ilmiah", "Dedi Kurniawan", 4, 2019, 2, 0});

    tambahAnggota(a, {"AG-001", "Ahmad Fauzi", "Teknik Informatika", 0});
    tambahAnggota(a, {"AG-002", "Siti Nurhaliza", "Sistem Informasi", 0});
    tambahAnggota(a, {"AG-003", "Rudi Hartono", "Teknik Informatika", 0});

    int nomor, d, tl;
    // Transaksi tepat waktu dan terlambat pada beberapa bulan di 2026
    pinjamBuku(t, b, a, "AG-001", "BK-001", {5, 1, 2026});
    nomor = t.data[t.n - 1].nomor;
    kembalikanBukuStatus(t, b, a, nomor, {10, 1, 2026}, d, tl);

    pinjamBuku(t, b, a, "AG-002", "BK-002", {3, 2, 2026});
    nomor = t.data[t.n - 1].nomor;
    kembalikanBukuStatus(t, b, a, nomor, {14, 2, 2026}, d, tl); // terlambat 4 hari

    pinjamBuku(t, b, a, "AG-001", "BK-003", {10, 3, 2026});
    nomor = t.data[t.n - 1].nomor;
    kembalikanBukuStatus(t, b, a, nomor, {15, 3, 2026}, d, tl);

    pinjamBuku(t, b, a, "AG-003", "BK-005", {1, 4, 2026});
    nomor = t.data[t.n - 1].nomor;
    kembalikanBukuStatus(t, b, a, nomor, {20, 4, 2026}, d, tl); // terlambat 12 hari

    pinjamBuku(t, b, a, "AG-002", "BK-001", {2, 11, 2026});  // masih dipinjam
    pinjamBuku(t, b, a, "AG-003", "BK-004", {3, 11, 2026});  // masih dipinjam
}
