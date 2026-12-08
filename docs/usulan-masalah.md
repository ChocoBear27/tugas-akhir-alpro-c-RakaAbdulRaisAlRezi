# Usulan Masalah

**Nama / Kelas:** Raka Abdul Rais Al Rezi / MKB 1A
**Judul:** Pencatat Digital Pesanan Air Galon dan Peringkat Pelanggan Terbanyak per Bulan

## Konteks dan pengguna
Depot air isi ulang RO milik keluarga yang baru berjalan. Penggunanya adalah pengelola depot (Ayah dan Bunda), yang mencatat tiap pesanan galon pelanggan.

## Masalah dan cara saat ini
Pesanan dicatat manual di buku catatan. Kesulitan yang muncul:
- nama pelanggan bisa sama dengan pelanggan lain, sehingga pencatat harus teliti;
- saat sedang sibuk, pesanan lupa dicatat dan baru diingat belakangan dengan membuka riwayat WhatsApp;
- kesalahan catat dibetulkan manual dengan mencocokkan catatan karyawan dan riwayat pesanan di HP;
- Ayah ingin tahu siapa pelanggan yang paling banyak memesan, tetapi buku mencatat per pesanan sehingga harus dijumlahkan manual per pelanggan.

## Bukti empathize
Percakapan WhatsApp dengan Bunda, 2 Desember 2026 (ringkasan):
- Pesanan biasanya dicatat di hari yang sama, tetapi saat repot sering lupa langsung mencatat.
- Mencari data kadang sulit karena ada pelanggan dengan nama yang sama.
- Informasi yang ingin diketahui tiap bulan: pemasukan dan pengeluaran.
- Menurut Ayah, pelanggan terbanyak penting untuk menjaga kepuasan pelanggan dan sebagai dasar pemberian THR (diberikan setahun sekali saat Ramadan). Pada percakapan lanjutan (8 Desember 2026), orang tua menyatakan yang dibutuhkan hanyalah rekap per bulan; hasil tiap bulan dicatat, lalu THR dihitung sendiri.
- Perkiraan volume: sekitar 5 sampai 8 galon per hari.

## Solusi dan manfaat
Program terminal C yang:
- mencatat pesanan dengan tanggal diketik manual, mendukung pesanan yang terlambat dicatat;
- menyimpan nama dan alamat; pelanggan lama dipilih dari daftar bernomor, sehingga nama kembar tetap bisa dibedakan;
- merekap satu bulan : total galon, total pendapatan, dan peringkat pelanggan;
- mencari pelanggan dan menampilkan total galon;
- mengedit atau menghapus transaksi.
- Program tidak menghitung total setahun maupun besaran THR; pengelola mencatat hasil rekap tiap bulan dan menghitungnya sendiri.

## Batasan
- Pengeluaran tidak dicatat; hanya pemasukan dari penjualan galon.
- Tidak ada stok air, utang, atau peminjaman galon.
- Satu pengguna, tanpa GUI dan tanpa koneksi
- Data tidak tersimpan ke file, jadi hilang saat program ditutup. internet.
- Pencarian membedakan huruf besar dan kecil.
- Tanggal belum memeriksa jumlah hari tiap bulan (31 Februari masih lolos).
- Harga galon tetap Rp8.000 di kode dan tidak bisa diubah lewat menu.
- Pelanggan tidak bisa diedit atau dihapus; yang bisa hanya transaksinya.

## Rencana data
Array of struct `Pelanggan` (nama, alamat) dan `Transaksi` (idPelanggan, tanggal, jumlah). Kapasitas 200 pelanggan dan 3000 transaksi (cukup untuk sekitar satu tahun)". Struct: pelanggan (nama, alamat), transaksi (idPelanggan, tanggal sebagai angka TTTTBBHH, jumlah). Data contoh: 10 pelanggan, 24 transaksi, Mei dan Juni 2026

## Sorting
Selection sort menurun berdasarkan total galon per pelanggan pada periode yang dipilih, sehingga pelanggan terbanyak (kandidat penerima THR) langsung terlihat di urutan pertama.

## Searching
Linear search berdasarkan nama pelanggan. Karena nama bisa kembar, semua pelanggan yang cocok ditampilkan beserta alamatnya.
