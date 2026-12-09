# Pengujian

**Nama / Kelas:** Raka Abdul Rais Al Rezi / MKB 1A

## Lingkungan dan cara menguji

- **Compiler:** gcc 16.1.0 (MSYS2 UCRT64), Windows PowerShell 5.1
- **Perintah kompilasi:** `gcc -Wall -Wextra src\main.c -o depot`
- **Menjalankan:** `.\depot`
- **Data awal:** 12 pelanggan dan 24 transaksi contoh (Mei dan Juni 2026), dimuat langsung di kode.
- Data **tidak tersimpan ke file**, jadi **jalankan ulang program untuk setiap kasus uji** supaya data kembali ke keadaan awal.
- Masukan ditulis berurutan, dipisahkan Enter. Contoh `1, 2, 1` berarti ketik `1` Enter, `2` Enter, `1` Enter.
- Hasil yang diharapkan memakai data awal di atas. Kalau nama di datamu berbeda, sesuaikan namanya (angkanya tetap sama selama jumlah galon dan tanggalnya tidak diubah).

## Hasil pengujian

| No | Skenario / input | Hasil diharapkan | Hasil aktual | Status | Catatan |
|---|---|---|---|---|---|
| 1 | **Alur normal, pelanggan lama.** Menu `1, 2, 1, 20260630, 3`, lalu menu `2` | Muncul "Tersimpan! Total bayar = 24000". Menu 2 menampilkan 25 baris; baris terakhir: `25  30-06-2026  arul  3  Blok H2 no 12` | "Tersimpan! Total bayar = 24000" & "25   30-06-2026   arul            3        Blok H2 no 12" | Berhasil | |
| 2 | **Alur normal, pelanggan baru dengan nama berspasi.** Menu `1, 1, fauzi B, Blok Z no 9, 20260701, 2`, lalu menu `4, Uji` | "Tersimpan! Total bayar = 16000". Pencarian menampilkan `fauzi B (Blok Z no 9) - total 2 galon` | "Tersimpan! Total bayar = 16000" & "26   01-07-2026   fauzi B         2        Blok Z no 9" | Berhasil | nama dan alamat memakai spasi |
| 3 | **Belum ada data.** Hapus semua transaksi: menu `6`, nomor `1`, konfirmasi `1`, ulangi 24 kali. Lalu menu `2` | "Transaksi dihapus." muncul 24 kali, lalu menu 2 menampilkan "Belum ada transaksi." | "Transaksi dihapus." & "Belum ada transaksi." | Berhasil | cara cepat di bagian bawah |
| 4 | **Pencarian ditemukan.** Menu `4, arul`; ulangi dengan `4, epan` | `arul (Blok H2 no 12) - total 8 galon`; `epan bejo (Blok F4 no 6) - total 2 galon` | "arul (Blok H2 no 12) - total 8 galon" & "epan bejo (Blok F4 no 6) - total 2 galon" | Berhasil | `epan` membuktikan pencocokan sebagian nama |
| 5 | **Pencarian tidak ditemukan.** Menu `4, zzz` | "Pelanggan tidak ditemukan." | "Pelanggan tidak ditemukan." | Berhasil | |
| 6 | **Pengurutan dari urutan awal yang belum teratur.** Menu `1, 2, 1, 20260501, 1`, lalu menu `2` | Tanggal 01-05-2026 lebih lama dari semua data, tetapi dimasukkan paling akhir. Menu 2 menampilkan 25 baris: baris 1 = `01-05-2026  arul  1`, baris 2 = `04-05-2026  arul  2`, baris 25 = `29-06-2026  arul  1` | "1    01-05-2026   arul            1        Blok H2 no 12" | Berhasil | membuktikan `urutkanTransaksi` |
| 7 | **Rekap bulanan.** Menu `3, 5, 2026`; lalu menu `3, 1, 2026` | Rekap 05-2026: peringkat 1 `arga` 9 galon (72000); 2 `arul` 5; 3 `rizki` 4 dan `khaila` 4 (peringkat sama); 5 `azril` 3; 6 `adel` 2; 7 `muti` 1 dan `epan bejo` 1; "Total bulan ini : 29 galon, 232000". Bulan 1: "Tidak ada transaksi pada 01-2026." | Rekap 05-2026: peringkat 1 `arga` 9 galon (72000); 2 `arul` 5; 3 `rizki` 4 dan `khaila` 4 (peringkat sama); 5 `azril` 3; 6 `adel` 2; 7 `muti` 1 dan `epan bejo` 1; "Total bulan ini : 29 galon, 232000". Bulan 1: "Tidak ada transaksi pada 01-2026." | Berhasil | peringkat kembar dan bulan tanpa data |
| 8 | **Menu salah dan ketikan bukan angka.** Menu `9`, lalu `abc`, lalu `7` | `9` menampilkan "Nomor Tidak Valid, Silahkan Pilih Ulang". `abc` menampilkan "Harus angka, ulangi :" tanpa berputar terus. `7` keluar dengan ucapan terima kasih | "Nomor Tidak Valid, Silahkan Pilih Ulang" & "Harus angka, ulangi :" | Berhasil | validasi pilihan menu |
| 9 | **Nilai di luar rentang.** Menu `1, 2, 1, 20261345, 20260630, -2, 0`, lalu menu `2` | Pertanyaan Tanggal muncul dua kali (20261345 ditolak karena bulan 13). Pertanyaan Jumlah muncul dua kali (`-2` ditolak, `0` membatalkan). Tidak ada "Tersimpan". Menu 2 masih 24 baris, baris terakhir `24  29-06-2026  arul  1` | Sesuai, code muncul dua kali | Berhasil | validasi tanggal dan jumlah |
| 10 | **Edit transaksi.** Menu `5, 1, 20260620, 5`, lalu menu `2` | "Transaksi diubah." Transaksi nomor 1 (04-05-2026, 2 galon) menjadi 20-06-2026 dengan 5 galon dan pindah ke nomor 20 sesuai urutan tanggal. Total tetap 24 baris | "Transaksi diubah." & "21   20-06-2026   arul            5        Blok H2 no 12" | Berhasil | edit memanggil `urutkanTransaksi` |
| 11 | **Hapus transaksi.** Menu `6, 1, 1`, lalu menu `2`. Ulangi dengan konfirmasi `0` | "Transaksi dihapus." Menu 2 menampilkan 23 baris, baris 1 = `06-05-2026  azril  1`. Dengan konfirmasi `0`, data tidak berubah (baris 1 tetap `04-05-2026  arul  2`) | "Transaksi dihapus." & Sesuai, code benar benar terhapus | Berhasil | |
| 12 | **Kapasitas penuh.** Pada salinan `main.c`, ubah `#define MAKS_TRANSAKSI 3000` menjadi `24`, kompilasi sebagai `depot_penuh`, lalu menu `1` | "Kapasitas Data Penuh", lalu kembali ke menu utama | "Kapasitas Data Penuh" | Berhasil | memakai salinan, bukan program final; jangan di-push |

**Ringkasan:** Total ada 13 dari 13 kasus berhasil. Kegagalan dan penyebabnya: tidak ada.
