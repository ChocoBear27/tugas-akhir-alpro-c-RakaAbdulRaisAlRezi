# tugas-akhir-alprog-c-RakaAbdulRaisAlRezi

# Pencatat Digital Pesanan Air Galon dan Peringkat Pelanggan Terbanyak per Bulan

**Nama / Kelas:** Raka Abdul Rais Al Rezi / MKB 1A
**Mata kuliah:** Algoritma dan Pemrograman C, Tugas Akhir Individu
**Video presentasi:** [(https://drive.google.com/drive/folders/1JuGOsU5_jfk-RbbsO9gUbx9QoZwHKumc?usp=drive_link)]

## Ringkasan

**Masalah.** Depot air isi ulang RO milik keluarga mencatat pesanan galon secara manual di buku. Pesanan sering terlambat dicatat, nama pelanggan bisa kembar, dan untuk mengetahui pelanggan yang paling banyak memesan, galon tiap pelanggan harus dijumlahkan manual.

**Calon pengguna.** Pengelola depot (Orang Tua Saya).

**Solusi.** Program terminal berbahasa C yang mencatat pesanan, menampilkannya terurut menurut tanggal, merekap satu bulan (galon, jumlah bayar, dan peringkat pelanggan), serta mencari pelanggan menurut sebagian nama.

**Batasan.** Data tidak disimpan ke file, hanya pemasukan yang dicatat, rekap hanya per bulan, dan pencarian membedakan huruf besar dan kecil. Daftar lengkap ada di bagian Keterbatasan.

## Fitur dan pemetaan konsep

Seluruh kode ada di [`src/main.c`](src/main.c).

| Menu | Fitur | Fungsi |
|---|---|---|
| 1 | Tambah transaksi (pelanggan baru atau lama) | `tambahTransaksi`, `pelangganBaru`, `pelangganLama` |
| 2 | Tampilkan semua transaksi | `tampilkanTransaksi` |
| 3 | Rekap bulanan dan peringkat pelanggan | `rekapBulananPeringkat` |
| 4 | Cari pelanggan | `cariPelanggan`, `search` |
| 5 | Edit transaksi | `editTransaksi` |
| 6 | Hapus transaksi | `hapusTransaksi` |
| 7 | Keluar | `main` |

| Konsep | Lokasi di `src/main.c` |
|---|---|
| **Fungsi** (11 fungsi buatan sendiri di luar `main`) | `bacaAngka`, `pelangganBaru`, `pelangganLama`, `tambahTransaksi`, `tampilkanTransaksi`, `rekapBulananPeringkat`, `cariPelanggan`, `search`, `editTransaksi`, `hapusTransaksi`, `urutkanTransaksi` |
| **Array of struct** | `struct pelanggan` dan `struct transaksi`; array `daftarPelanggan[200]` dan `daftarTransaksi[3000]` di bagian atas berkas |
| **Sorting** (insertion sort, buatan sendiri) | `urutkanTransaksi`: transaksi menurut tanggal menaik. `rekapBulananPeringkat`: pelanggan menurut total galon menurun |
| **Searching** (buatan sendiri) | `cariPelanggan`: linear search atas pelanggan. `search`: pencocokan sebagian nama huruf demi huruf |
| **Validasi** | `bacaAngka` (bukan angka), pilihan menu salah, data kosong, kapasitas penuh, bulan, tanggal, jumlah, dan nomor di luar rentang |
| **Input-output, percabangan, perulangan** | di seluruh fungsi, dengan menu berulang di `main` |

Kapasitas: 200 pelanggan dan 3000 transaksi. Data contoh: 12 pelanggan dan 24 transaksi pada Mei dan Juni 2026.

## Cara menjalankan

**Lingkungan pengujian:** gcc 16.1.0 (MSYS2 UCRT64), Windows PowerShell 5.1.

```text
gcc -Wall -Wextra src\main.c -o depot
.\depot
```

Ketentuan masukan:
- Tanggal ditulis `TTTTBBHH` tanpa spasi atau tanda hubung, misalnya `20261207` untuk 7 Desember 2026.
- Angka `0` membatalkan hampir semua pertanyaan.
- Data hanya ada selama program berjalan; setiap dijalankan ulang, data kembali ke data contoh.

## Contoh penggunaan

Menambah pelanggan baru dengan satu transaksi, lalu mencarinya (masukan pengguna di kanan tanda `<<`):

```text
 == Pencatatan Digital Isi Ulang Air ===
Pilih dan Masukkan Nomor Menu = 1                            << menu tambah

Menu Tambah Transaksi
pilih nomor menu : 1                                         << pelanggan baru
Ketik Nama Pelanggan (0 = kembali) : Pelanggan Uji
Ketik Alamat Pelanggan (0 = kembali) : Blok Z no 9
Tanggal (Contoh 20261207) (Ketik 0 jika ingin batal) : 20260701
Jumlah Galon (Ketik 0 jika ingin batal) : 2
Tersimpan! Total bayar = 16000

Pilih dan Masukkan Nomor Menu = 4                            << menu cari
Ketik nama yang dicari : Uji
Pelanggan Uji (Blok Z no 9) - total 2 galon
```

## Dokumentasi

| Dokumen | Berkas |
|---|---|
| Usulan masalah | [`docs/usulan-masalah.md`](docs/usulan-masalah.md) |
| Rancangan (struct, daftar fungsi, pseudocode) | [`docs/rancangan.md`](docs/rancangan.md) |
| Laporan | [`docs/laporan.md`](docs/laporan.md) |
| Pengujian | [`docs/pengujian.md`](docs/pengujian.md) |
| Catatan proses | [`docs/catatan-proses.md`](docs/catatan-proses.md) |
| Pernyataan penggunaan AI | [`docs/penggunaan-ai.md`](docs/penggunaan-ai.md) |

## Keterbatasan

- Data tidak disimpan ke file, sehingga hilang saat program ditutup.
- Hanya pemasukan dari penjualan galon yang dicatat; tidak ada pengeluaran, stok, utang, atau peminjaman galon.
- Rekap per bulan; tidak ada total setahun maupun perhitungan THR.
- Pencarian membedakan huruf besar dan kecil.
- Tanggal belum memeriksa jumlah hari tiap bulan (31 Februari masih diterima), dan format selain `TTTTBBHH` (misalnya `07-12-2026`) membuat pertanyaan berulang.
- Harga galon tetap Rp8.000 di kode.
- Pelanggan tidak bisa diedit atau dihapus; yang bisa hanya transaksinya.
- Satu pengguna, tanpa GUI dan tanpa koneksi internet.

## Sumber pustaka dan bantuan

- Pustaka standar C: `stdio.h` (`printf`, `scanf`, `getchar`), `string.h` (`strcmp`), dan `stdlib.h` (`exit`).
- Algoritma sorting dan searching ditulis sendiri; tidak memakai `qsort`, `bsearch`, atau `strstr`.
- Bantuan AI (Claude) dijelaskan di [`docs/penggunaan-ai.md`](docs/penggunaan-ai.md).
- Sumber belajar atau kode lain: Asisten Diskusi dan Code Reviewer (Claude.ai), Buku "BAHASA C OSN untuk Oliampiade Komputer Informatika by Singgih Satrio Wibowo", dan Beberapa referensi Pembelajaran Bahasa C dari internet.
