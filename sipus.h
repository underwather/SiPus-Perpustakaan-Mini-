
#ifndef SIPUS_H
#define SIPUS_H

#include <string>
using namespace std;

const int JML_KATEGORI = 5;
const int JML_BULAN = 12;
const int MAKS_PINJAM = 3;
const int DENDA_HARIAN = 1000;
const int LAMA_PINJAM = 7;
const int KAPASITAS_AWAL = 4;

extern const string NAMA_KATEGORI[JML_KATEGORI];

struct Tanggal {
    int hari, bulan, tahun;
};

struct Buku {
    string kode;
    string judul;
    string penulis;
    int kategori;
    int tahun;
    int stok;
    int totalDipinjam;
};

struct Anggota {
    string id;
    string nama;
    string prodi;
    int sedangPinjam;
};

struct Transaksi {
    int nomor;
    string idAnggota;
    string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali;
    bool selesai;
    int denda;
};

struct DaftarBuku {
    Buku* data; int n, kapasitas;
};

struct DaftarAnggota {
    Anggota* data; int n, kapasitas;
};

struct DaftarTransaksi {
    Transaksi* data; int n, kapasitas;
};

enum JenisUndo {
    UNDO_PINJAM,
    UNDO_KEMBALI
};

struct UndoAksi {
    JenisUndo jenis;
    Transaksi transaksi;
};

struct StackUndo {
    UndoAksi* data; int n, kapasitas;
};

enum Status {
    STATUS_OK = 0,
    ERR_TANGGAL,
    ERR_ANGGOTA,
    ERR_BUKU,
    ERR_STOK,
    ERR_BATAS,
    ERR_TRANSAKSI
};

const char* pesanStatus(Status s);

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

string keHurufKecil(const string& s);
bool formatKodeValid(const string& s, const string& awalan);
bool teksAman(const string& s);
bool parseInt(const string& s, int& hasil);
string potong(const string& s, size_t lebar);
int hariDalamBulan(int bulan, int tahun);
bool tanggalValid(const Tanggal& t);
Tanggal tambahHari(const Tanggal& t, int n);
string formatTanggal(const Tanggal& t);
int selisihHari(const Tanggal& awal, const Tanggal& akhir);

void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool tambahBuku(DaftarBuku& d, const Buku& b);
bool ubahBuku(DaftarBuku& d, const string& kode, const string& judul,
              const string& penulis, int kategori, int tahun, int stok);
bool hapusBuku(DaftarBuku& d, const string& kode);
bool hapusBukuAman(DaftarBuku& d, const DaftarTransaksi& t, const string& kode);
void tampilBuku(const DaftarBuku& d);
Buku* cariKode(DaftarBuku& d, const string& kode);
const Buku* cariKodeKonst(const DaftarBuku& d, const string& kode);
int cariJudul(const DaftarBuku& d, const string& kata);
void urutkanKode(DaftarBuku& d);
void urutkanJudul(DaftarBuku& d);
void urutkanDipinjam(DaftarBuku& d);
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode);
int cariKodeBiner(DaftarBuku& d, const string& kode);

void inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void bebaskan(DaftarAnggota& d);
bool tambahAnggota(DaftarAnggota& d, const Anggota& a);
bool ubahAnggota(DaftarAnggota& d, const string& id, const string& nama,
                 const string& prodi);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
const Anggota* cariAnggotaKonst(const DaftarAnggota& d, const string& id);
void tampilAnggota(const DaftarAnggota& d);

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
                            int& denda, int& hariTerlambat);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl);
void tampilTransaksiAktif(const DaftarTransaksi& t);
int totalDendaRekursif(const Transaksi arr[], int n);
int riwayatAnggotaRekursif(const Transaksi arr[], int n, const string& idAnggota,
                           bool cetak = true);

void inisialisasi(StackUndo& s, int kapasitasAwal);
void bebaskan(StackUndo& s);
Status pinjamBukuDenganUndo(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                            StackUndo& s, const string& idAg,
                            const string& kodeBk, const Tanggal& tgl);
Status kembalikanBukuDenganUndo(DaftarTransaksi& t, DaftarBuku& b,
                                DaftarAnggota& a, StackUndo& s, int nomor,
                                const Tanggal& tgl, int& denda,
                                int& hariTerlambat);
bool undoTransaksi(StackUndo& s, DaftarTransaksi& t,
                   DaftarBuku& b, DaftarAnggota& a);

void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun = 0);
int kategoriTerpopuler(const int rekap[][JML_BULAN]);
void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]);

bool simpanData(const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t, const string& awalan = "data");
bool muatData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
              const string& awalan = "data");
void isiDataContoh(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t);

#endif
