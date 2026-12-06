// buku.cpp - Modul Buku (F1 kelola, F5 pencarian, F6 pengurutan)
#include "sipus.h"
#include <iomanip>
#include <iostream>

// ---------- Memori dinamis ----------
void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Buku[kapasitasAwal]();
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// ---------- F1: kelola buku ----------
static bool dataBukuValid(const string& judul, const string& penulis,
                          int kategori, int tahun, int stok) {
    return teksAman(judul) && teksAman(penulis) && kategori >= 0 &&
           kategori < JML_KATEGORI && tahun >= 1000 && tahun <= 2100 && stok >= 0;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!formatKodeValid(b.kode, "BK-")) return false;
    if (!dataBukuValid(b.judul, b.penulis, b.kategori, b.tahun, b.stok)) return false;
    if (b.totalDipinjam < 0) return false;
    if (cariKode(d, b.kode) != nullptr) return false; // kode harus unik
    pastikanKapasitas(d.data, d.n, d.kapasitas);      // membesar bila penuh
    d.data[d.n++] = b;
    return true;
}

bool ubahBuku(DaftarBuku& d, const string& kode, const string& judul,
              const string& penulis, int kategori, int tahun, int stok) {
    Buku* p = cariKode(d, kode);
    if (p == nullptr) return false;
    if (!dataBukuValid(judul, penulis, kategori, tahun, stok)) return false;
    p->judul = judul;
    p->penulis = penulis;
    p->kategori = kategori;
    p->tahun = tahun;
    p->stok = stok;
    return true;
}

bool hapusBuku(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) {
            for (int j = i; j < d.n - 1; j++) d.data[j] = d.data[j + 1];
            d.n--;
            return true;
        }
    }
    return false;
}

bool hapusBukuAman(DaftarBuku& d, const DaftarTransaksi& t, const string& kode) {
    for (int i = 0; i < t.n; i++)
        if (!t.data[i].selesai && t.data[i].kodeBuku == kode) return false;
    return hapusBuku(d, kode);
}

void tampilBuku(const DaftarBuku& d) {
    cout << left << setw(4) << "No" << setw(8) << "Kode" << setw(30) << "Judul"
         << setw(18) << "Penulis" << setw(13) << "Kategori" << setw(6) << "Thn"
         << setw(6) << "Stok" << "Dipinjam\n";
    cout << string(92, '-') << "\n";
    if (d.n == 0) cout << "(belum ada data buku)\n";
    for (int i = 0; i < d.n; i++) {
        const Buku& b = d.data[i];
        cout << left << setw(4) << i + 1 << setw(8) << b.kode << setw(30)
             << potong(b.judul, 28) << setw(18) << potong(b.penulis, 16)
             << setw(13) << NAMA_KATEGORI[b.kategori] << setw(6) << b.tahun
             << setw(6) << b.stok << b.totalDipinjam << "\n";
    }
}

// ---------- F5: pencarian ----------
Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) return &d.data[i];
    return nullptr;
}

const Buku* cariKodeKonst(const DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) return &d.data[i];
    return nullptr;
}

int cariJudul(const DaftarBuku& d, const string& kata) {
    string kunci = keHurufKecil(kata);
    int ditemukan = 0;
    for (int i = 0; i < d.n; i++) {
        if (keHurufKecil(d.data[i].judul).find(kunci) != string::npos) {
            const Buku& b = d.data[i];
            cout << "  " << b.kode << " | " << b.judul << " | " << b.penulis
                 << " | " << NAMA_KATEGORI[b.kategori] << " | stok " << b.stok << "\n";
            ditemukan++;
        }
    }
    return ditemukan;
}

// Binary search REKURSIF; array harus terurut menaik berdasarkan kode.
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode) {
    if (kiri > kanan) return -1;                    // basis: tidak ditemukan
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah;    // basis: ketemu
    if (kode < arr[tengah].kode)
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

int cariKodeBiner(DaftarBuku& d, const string& kode) {
    urutkanKode(d); // syarat binary search
    return binarySearchKode(d.data, 0, d.n - 1, kode);
}

// ---------- F6: pengurutan manual (selection sort, menukar record utuh) ----------
typedef bool (*Pembanding)(const Buku&, const Buku&); // true jika a harus sebelum b

static void urutkan(DaftarBuku& d, Pembanding sebelum) {
    for (int i = 0; i < d.n - 1; i++) {
        int terpilih = i;
        for (int j = i + 1; j < d.n; j++)
            if (sebelum(d.data[j], d.data[terpilih])) terpilih = j;
        if (terpilih != i) {
            Buku tmp = d.data[i];
            d.data[i] = d.data[terpilih];
            d.data[terpilih] = tmp;
        }
    }
}

static bool menurutKode(const Buku& a, const Buku& b) { return a.kode < b.kode; }
static bool menurutJudul(const Buku& a, const Buku& b) {
    return keHurufKecil(a.judul) < keHurufKecil(b.judul);
}
static bool menurutDipinjam(const Buku& a, const Buku& b) {
    return a.totalDipinjam > b.totalDipinjam;
}

void urutkanKode(DaftarBuku& d) { urutkan(d, menurutKode); }
void urutkanJudul(DaftarBuku& d) { urutkan(d, menurutJudul); }
void urutkanDipinjam(DaftarBuku& d) { urutkan(d, menurutDipinjam); }
