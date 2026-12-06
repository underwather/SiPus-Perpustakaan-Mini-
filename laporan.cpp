// laporan.cpp - Modul Laporan (F7): rekap kategori x bulan (array 2D)
#include "sipus.h"
#include <iomanip>
#include <iostream>

void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun) {
    for (int i = 0; i < JML_KATEGORI; i++)
        for (int j = 0; j < JML_BULAN; j++) rekap[i][j] = 0;

    for (int i = 0; i < t.n; i++) {
        const Transaksi& tr = t.data[i];
        if (tahun != 0 && tr.tglPinjam.tahun != tahun) continue;
        const Buku* bk = cariKodeKonst(b, tr.kodeBuku);
        if (bk == nullptr) continue;
        int bulan = tr.tglPinjam.bulan - 1;
        if (bulan < 0 || bulan >= JML_BULAN) continue;
        rekap[bk->kategori][bulan]++;
    }
}

int kategoriTerpopuler(const int rekap[][JML_BULAN]) {
    int terbaik = -1, nilaiTerbaik = 0;
    for (int i = 0; i < JML_KATEGORI; i++) {
        int total = 0;
        for (int j = 0; j < JML_BULAN; j++) total += rekap[i][j];
        if (total > nilaiTerbaik) {
            nilaiTerbaik = total;
            terbaik = i;
        }
    }
    return terbaik;
}

void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]) {
    static const char* bln[JML_BULAN] = {"Jan", "Feb", "Mar", "Apr", "Mei", "Jun",
                                         "Jul", "Agu", "Sep", "Okt", "Nov", "Des"};
    cout << left << setw(14) << "KATEGORI";
    for (int j = 0; j < JML_BULAN; j++) cout << right << setw(5) << bln[j];
    cout << right << setw(7) << "Total" << "\n";
    cout << string(14 + 5 * JML_BULAN + 7, '-') << "\n";

    int totalKolom[JML_BULAN] = {0};
    int totalSemua = 0;
    for (int i = 0; i < JML_KATEGORI; i++) {
        int totalBaris = 0;
        cout << left << setw(14) << namaKategori[i];
        for (int j = 0; j < JML_BULAN; j++) {
            cout << right << setw(5) << rekap[i][j];
            totalBaris += rekap[i][j];
            totalKolom[j] += rekap[i][j];
        }
        cout << right << setw(7) << totalBaris << "\n";
        totalSemua += totalBaris;
    }
    cout << string(14 + 5 * JML_BULAN + 7, '-') << "\n";
    cout << left << setw(14) << "Total";
    for (int j = 0; j < JML_BULAN; j++) cout << right << setw(5) << totalKolom[j];
    cout << right << setw(7) << totalSemua << "\n";

    int p = kategoriTerpopuler(rekap);
    if (p >= 0)
        cout << ">> Kategori terpopuler: " << namaKategori[p] << "\n";
    else
        cout << ">> Kategori terpopuler: - (belum ada peminjaman)\n";
}
