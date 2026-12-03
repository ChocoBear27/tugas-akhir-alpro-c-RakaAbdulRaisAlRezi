# Catatan Proses

## Entri 1: 1 Desember 2026, Tahap 1 (Usulan masalah)

**Pekerjaan.** Memilih masalah: pencatatan pesanan galon di depot air keluarga yang masih manual di buku. Oleh karena itu ingin membuat sistem pencatatan digital agar memudahkan orang tua saya. Menentukan data yang diolah (nama pelanggan, tanggal, jumlah galon), pengolahan (rekap dan peringkat pelanggan), sorting, searching, dan merancang menu program.

**Keputusan.**
- Tambah transaksi dibagi menjadi pelanggan baru (input nama) dan pelanggan lama (pilih dari daftar bernomor, supaya tidak salah ketik).
- Tanggal bisa "Hari ini" atau manual. Tanggal masa depan memunculkan konfirmasi Ya/Tidak.
- Angka 0 berarti batal/kembali di setiap pilihan.
- Edit dan hapus hanya untuk 20 transaksi terakhir.

**Perubahan.** Menu "Peringkat pelanggan" tadinya berdiri sendiri (8 menu), lalu digabung ke Rekap bulanan (7 menu). Sorting tetap ada karena wajib, tapi sekarang bagian dari hasil rekap.

## Entri 2: 1 sampai 2 Desember 2026, Tahap 2 (Persiapan repo dan lingkungan)

**Pekerjaan.** Membuat repo GitHub publik, mengecek compiler (gcc 16.1.0 dari MSYS2, Windows PowerShell 5.1), memasang git, membuat struktur folder, `.gitignore`, program hello world, lalu commit dan push pertama.

**Kendala dan perbaikan.**
- **git tidak dikenali** setelah diinstal (1 Desember). Dugaan penyebab: PowerShell dibuka sebelum instalasi selesai, jadi belum mengenali lokasi git. Perbaikan: [isi cara yang akhirnya berhasil].
- **Folder salah nama** (2 Desember). Kata `mkdir` ikut terketik sebagai nama folder.
  - Sebelum: `mkdir src` (nama folder)
  - Sesudah: `src`, diperbaiki dengan `Rename-Item "mkdir src" src`
- **Login GitHub terputus** saat push pertama karena tab browser tertutup. Perbaikan: batalkan dengan Ctrl+C, jalankan `git push` lagi, dan selesaikan login sampai muncul tanda berhasil.

## Entri 3: 2 Desember 2026, Tahap 2 (Perubahan rancangan setelah bukti empathize)

**Pekerjaan.** Mewawancarai Bunda lewat WhatsApp (2 Desember), lalu mencocokkan jawabannya dengan rancangan.

**Temuan yang membuat rancangan berubah.**
- Dua pelanggan berbeda bisa bernama sama. Rancangan awal menolak nama yang sudah ada, jadi itu salah.
- THR diberikan setahun sekali saat Ramadan, sehingga yang dilihat adalah periode yang lebih panjang dari satu bulan.
- Volume sekitar 5 sampai 8 galon per hari, jadi kapasitas 500 transaksi terlalu kecil untuk satu tahun.
- Spreadsheet lama sudah tidak dipakai, jadi rujukannya dihapus dari usulan.

**Perubahan (sebelum dan sesudah).**
```c
// Sebelum
typedef struct { char nama[30]; } Pelanggan;
// Sesudah: pelanggan dibedakan dari nama dan alamat
typedef struct { char nama[30]; char alamat[20]; } Pelanggan;
```
- Rekap: dari "satu bulan" menjadi "periode" (bulan awal sampai bulan akhir, satu bulan tetap bisa).
- Kapasitas: transaksi 500 menjadi 3000, pelanggan 100 menjadi 200.


