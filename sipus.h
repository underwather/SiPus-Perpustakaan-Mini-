// sipus.h - definisi tipe data dan prototipe fungsi
// SiPus: Sistem Peminjaman Perpustakaan Mini
#ifndef SIPUS_H
#define SIPUS_H

#include <string>
using namespace std;

const int JML_KATEGORI = 5;    // Ukuran baris rekap
const int JML_BULAN = 12;      // Ukuran kolom rekap
const int MAKS_PINJAM = 3;     // Batas buku/anggota
const int DENDA_HARIAN = 1000; // Rupiah per hari
const int LAMA_PINJAM = 7;     // Hari
const int KAPASITAS_AWAL = 4;  // Kapasitas awal array dinamis (maks. 4)

extern const string NAMA_KATEGORI[JML_KATEGORI];

struct Tanggal {
    int hari, bulan, tahun;
};

struct Buku {
    string kode;        // Format "BK-001"
    string judul;
    string penulis;
    int kategori;       // 0..JML_KATEGORI-1
    int tahun;
    int stok;           // Eksemplar tersedia
    int totalDipinjam;  // Untuk statistik
};

struct Anggota {
    string id;          // Format "AG-001"
    string nama;
    string prodi;
    int sedangPinjam;   // Maksimum MAKS_PINJAM
};

struct Transaksi {
    int nomor;
    string idAnggota;
    string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali; // Diisi saat buku kembali
    bool selesai;
    int denda;
};

// Pembungkus array dinamis: alamat, isi, kapasitas
struct DaftarBuku {
    Buku* data; int n, kapasitas;
};
struct DaftarAnggota {
    Anggota* data; int n, kapasitas;
};
struct DaftarTransaksi {
    Transaksi* data; int n, kapasitas;
};

// Hasil operasi peminjaman/pengembalian
enum Status {
    STATUS_OK = 0,
    ERR_TANGGAL,     // tanggal tidak valid / sebelum tanggal pinjam
    ERR_ANGGOTA,     // anggota tidak ditemukan
    ERR_BUKU,        // buku tidak ditemukan
    ERR_STOK,        // stok buku habis
    ERR_BATAS,       // anggota sudah meminjam MAKS_PINJAM buku
    ERR_TRANSAKSI    // transaksi tidak ditemukan / sudah selesai
};
const char* pesanStatus(Status s);

// Memperbesar array dinamis (kapasitas dua kali lipat) bila penuh.
template <typename T>
void pastikanKapasitas(T*& data, int n, int& kapasitas) {
    if (n < kapasitas) return;
    int baru = (kapasitas > 0) ? kapasitas * 2 : 1;
    T* tmp = new T[baru]();
    for (int i = 0; i < n; i++) tmp[i] = data[i];
    delete[] data;
    data = tmp;
    kapasitas = baru;
}

// ---- Utilitas (util.cpp) ----
string keHurufKecil(const string& s);
bool formatKodeValid(const string& s, const string& awalan); // "BK-" / "AG-" + 3 digit
bool teksAman(const string& s);                              // tidak kosong, tanpa '|'
bool parseInt(const string& s, int& hasil);
string potong(const string& s, size_t lebar);
int hariDalamBulan(int bulan, int tahun);
bool tanggalValid(const Tanggal& t);
Tanggal tambahHari(const Tanggal& t, int n);
string formatTanggal(const Tanggal& t);                      // dd/mm/yyyy
int selisihHari(const Tanggal& awal, const Tanggal& akhir);

// ---- Modul Buku (Mahasiswa A): F1, F5, F6 ----
void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool tambahBuku(DaftarBuku& d, const Buku& b);
bool ubahBuku(DaftarBuku& d, const string& kode, const string& judul,
              const string& penulis, int kategori, int tahun, int stok);
bool hapusBuku(DaftarBuku& d, const string& kode);
// Menolak penghapusan jika buku masih dipinjam (aturan bisnis)
bool hapusBukuAman(DaftarBuku& d, const DaftarTransaksi& t, const string& kode);
void tampilBuku(const DaftarBuku& d);
Buku* cariKode(DaftarBuku& d, const string& kode);
const Buku* cariKodeKonst(const DaftarBuku& d, const string& kode);
int cariJudul(const DaftarBuku& d, const string& kata); // cetak hasil, kembalikan jumlah
void urutkanKode(DaftarBuku& d);
void urutkanJudul(DaftarBuku& d);
void urutkanDipinjam(DaftarBuku& d);                    // terbanyak dipinjam lebih dulu
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode);
int cariKodeBiner(DaftarBuku& d, const string& kode);   // urutkan lalu binary search

// ---- Modul Anggota (Mahasiswa B): F2 ----
void inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void bebaskan(DaftarAnggota& d);
bool tambahAnggota(DaftarAnggota& d, const Anggota& a);
bool ubahAnggota(DaftarAnggota& d, const string& id, const string& nama,
                 const string& prodi);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
const Anggota* cariAnggotaKonst(const DaftarAnggota& d, const string& id);
void tampilAnggota(const DaftarAnggota& d);

// ---- Modul Transaksi (Mahasiswa B): F3, F4, F8 ----
void inisialisasi(DaftarTransaksi& d, int kapasitasAwal);
void bebaskan(DaftarTransaksi& d);
bool tambahTransaksi(DaftarTransaksi& d, const Transaksi& tr);
Status pinjamBukuStatus(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                        const string& idAg, const string& kodeBk,
                        const Tanggal& tgl);
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl);
Status kembalikanBukuStatus(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                            int nomor, const Tanggal& tgl,
                            int& denda, int& hariTerlambat); // parameter keluaran
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl);
void tampilTransaksiAktif(const DaftarTransaksi& t);
int totalDendaRekursif(const Transaksi arr[], int n);
// Mencetak (bila cetak=true) dan menghitung riwayat seorang anggota, rekursif.
int riwayatAnggotaRekursif(const Transaksi arr[], int n, const string& idAnggota,
                           bool cetak = true);

// ---- Modul Laporan (Mahasiswa B): F7 ----
// tahun = 0 berarti semua tahun.
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun = 0);
int kategoriTerpopuler(const int rekap[][JML_BULAN]); // -1 bila belum ada data
void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]);

// ---- Penyimpanan berkas (fitur tambahan) ----
bool simpanData(const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t, const string& awalan = "data");
bool muatData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
              const string& awalan = "data");
void isiDataContoh(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t);

#endif
