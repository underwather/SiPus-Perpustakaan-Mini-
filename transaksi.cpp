
#include "sipus.h"
#include <iomanip>
#include <iostream>

void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Transaksi[kapasitasAwal]();
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

bool tambahTransaksi(DaftarTransaksi& d, const Transaksi& tr) {
    pastikanKapasitas(d.data, d.n, d.kapasitas);
    d.data[d.n++] = tr;
    return true;
}

Status pinjamBukuStatus(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                        const string& idAg, const string& kodeBk,
                        const Tanggal& tgl) {
    if (!tanggalValid(tgl)) return ERR_TANGGAL;

    Anggota* ag = cariAnggota(a, idAg);
    if (ag == nullptr) return ERR_ANGGOTA;

    Buku* bk = cariKode(b, kodeBk);
    if (bk == nullptr) return ERR_BUKU;

    if (bk->stok <= 0) return ERR_STOK;
    if (ag->sedangPinjam >= MAKS_PINJAM) return ERR_BATAS;

    Transaksi tr;
    tr.nomor = (t.n > 0) ? t.data[t.n - 1].nomor + 1 : 1;
    tr.idAnggota = idAg;
    tr.kodeBuku = kodeBk;
    tr.tglPinjam = tgl;
    tr.tglKembali = Tanggal{0, 0, 0};
    tr.selesai = false;
    tr.denda = 0;

    tambahTransaksi(t, tr);

    bk->stok--;
    bk->totalDipinjam++;
    ag->sedangPinjam++;

    return STATUS_OK;
}

bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk,
                const Tanggal& tgl) {
    return pinjamBukuStatus(t, b, a, idAg, kodeBk, tgl) == STATUS_OK;
}

Status kembalikanBukuStatus(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                            int nomor, const Tanggal& tgl,
                            int& denda, int& hariTerlambat) {
    denda = 0;
    hariTerlambat = 0;

    Transaksi* tr = nullptr;

    for (int i = 0; i < t.n; i++) {
        if (t.data[i].nomor == nomor) {
            tr = &t.data[i];
            break;
        }
    }

    if (tr == nullptr || tr->selesai) return ERR_TRANSAKSI;

    if (!tanggalValid(tgl) || selisihHari(tr->tglPinjam, tgl) < 0)
        return ERR_TANGGAL;

    Buku* bk = cariKode(b, tr->kodeBuku);
    if (bk == nullptr) return ERR_BUKU;

    Anggota* ag = cariAnggota(a, tr->idAnggota);
    if (ag == nullptr) return ERR_ANGGOTA;

    int lama = selisihHari(tr->tglPinjam, tgl);
    hariTerlambat = (lama > LAMA_PINJAM) ? lama - LAMA_PINJAM : 0;
    denda = hariTerlambat * DENDA_HARIAN;

    tr->tglKembali = tgl;
    tr->selesai = true;
    tr->denda = denda;

    bk->stok++;
    bk->totalDipinjam--;
    ag->sedangPinjam--;

    return STATUS_OK;
}

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl) {
    int denda, terlambat;

    return kembalikanBukuStatus(
        t, b, a, nomor, tgl, denda, terlambat
    ) == STATUS_OK;
}

void tampilTransaksiAktif(const DaftarTransaksi& t) {
    cout << "Transaksi yang masih berjalan:\n";

    int jumlah = 0;

    for (int i = 0; i < t.n; i++) {
        const Transaksi& tr = t.data[i];

        if (tr.selesai) continue;

        cout << "  No " << tr.nomor << " | "
             << tr.idAnggota << " | "
             << tr.kodeBuku
             << " | pinjam " << formatTanggal(tr.tglPinjam)
             << " | batas "
             << formatTanggal(tambahHari(tr.tglPinjam, LAMA_PINJAM))
             << "\n";

        jumlah++;
    }

    if (jumlah == 0) cout << "  (tidak ada)\n";
}

int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) return 0;

    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

int riwayatAnggotaRekursif(const Transaksi arr[], int n,
                           const string& idAnggota, bool cetak) {
    if (n <= 0) return 0;

    int jumlah = riwayatAnggotaRekursif(
        arr, n - 1, idAnggota, cetak
    );

    const Transaksi& tr = arr[n - 1];

    if (tr.idAnggota == idAnggota) {
        if (cetak) {
            cout << "  No " << tr.nomor
                 << " | " << tr.kodeBuku
                 << " | pinjam " << formatTanggal(tr.tglPinjam)
                 << " | kembali "
                 << (tr.selesai ? formatTanggal(tr.tglKembali)
                                : string("belum"))
                 << " | denda Rp" << tr.denda << "\n";
        }

        jumlah++;
    }

    return jumlah;
}

void inisialisasi(StackUndo& s, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;

    s.data = new UndoAksi[kapasitasAwal]();
    s.n = 0;
    s.kapasitas = kapasitasAwal;
}

void bebaskan(StackUndo& s) {
    delete[] s.data;
    s.data = nullptr;
    s.n = 0;
    s.kapasitas = 0;
}

Status pinjamBukuDenganUndo(DaftarTransaksi& t, DaftarBuku& b,
                            DaftarAnggota& a, StackUndo& s,
                            const string& idAg, const string& kodeBk,
                            const Tanggal& tgl) {
    pastikanKapasitas(s.data, s.n, s.kapasitas);

    Status hasil = pinjamBukuStatus(t, b, a, idAg, kodeBk, tgl);

    if (hasil != STATUS_OK) return hasil;

    UndoAksi aksi;
    aksi.jenis = UNDO_PINJAM;
    aksi.transaksi = t.data[t.n - 1];

    s.data[s.n++] = aksi;

    return STATUS_OK;
}

Status kembalikanBukuDenganUndo(DaftarTransaksi& t, DaftarBuku& b,
                                DaftarAnggota& a, StackUndo& s,
                                int nomor, const Tanggal& tgl,
                                int& denda, int& hariTerlambat) {
    Transaksi* tr = nullptr;

    for (int i = 0; i < t.n; i++) {
        if (t.data[i].nomor == nomor) {
            tr = &t.data[i];
            break;
        }
    }

    if (tr == nullptr || tr->selesai) return ERR_TRANSAKSI;

    Transaksi transaksiLama = *tr;

    pastikanKapasitas(s.data, s.n, s.kapasitas);

    Status hasil = kembalikanBukuStatus(
        t, b, a, nomor, tgl, denda, hariTerlambat
    );

    if (hasil != STATUS_OK) return hasil;

    UndoAksi aksi;
    aksi.jenis = UNDO_KEMBALI;
    aksi.transaksi = transaksiLama;

    s.data[s.n++] = aksi;

    return STATUS_OK;
}

bool undoTransaksi(StackUndo& s, DaftarTransaksi& t,
                   DaftarBuku& b, DaftarAnggota& a) {
    if (s.n == 0) return false;

    const UndoAksi& aksi = s.data[s.n - 1];
    const Transaksi& trUndo = aksi.transaksi;

    Buku* bk = cariKode(b, trUndo.kodeBuku);
    Anggota* ag = cariAnggota(a, trUndo.idAnggota);

    if (bk == nullptr || ag == nullptr) return false;

    int indeks = -1;

    for (int i = 0; i < t.n; i++) {
        if (t.data[i].nomor == trUndo.nomor &&
            t.data[i].idAnggota == trUndo.idAnggota &&
            t.data[i].kodeBuku == trUndo.kodeBuku) {
            indeks = i;
            break;
        }
    }

    if (indeks == -1) return false;

    if (aksi.jenis == UNDO_PINJAM) {
        if (t.data[indeks].selesai) return false;

        bk->stok++;
        bk->totalDipinjam--;
        ag->sedangPinjam--;

        for (int i = indeks; i < t.n - 1; i++) {
            t.data[i] = t.data[i + 1];
        }

        t.n--;
    } else {
        if (!t.data[indeks].selesai) return false;

        t.data[indeks] = aksi.transaksi;

        bk->stok--;
        bk->totalDipinjam++;
        ag->sedangPinjam++;
    }

    s.n--;

    return true;
}
