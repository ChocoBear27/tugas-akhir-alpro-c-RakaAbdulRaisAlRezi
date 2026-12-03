# Usulan Masalah

**Nama / Kelas:** [isi nama lengkap] / [isi kelas]
**Judul:** Pencatat Digital Pesanan Air Galon dan Peringkat Pelanggan Terbanyak per Periode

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
- Menurut Ayah, pelanggan terbanyak penting untuk menjaga kepuasan pelanggan dan sebagai dasar pemberian THR. THR diberikan setahun sekali saat Ramadan, sehingga yang dilihat adalah periode yang lebih panjang dari satu bulan.
- Perkiraan volume: sekitar 5 sampai 8 galon per hari.

## Solusi dan manfaat
Program terminal C yang:
- mencatat pesanan dengan tanggal hari ini atau tanggal manual (untuk pesanan yang terlambat dicatat);
- membedakan pelanggan berdasarkan nama dan alamat/blok;
- merekap satu periode (satu bulan atau beberapa bulan, misalnya setahun): total galon, total pendapatan, dan peringkat pelanggan;
- mencari pelanggan dan menampilkan total galon serta pesanan terakhirnya;
- mengedit atau menghapus 20 pesanan terakhir, dan menyimpan data ke file teks.

## Batasan
- Pengeluaran tidak dicatat; hanya pemasukan dari penjualan galon.
- Tidak ada stok air, utang, atau peminjaman galon.
- Pesanan yang lebih lama dari 20 terakhir tidak bisa diedit lewat program.
- Satu pengguna, tanpa GUI dan tanpa koneksi internet.

## Rencana data
Array of struct `Pelanggan` (nama, alamat) dan `Transaksi` (idPelanggan, tanggal, jumlah). Kapasitas [isi, misalnya 200 pelanggan dan 3000 transaksi, cukup untuk sekitar satu tahun]. Data contoh: lebih dari 20 transaksi anonim ("Pelanggan A", dst.) di minimal dua bulan.

## Sorting
Selection sort menurun berdasarkan total galon per pelanggan pada periode yang dipilih, sehingga pelanggan terbanyak (kandidat penerima THR) langsung terlihat di urutan pertama.

## Searching
Linear search berdasarkan nama pelanggan. Karena nama bisa kembar, semua pelanggan yang cocok ditampilkan beserta alamatnya.
