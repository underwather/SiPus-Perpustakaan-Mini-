// anggota.cpp - Modul Anggota (F2)
#include "sipus.h"
#include <iomanip>
#include <iostream>

void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Anggota[kapasitasAwal]();
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarAnggota& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    if (!formatKodeValid(a.id, "AG-")) return false;
    if (!teksAman(a.nama) || !teksAman(a.prodi)) return false;
    if (a.sedangPinjam < 0 || a.sedangPinjam > MAKS_PINJAM) return false;
    if (cariAnggota(d, a.id) != nullptr) return false; // ID harus unik
    pastikanKapasitas(d.data, d.n, d.kapasitas);
    d.data[d.n++] = a;
    return true;
}

bool ubahAnggota(DaftarAnggota& d, const string& id, const string& nama,
                 const string& prodi) {
    Anggota* p = cariAnggota(d, id);
    if (p == nullptr || !teksAman(nama) || !teksAman(prodi)) return false;
    p->nama = nama;
    p->prodi = prodi;
    return true;
}

Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].id == id) return &d.data[i];
    return nullptr;
}

const Anggota* cariAnggotaKonst(const DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].id == id) return &d.data[i];
    return nullptr;
}

void tampilAnggota(const DaftarAnggota& d) {
    cout << left << setw(4) << "No" << setw(8) << "ID" << setw(26) << "Nama"
         << setw(22) << "Prodi" << "Sedang pinjam\n";
    cout << string(68, '-') << "\n";
    if (d.n == 0) cout << "(belum ada data anggota)\n";
    for (int i = 0; i < d.n; i++) {
        const Anggota& a = d.data[i];
        cout << left << setw(4) << i + 1 << setw(8) << a.id << setw(26)
             << potong(a.nama, 24) << setw(22) << potong(a.prodi, 20)
             << a.sedangPinjam << " / " << MAKS_PINJAM << "\n";
    }
}
