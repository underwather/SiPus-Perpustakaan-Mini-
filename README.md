SiPus - Sistem Peminjaman Perpustakaan Mini
Mata kuliah : Pemrograman dan Struktur Data
Kelompok    : 8
Anggota 1   : Kadek Nicholas Setiawan / 260530911078
Anggota 2   : Putu Darrel Pramana Putra / 260530911153
Repositori  : https://github.com/underwather/SiPus-Perpustakaan-Mini-

KOMPILASI (C++17, GCC/MinGW)
  make                      -> menghasilkan ./sipus dan ./uji
  atau manual:
  g++ -std=c++17 -Wall -Wextra -o sipus main.cpp util.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp
  g++ -std=c++17 -Wall -Wextra -o uji uji.cpp util.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp

MENJALANKAN
  ./sipus     program utama (menu 9 -> 2 mengisi data contoh untuk demo)
  ./uji       pengujian otomatis (52 kasus uji)

PENGUJIAN MEMORI
  make asan
  ./uji_asan
  ./sipus_asan < bukti/sesi_masukan.txt
  atau: valgrind --leak-check=full ./uji

BERKAS
  sipus.h       tipe data (struct), konstanta, prototipe
  util.cpp      fungsi bantu string, angka, tanggal
  buku.cpp      F1 (kelola buku), F5 (cari, binary search rekursif), F6 (urut manual)
  anggota.cpp   F2 (kelola anggota)
  transaksi.cpp F3 (pinjam), F4 (kembali + denda), F8 (total denda & riwayat rekursif)
  laporan.cpp   F7 (rekap int[5][12], total baris/kolom, kategori terpopuler)
  berkas.cpp    fitur tambahan: simpan/muat <fstream> + data contoh
  main.cpp      menu dan validasi masukan
  uji.cpp       pengujian otomatis
