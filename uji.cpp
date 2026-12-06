// uji.cpp - pengujian otomatis SiPus (F1-F8, termasuk kasus batas)
#include <cstdio>
#include <iostream>
#include "sipus.h"
using namespace std;

int lulus = 0, gagal = 0;
void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

int main() {
    // ===== F1: kelola buku =====
    DaftarBuku d;
    inisialisasi(d, 2);
    tambahBuku(d, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 0});
    tambahBuku(d, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 0});
    tambahBuku(d, {"BK-003", "Basis Data", "Sari", 1, 2022, 2, 0}); // memicu pembesaran
    cek(d.n == 3 && d.kapasitas >= 3, "F1 array membesar");
    Buku ganda = {"BK-001", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(d, ganda), "F1 kode ganda ditolak");
    cek(!tambahBuku(d, {"BUKU-9", "X", "Y", 0, 2020, 1, 0}), "F1 format kode salah ditolak");
    cek(!tambahBuku(d, {"BK-009", "X", "Y", 9, 2020, 1, 0}), "F1 kategori di luar rentang ditolak");
    cek(ubahBuku(d, "BK-003", "Basis Data Lanjut", "Sari", 1, 2023, 5) &&
            cariKode(d, "BK-003")->judul == "Basis Data Lanjut" && cariKode(d, "BK-003")->stok == 5,
        "F1 ubah buku");
    cek(!ubahBuku(d, "BK-999", "X", "Y", 0, 2020, 1), "F1 ubah buku tak ada ditolak");

    // ===== F5: pencarian =====
    cek(cariKode(d, "BK-404") == nullptr, "F5 cari kode tidak ada -> nullptr");
    cek(cariKode(d, "BK-001") != nullptr && cariKode(d, "BK-001")->penulis == "Budi", "F5 cari kode ada");
    cek(cariJudul(d, "BASIS") == 1, "F5 cari judul tidak peka huruf besar/kecil");
    cek(cariJudul(d, "zzz") == 0, "F5 cari judul tanpa hasil");

    // ===== F6: pengurutan + binary search rekursif =====
    urutkanKode(d);
    cek(d.data[0].kode == "BK-001" && d.data[1].kode == "BK-002" && d.data[2].kode == "BK-003",
        "F6 urut kode");
    int pos = binarySearchKode(d.data, 0, d.n - 1, "BK-003");
    cek(pos == 2, "F5 binary search rekursif (ada)");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-999") == -1, "F5 binary search rekursif (tidak ada)");
    cek(binarySearchKode(d.data, 0, -1, "BK-001") == -1, "F5 binary search pada array kosong");
    urutkanJudul(d);
    cek(d.data[0].judul == "Algoritma" && d.data[2].judul == "Struktur Data", "F6 urut judul");
    d.data[0].totalDipinjam = 1; d.data[1].totalDipinjam = 9; d.data[2].totalDipinjam = 4;
    urutkanDipinjam(d);
    cek(d.data[0].totalDipinjam == 9 && d.data[1].totalDipinjam == 4 && d.data[2].totalDipinjam == 1,
        "F6 urut jumlah dipinjam (menurun)");
    bebaskan(d);
    cek(d.data == nullptr, "memori buku dibebaskan");

    // ===== F2: anggota =====
    DaftarAnggota a;
    inisialisasi(a, 2);
    for (int i = 1; i <= 5; i++) {
        string id = "AG-00" + to_string(i);
        tambahAnggota(a, {id, "Nama " + to_string(i), "TI", 0});
    }
    cek(a.n == 5 && a.kapasitas >= 5, "F2 array anggota membesar");
    cek(!tambahAnggota(a, {"AG-001", "Ganda", "TI", 0}), "F2 ID ganda ditolak");
    cek(ubahAnggota(a, "AG-002", "Siti", "SI") && cariAnggota(a, "AG-002")->nama == "Siti",
        "F2 ubah anggota");

    // ===== F3: peminjaman =====
    DaftarBuku b;
    inisialisasi(b, 4);
    tambahBuku(b, {"BK-001", "Algoritma", "Budi", 0, 2023, 10, 0});
    tambahBuku(b, {"BK-002", "Struktur Data", "Wati", 0, 2024, 10, 0});
    tambahBuku(b, {"BK-003", "Basis Data", "Sari", 1, 2022, 10, 0});
    tambahBuku(b, {"BK-004", "Jaringan", "Andi", 2, 2021, 10, 0});
    tambahBuku(b, {"BK-005", "Kalkulus", "Rina", 3, 2020, 1, 0}); // stok 1
    DaftarTransaksi t;
    inisialisasi(t, 2);
    Tanggal t1 = {1, 11, 2026};
    cek(pinjamBuku(t, b, a, "AG-001", "BK-001", t1) && cariKode(b, "BK-001")->stok == 9 &&
            cariAnggota(a, "AG-001")->sedangPinjam == 1,
        "F3 pinjam buku mengubah stok dan jumlah pinjam");
    pinjamBuku(t, b, a, "AG-001", "BK-002", t1);
    pinjamBuku(t, b, a, "AG-001", "BK-003", t1);
    cek(pinjamBukuStatus(t, b, a, "AG-001", "BK-004", t1) == ERR_BATAS, "F3 buku ke-4 ditolak");
    cek(cariAnggota(a, "AG-001")->sedangPinjam == 3 && t.n == 3, "F3 penolakan tidak mengubah data");
    cek(pinjamBuku(t, b, a, "AG-002", "BK-005", t1), "F3 pinjam buku stok 1");
    cek(pinjamBukuStatus(t, b, a, "AG-003", "BK-005", t1) == ERR_STOK, "F3 stok 0 ditolak");
    cek(pinjamBukuStatus(t, b, a, "AG-999", "BK-001", t1) == ERR_ANGGOTA, "F3 anggota tidak ada");
    cek(pinjamBukuStatus(t, b, a, "AG-003", "BK-999", t1) == ERR_BUKU, "F3 buku tidak ada");
    cek(pinjamBukuStatus(t, b, a, "AG-003", "BK-001", {31, 2, 2026}) == ERR_TANGGAL, "F3 tanggal tidak valid");
    cek(t.n >= 4 && t.kapasitas >= t.n, "F3 array transaksi membesar");

    // ===== F4: pengembalian dan denda =====
    cek(selisihHari({28, 2, 2024}, {1, 3, 2024}) == 2, "F4 selisih hari tahun kabisat");
    cek(selisihHari({25, 12, 2026}, {3, 1, 2027}) == 9, "F4 selisih hari lintas tahun");
    int denda, telat;
    cek(kembalikanBukuStatus(t, b, a, 1, {8, 11, 2026}, denda, telat) == STATUS_OK &&
            denda == 0 && telat == 0,
        "F4 kembali tepat waktu (hari ke-7) denda 0");
    cek(cariKode(b, "BK-001")->stok == 10 && cariAnggota(a, "AG-001")->sedangPinjam == 2,
        "F4 pengembalian memulihkan stok dan jumlah pinjam");
    cek(kembalikanBukuStatus(t, b, a, 2, {12, 11, 2026}, denda, telat) == STATUS_OK &&
            telat == 4 && denda == 4000,
        "F4 kembali terlambat 4 hari denda Rp4000");
    cek(kembalikanBukuStatus(t, b, a, 2, {13, 11, 2026}, denda, telat) == ERR_TRANSAKSI,
        "F4 transaksi sudah selesai ditolak");
    cek(kembalikanBukuStatus(t, b, a, 99, {13, 11, 2026}, denda, telat) == ERR_TRANSAKSI,
        "F4 nomor transaksi tidak ada");
    cek(kembalikanBukuStatus(t, b, a, 3, {30, 10, 2026}, denda, telat) == ERR_TANGGAL,
        "F4 tanggal kembali sebelum tanggal pinjam ditolak");
    cek(tambahHari({28, 2, 2026}, 7).hari == 7 && tambahHari({28, 2, 2026}, 7).bulan == 3,
        "F4 batas kembali lintas bulan");

    // ===== F1 aturan bisnis: hapus buku =====
    cek(!hapusBukuAman(b, t, "BK-003"), "F1 buku masih dipinjam tidak boleh dihapus");
    cek(hapusBukuAman(b, t, "BK-004") && cariKode(b, "BK-004") == nullptr, "F1 hapus buku tidak dipinjam");
    cek(!hapusBuku(b, "BK-404"), "F1 hapus buku tidak ada");

    // ===== F7: rekap =====
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, b, rekap);
    int totalSemua = 0;
    for (int i = 0; i < JML_KATEGORI; i++)
        for (int j = 0; j < JML_BULAN; j++) totalSemua += rekap[i][j];
    cek(totalSemua == t.n, "F7 total rekap = jumlah transaksi");
    cek(rekap[0][10] == 2 && rekap[1][10] == 1 && rekap[3][10] == 1,
        "F7 sel rekap kategori x bulan");
    cek(kategoriTerpopuler(rekap) == 0, "F7 kategori terpopuler");
    isiRekap(t, b, rekap, 2025);
    cek(kategoriTerpopuler(rekap) == -1, "F7 rekap tahun tanpa data");

    // ===== F8: rekursif =====
    cek(totalDendaRekursif(t.data, t.n) == 4000, "F8 total denda rekursif");
    cek(totalDendaRekursif(t.data, 0) == 0, "F8 total denda array kosong");
    cek(riwayatAnggotaRekursif(t.data, t.n, "AG-001", false) == 3, "F8 riwayat anggota rekursif");
    cek(riwayatAnggotaRekursif(t.data, t.n, "AG-999", false) == 0, "F8 riwayat anggota tak ada");

    // ===== Penyimpanan berkas =====
    cek(simpanData(b, a, t, "uji_tmp"), "berkas: simpan");
    DaftarBuku b2; DaftarAnggota a2; DaftarTransaksi t2;
    inisialisasi(b2, 4); inisialisasi(a2, 4); inisialisasi(t2, 4);
    cek(muatData(b2, a2, t2, "uji_tmp") && b2.n == b.n && a2.n == a.n && t2.n == t.n &&
            totalDendaRekursif(t2.data, t2.n) == 4000 &&
            cariAnggota(a2, "AG-001")->sedangPinjam == 1,
        "berkas: muat kembali sama dengan data asli");
    remove("uji_tmp_buku.txt"); remove("uji_tmp_anggota.txt"); remove("uji_tmp_transaksi.txt");
    bebaskan(b2); bebaskan(a2); bebaskan(t2);

    // ===== Memori =====
    bebaskan(b); bebaskan(a); bebaskan(t);
    cek(b.data == nullptr && a.data == nullptr && t.data == nullptr, "memori dibebaskan");

    cout << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}
