
#include <iostream>
#include <sstream>
#include <cctype>
#include "sipus.h"
using namespace std;

static bool bacaBaris(const string& prompt, string& hasil) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) return false;
    size_t a = s.find_first_not_of(" \t\r");
    if (a == string::npos) { hasil = ""; return true; }
    size_t b = s.find_last_not_of(" \t\r");
    hasil = s.substr(a, b - a + 1);
    return true;
}

static bool bacaTeks(const string& prompt, string& hasil) {
    while (true) {
        if (!bacaBaris(prompt, hasil)) return false;
        if (teksAman(hasil)) return true;
        cout << "!! Teks tidak boleh kosong dan tidak boleh mengandung '|'.\n";
    }
}

static bool bacaInt(const string& prompt, int minimum, int maksimum, int& hasil) {
    string s;
    while (true) {
        if (!bacaBaris(prompt, s)) return false;
        if (parseInt(s, hasil) && hasil >= minimum && hasil <= maksimum) return true;
        cout << "!! Masukkan angka bulat " << minimum << " s.d. " << maksimum << ".\n";
    }
}

static bool bacaKode(const string& prompt, const string& awalan, string& hasil) {
    while (true) {
        if (!bacaBaris(prompt, hasil)) return false;
        for (size_t i = 0; i < hasil.size(); i++)
            hasil[i] = (char)toupper((unsigned char)hasil[i]);
        if (formatKodeValid(hasil, awalan)) return true;
        cout << "!! Format harus " << awalan << "xxx (contoh: " << awalan << "001).\n";
    }
}

static bool bacaTanggal(Tanggal& tgl) {
    string s;
    while (true) {
        if (!bacaBaris("Tanggal (hari bulan tahun, mis. 3 11 2026): ", s)) return false;
        istringstream iss(s);
        string a, b, c, sisa;
        if ((iss >> a >> b >> c) && !(iss >> sisa) && parseInt(a, tgl.hari) &&
            parseInt(b, tgl.bulan) && parseInt(c, tgl.tahun) && tanggalValid(tgl))
            return true;
        cout << "!! Tanggal tidak valid. Gunakan format: hari bulan tahun (1900-2100).\n";
    }
}

static bool bacaKategori(int& hasil) {
    cout << "Kategori:\n";
    for (int i = 0; i < JML_KATEGORI; i++)
        cout << "  " << i + 1 << ". " << NAMA_KATEGORI[i] << "\n";
    if (!bacaInt("Pilih kategori: ", 1, JML_KATEGORI, hasil)) return false;
    hasil--;
    return true;
}

static void menuBuku(DaftarBuku& buku, DaftarTransaksi& transaksi) {
    int p;
    do {
        cout << "\n--- Kelola Buku ---\n1. Tambah\n2. Ubah\n3. Hapus\n4. Tampilkan\n"
                "5. Urutkan\n0. Kembali\n";
        if (!bacaInt("Pilihan: ", 0, 5, p)) return;
        if (p == 1) {
            Buku b;
            b.totalDipinjam = 0;
            if (!bacaKode("Kode buku (BK-xxx): ", "BK-", b.kode)) return;
            if (cariKode(buku, b.kode) != nullptr) { cout << "!! Kode sudah dipakai.\n"; continue; }
            if (!bacaTeks("Judul: ", b.judul) || !bacaTeks("Penulis: ", b.penulis) ||
                !bacaKategori(b.kategori) || !bacaInt("Tahun terbit: ", 1000, 2100, b.tahun) ||
                !bacaInt("Stok: ", 0, 10000, b.stok)) return;
            if (tambahBuku(buku, b))
                cout << ">> Buku ditambahkan (jumlah: " << buku.n << ", kapasitas: " << buku.kapasitas << ").\n";
            else
                cout << "!! Gagal menambah buku.\n";
        } else if (p == 2) {
            string kode, judul, penulis;
            int kat, tahun, stok;
            if (!bacaKode("Kode buku yang diubah: ", "BK-", kode)) return;
            if (cariKode(buku, kode) == nullptr) { cout << "!! Buku tidak ditemukan.\n"; continue; }
            if (!bacaTeks("Judul baru: ", judul) || !bacaTeks("Penulis baru: ", penulis) ||
                !bacaKategori(kat) || !bacaInt("Tahun terbit: ", 1000, 2100, tahun) ||
                !bacaInt("Stok: ", 0, 10000, stok)) return;
            cout << (ubahBuku(buku, kode, judul, penulis, kat, tahun, stok)
                         ? ">> Data buku diubah.\n" : "!! Gagal mengubah buku.\n");
        } else if (p == 3) {
            string kode;
            if (!bacaKode("Kode buku yang dihapus: ", "BK-", kode)) return;
            if (cariKode(buku, kode) == nullptr) { cout << "!! Buku tidak ditemukan.\n"; continue; }
            if (hapusBukuAman(buku, transaksi, kode))
                cout << ">> Buku dihapus.\n";
            else
                cout << "!! Buku masih dipinjam, tidak boleh dihapus.\n";
        } else if (p == 4) {
            tampilBuku(buku);
        } else if (p == 5) {
            int k;
            cout << "Urutkan berdasarkan: 1. Kode  2. Judul  3. Jumlah dipinjam\n";
            if (!bacaInt("Pilihan: ", 1, 3, k)) return;
            if (k == 1) urutkanKode(buku);
            else if (k == 2) urutkanJudul(buku);
            else urutkanDipinjam(buku);
            tampilBuku(buku);
        }
    } while (p != 0);
}

static void menuAnggota(DaftarAnggota& anggota) {
    int p;
    do {
        cout << "\n--- Kelola Anggota ---\n1. Tambah\n2. Ubah\n3. Tampilkan\n0. Kembali\n";
        if (!bacaInt("Pilihan: ", 0, 3, p)) return;
        if (p == 1) {
            Anggota a;
            a.sedangPinjam = 0;
            if (!bacaKode("ID anggota (AG-xxx): ", "AG-", a.id)) return;
            if (cariAnggota(anggota, a.id) != nullptr) { cout << "!! ID sudah dipakai.\n"; continue; }
            if (!bacaTeks("Nama: ", a.nama) || !bacaTeks("Program studi: ", a.prodi)) return;
            if (tambahAnggota(anggota, a))
                cout << ">> Anggota ditambahkan (jumlah: " << anggota.n << ", kapasitas: " << anggota.kapasitas << ").\n";
            else
                cout << "!! Gagal menambah anggota.\n";
        } else if (p == 2) {
            string id, nama, prodi;
            if (!bacaKode("ID anggota yang diubah: ", "AG-", id)) return;
            if (cariAnggota(anggota, id) == nullptr) { cout << "!! Anggota tidak ditemukan.\n"; continue; }
            if (!bacaTeks("Nama baru: ", nama) || !bacaTeks("Program studi baru: ", prodi)) return;
            cout << (ubahAnggota(anggota, id, nama, prodi)
                         ? ">> Data anggota diubah.\n" : "!! Gagal mengubah anggota.\n");
        } else if (p == 3) {
            tampilAnggota(anggota);
        }
    } while (p != 0);
}

static void menuPinjam(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                       StackUndo& undo) {
    string id, kode;
    Tanggal tgl;
    if (!bacaKode("ID anggota : ", "AG-", id) || !bacaKode("Kode buku  : ", "BK-", kode) ||
        !bacaTanggal(tgl)) return;
    Status s = pinjamBukuDenganUndo(t, b, a, undo, id, kode, tgl);
    if (s == STATUS_OK) {
        cout << ">> Berhasil. Nomor transaksi: " << t.data[t.n - 1].nomor << "\n";
        cout << ">> Batas kembali: " << formatTanggal(tambahHari(tgl, LAMA_PINJAM))
             << " (" << LAMA_PINJAM << " hari)\n";
    } else {
        cout << "!! Ditolak: " << pesanStatus(s) << "\n";
    }
}

static void menuKembali(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                        StackUndo& undo) {
    tampilTransaksiAktif(t);
    int nomor, denda, terlambat;
    Tanggal tgl;
    if (!bacaInt("Nomor transaksi: ", 1, 1000000, nomor) || !bacaTanggal(tgl)) return;
    Status s = kembalikanBukuDenganUndo(t, b, a, undo, nomor, tgl, denda, terlambat);
    if (s != STATUS_OK) { cout << "!! Ditolak: " << pesanStatus(s) << "\n"; return; }
    if (terlambat == 0)
        cout << ">> Buku dikembalikan tepat waktu. Denda: Rp0\n";
    else
        cout << ">> Buku dikembalikan terlambat " << terlambat << " hari. Denda: Rp" << denda << "\n";
}

static void menuCari(DaftarBuku& b) {
    int p;
    cout << "\n--- Cari Buku ---\n1. Berdasarkan judul\n2. Berdasarkan kode\n";
    if (!bacaInt("Pilihan: ", 1, 2, p)) return;
    if (p == 1) {
        string kata;
        if (!bacaTeks("Potongan judul: ", kata)) return;
        int n = cariJudul(b, kata);
        if (n == 0) cout << ">> Tidak ada buku yang cocok.\n";
        else cout << ">> Ditemukan " << n << " buku.\n";
    } else {
        string kode;
        if (!bacaKode("Kode buku: ", "BK-", kode)) return;
        int pos = cariKodeBiner(b, kode);
        if (pos < 0) {
            cout << ">> Buku dengan kode " << kode << " tidak ditemukan.\n";
        } else {
            const Buku& x = b.data[pos];
            cout << ">> Ditemukan pada indeks " << pos << ": " << x.kode << " | " << x.judul
                 << " | " << x.penulis << " | " << NAMA_KATEGORI[x.kategori]
                 << " | stok " << x.stok << "\n";
        }
    }
}

static void menuLaporan(const DaftarTransaksi& t, const DaftarBuku& b) {
    int tahun;
    if (!bacaInt("Tahun laporan (0 = semua tahun): ", 0, 2100, tahun)) return;
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, b, rekap, tahun);
    cout << "\nREKAP PEMINJAMAN " << (tahun == 0 ? string("SEMUA TAHUN") : to_string(tahun)) << "\n";
    tampilRekap(rekap, NAMA_KATEGORI);
}

static void menuDenda(const DaftarTransaksi& t) {
    int p;
    cout << "\n--- Denda & Riwayat ---\n1. Total denda seluruh transaksi\n2. Riwayat transaksi anggota\n";
    if (!bacaInt("Pilihan: ", 1, 2, p)) return;
    if (p == 1) {
        cout << ">> Total denda seluruh transaksi: Rp" << totalDendaRekursif(t.data, t.n) << "\n";
    } else {
        string id;
        if (!bacaKode("ID anggota: ", "AG-", id)) return;
        cout << "Riwayat " << id << ":\n";
        int n = riwayatAnggotaRekursif(t.data, t.n, id);
        if (n == 0) cout << "  (tidak ada transaksi)\n";
    }
}

static void menuBerkas(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
                       StackUndo& undo) {
    int p;
    cout << "\n--- Data ---\n1. Simpan ke berkas\n2. Isi data contoh (untuk demo)\n";
    if (!bacaInt("Pilihan: ", 1, 2, p)) return;
    if (p == 1) {
        cout << (simpanData(b, a, t) ? ">> Data disimpan (data_*.txt).\n" : "!! Gagal menyimpan data.\n");
    } else {
        isiDataContoh(b, a, t);
        undo.n = 0;
        cout << ">> Data contoh ditambahkan.\n";
    }
}

static void menuUndo(StackUndo& undo, DaftarTransaksi& t,
                     DaftarBuku& b, DaftarAnggota& a) {
    if (undo.n == 0) {
        cout << "!! Tidak ada aksi yang dapat dibatalkan.\n";
        return;
    }
    if (undoTransaksi(undo, t, b, a))
        cout << ">> Aksi terakhir berhasil dibatalkan.\n";
    else
        cout << "!! Undo gagal. Data terkait mungkin sudah berubah.\n";
}

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    StackUndo undo;

    inisialisasi(buku, KAPASITAS_AWAL);
    inisialisasi(anggota, KAPASITAS_AWAL);
    inisialisasi(transaksi, KAPASITAS_AWAL);
    inisialisasi(undo, KAPASITAS_AWAL);

    if (muatData(buku, anggota, transaksi))
        cout << "[Data dimuat dari berkas: " << buku.n << " buku, " << anggota.n
             << " anggota, " << transaksi.n << " transaksi]\n";

    int pilihan = -1;
    do {
        cout << "\n===== SiPus: Perpustakaan Mini =====\n"
             << "1. Kelola Buku       5. Kembalikan Buku\n"
             << "2. Kelola Anggota    6. Cari Buku\n"
             << "3. Daftar Buku       7. Laporan Bulanan\n"
             << "4. Pinjam Buku       8. Denda & Riwayat\n"
             << "9. Simpan / Data Contoh   10. Undo Aksi Terakhir\n"
             << "0. Keluar\n";
        if (!bacaInt("Pilihan: ", 0, 10, pilihan)) break;
        switch (pilihan) {
            case 1: menuBuku(buku, transaksi); break;
            case 2: menuAnggota(anggota); break;
            case 3: tampilBuku(buku); break;
            case 4: menuPinjam(transaksi, buku, anggota, undo); break;
            case 5: menuKembali(transaksi, buku, anggota, undo); break;
            case 6: menuCari(buku); break;
            case 7: menuLaporan(transaksi, buku); break;
            case 8: menuDenda(transaksi); break;
            case 9: menuBerkas(buku, anggota, transaksi, undo); break;
            case 10: menuUndo(undo, transaksi, buku, anggota); break;
            default: break;
        }
    } while (pilihan != 0);

    if (simpanData(buku, anggota, transaksi))
        cout << "[Data tersimpan otomatis ke data_*.txt]\n";

    bebaskan(undo);
    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);
    return 0;
}
