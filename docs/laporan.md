# Laporan Tugas Akhir Individu

**Nama / Kelas:** Raka Abdul Rais Al Rezi / MKB 1A
**Judul:** Pencatat Digital Pesanan Air Galon dan Peringkat Pelanggan Terbanyak per Bulan
**Repositori:** (https://github.com/ChocoBear27/tugas-akhir-alpro-c-RakaAbdulRaisAlRezi)

## 1. Analisis masalah

**Konteks dan pengguna.** Depot air isi ulang RO milik keluarga yang baru berjalan. Penggunanya adalah pengelola depot (Ayah dan Bunda), yang mencatat tiap pesanan galon pelanggan. Volume pesanan sekitar 5 sampai 8 galon per hari.

**Masalah dan cara saat ini.** Pesanan dicatat manual di buku catatan, dengan beberapa kesulitan:
- nama pelanggan bisa sama dengan pelanggan lain, sehingga pencatat harus teliti;
- saat sibuk, pesanan lupa dicatat dan baru diingat belakangan dengan membuka riwayat WhatsApp;
- kesalahan catat dibetulkan manual dengan mencocokkan catatan karyawan dan riwayat pesanan di HP;
- untuk mengetahui pelanggan yang paling banyak memesan, galon tiap pelanggan harus dijumlahkan manual dari buku yang mencatat per pesanan.

## 2. Bukti empathize

Percakapan WhatsApp dengan Orang tua saya, 2 Desember 2026 (ringkasan):
- Pesanan biasanya dicatat di hari yang sama, tetapi saat repot sering lupa langsung mencatat.
- Mencari data kadang sulit karena ada pelanggan bernama sama.
- Informasi yang ingin diketahui tiap bulan: pemasukan dan pengeluaran.
- Menurut Ayah, pelanggan terbanyak penting untuk menjaga kepuasan pelanggan dan sebagai dasar pemberian THR.

Percakapan lanjutan dengan orang tua, 8 Desember 2026 (ringkasan): yang dibutuhkan adalah rekap **per bulan**, yaitu siapa pelanggan yang paling banyak memesan. Hasil tiap bulan dicatat orang tua, lalu THR dihitung sendiri. Karena itu rekap dibuat per bulan, bukan per periode.

## 3. Solusi dan batasan

**Solusi.** Program terminal berbahasa C dengan menu berulang yang menyediakan:
1. tambah transaksi (pelanggan baru atau pelanggan lama, tanggal, jumlah galon);
2. tampilkan semua transaksi, terurut menurut tanggal;
3. rekap bulanan: galon dan jumlah bayar tiap pelanggan, peringkat, dan total bulan itu;
4. cari pelanggan menurut sebagian nama beserta total galonnya;
5. edit transaksi;
6. hapus transaksi;
7. keluar.

**Informasi yang dihasilkan:** riwayat transaksi yang rapi dan berurutan, pelanggan terbanyak tiap bulan, dan pemasukan bulanan.

**Validasi.** Program menangani pilihan menu yang salah, ketikan bukan angka, data kosong, kapasitas penuh, dan nilai di luar rentang (bulan 1 sampai 12, tanggal, jumlah galon lebih dari 0, nomor transaksi). Angka 0 membatalkan hampir semua pertanyaan.

**Batasan.** Lihat bagian 7.

## 4. Rancangan data

Data disimpan dalam dua array of struct.

| Struct | Atribut | Keterangan |
|---|---|---|
| `pelanggan` | `namaPelanggan[50]`, `alamat[50]` | alamat membedakan pelanggan yang namanya sama |
| `transaksi` | `idPelanggan`, `tanggal`, `jumlahPesenan` | `idPelanggan` adalah nomor kotak pelanggan di array, `tanggal` berformat `TTTTBBHH` (contoh `20261207`) |

Kapasitas: `daftarPelanggan[200]` dan `daftarTransaksi[3000]`, cukup untuk sekitar satu tahun. Data contoh: Jumlah Pelanggan : 12 dan Jumlah Transaksi : 24, pada dua bulan (Mei dan Juni 2026).

**Mengapa transaksi menyimpan id, bukan nama?** Nama tidak perlu disalin di setiap transaksi, dan dua pelanggan bernama sama tetap bisa dibedakan. **Mengapa tanggal berupa angka?** Angka `TTTTBBHH` bisa dibandingkan langsung dengan `>`, dan bulan serta tahunnya diambil dengan pembagian: `tanggal / 100` memberi `TTTTBB`.

## 5. Algoritma dan pembagian fungsi

Program berjalan dalam satu perulangan menu hingga pengguna memilih 7. Setiap fitur dipisahkan menjadi fungsi dengan satu tanggung jawab.

| Fungsi | Tanggung jawab |
|---|---|
| `main` | menampilkan menu dan memanggil fungsi sesuai pilihan |
| `bacaAngka` | membaca angka dan mengulang pertanyaan jika yang diketik bukan angka |
| `pelangganBaru`, `pelangganLama` | menghasilkan id pelanggan baru atau yang dipilih dari daftar |
| `tambahTransaksi` | alur menambah transaksi |
| `tampilkanTransaksi` | menampilkan transaksi beserta nama dan alamat |
| `rekapBulananPeringkat` | rekap dan peringkat satu bulan |
| `cariPelanggan`, `search` | mencari pelanggan menurut sebagian nama |
| `editTransaksi`, `hapusTransaksi` | mengubah dan menghapus transaksi |
| `urutkanTransaksi` | mengurutkan transaksi menurut tanggal |

**Alur tambah transaksi.** Pengguna memilih pelanggan baru atau lama. Kedua pilihan menghasilkan id; jika dibatalkan, id bernilai -1 dan submenu diulang. Berikutnya tanggal dan jumlah galon dibaca dan divalidasi, transaksi disimpan di kotak kosong berikutnya, dan `urutkanTransaksi` dipanggil.

**Alur rekap bulanan.** Untuk bulan dan tahun yang dipilih, tiap transaksi bertanggal bulan itu menambah galon ke `total[idPelanggan]`. Pelanggan yang totalnya lebih dari 0 dikumpulkan dalam array `urut`, diurutkan menurun menurut total, lalu dicetak dengan peringkat (jumlah galon sama berarti peringkat sama) dan total bulan.

Pseudocode lengkap ada di [rancangan.md](rancangan.md).

## 6. Pemilihan algoritma sorting dan searching

### Sorting: insertion sort
Dipakai pada dua kriteria: (1) transaksi menurut tanggal menaik di `urutkanTransaksi`, dan (2) pelanggan menurut total galon menurun di rekap bulanan. Insertion sort mengambil satu elemen, menggeser elemen yang lebih besar ke kanan, lalu menaruh elemen itu di celah yang kosong.

Alasan pemilihan:
- **Sederhana dan mudah dijelaskan.**
- **Stabil.** Transaksi bertanggal sama tetap berurutan sesuai kapan dimasukkan.
- **Cepat untuk data yang hampir terurut.** Transaksi baru ditambahkan ke data yang sudah terurut, sehingga umumnya hanya sedikit pergeseran (mendekati O(n)).
- Jumlah data kecil (maksimal 3000 transaksi dan 200 pelanggan), jadi O(n²) pada kasus terburuk tidak menjadi masalah.

Selection sort tidak dipilih karena selalu memeriksa seluruh sisa data walaupun data hampir terurut. Dokumen tugas juga mewajibkan algoritma buatan sendiri, bukan fungsi siap pakai.

### Searching: linear search dengan pencocokan sebagian nama
`cariPelanggan` memeriksa pelanggan satu per satu dari kotak pertama sampai terakhir. Pencocokan nama dilakukan fungsi `search` buatan sendiri: kata digeser di sepanjang nama dan dicocokkan huruf demi huruf. Pengguna cukup mengetik sebagian nama dan semua pelanggan yang cocok ditampilkan beserta alamatnya, yang berguna karena nama bisa kembar.

Alasan pemilihan: data pelanggan tidak terurut menurut nama, jadi **binary search tidak dapat dipakai** kecuali data diurutkan menurut nama setiap kali ada pelanggan baru. Dengan paling banyak 200 pelanggan, linear search sudah cukup cepat. Binary search juga hanya mendukung pencarian nama lengkap atau awalan nama, sedangkan pengguna bisa hanya mengingat potongan nama dari bagian mana saja.

## 7. Batasan program

- Data **tidak disimpan ke file**, sehingga hilang saat program ditutup.
- Pengeluaran tidak dicatat, hanya pemasukan dari penjualan galon. Tidak ada stok air, utang, atau peminjaman galon.
- Rekap per bulan; program tidak menghitung total setahun maupun besaran THR.
- Pencarian membedakan huruf besar dan kecil.
- Tanggal belum memeriksa jumlah hari tiap bulan (31 Februari masih diterima).
- Harga galon tetap Rp8.000 di kode dan tidak bisa diubah lewat menu.
- Pelanggan tidak bisa diedit atau dihapus; yang bisa hanya transaksinya.
- Mengetik tanggal dengan spasi atau tanda hubung (misalnya `07-12-2026`) memunculkan pertanyaan berulang; format yang diterima `20261207`.
- Satu pengguna, tanpa GUI dan tanpa koneksi internet.

## Lampiran

- Pseudocode dan rancangan struct: [rancangan.md](rancangan.md)
- Kasus uji dan hasilnya: [pengujian.md](pengujian.md)
- Catatan proses: [catatan-proses.md](catatan-proses.md)
- Pernyataan penggunaan AI: [penggunaan-ai.md](penggunaan-ai.md)
- Kode: [`src/main.c`](../src/main.c)
