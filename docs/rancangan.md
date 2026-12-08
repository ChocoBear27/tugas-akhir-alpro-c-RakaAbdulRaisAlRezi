# Rancangan Program

**Nama / Kelas:** Raka Abdul Rais Al Rezi / MKB 1A
**Judul:** Pencatat Digital Pesanan Air Galon dan Peringkat Pelanggan Terbanyak per Bulan
**Kode:** [`src/main.c`](../src/main.c)

## 1. Rancangan struct dan data

### Struct `pelanggan`

| Atribut | Tipe | Keterangan |
|---|---|---|
| `namaPelanggan` | `char[50]` | nama pelanggan |
| `alamat` | `char[50]` | alamat atau blok, membedakan pelanggan yang namanya sama |

### Struct `transaksi`

| Atribut | Tipe | Keterangan |
|---|---|---|
| `idPelanggan` | `int` | nomor kotak pelanggan di `daftarPelanggan` (mulai dari 0) |
| `tanggal` | `int` | format `TTTTBBHH`, contoh `20261207` untuk 7 Desember 2026 |
| `jumlahPesenan` | `int` | jumlah galon |

### Data global

| Nama | Tipe | Keterangan |
|---|---|---|
| `MAKS_PELANGGAN` | `#define` 200 | kapasitas pelanggan |
| `MAKS_TRANSAKSI` | `#define` 3000 | kapasitas transaksi, cukup untuk sekitar satu tahun |
| `daftarPelanggan[200]` | array of `pelanggan` | semua pelanggan |
| `daftarTransaksi[3000]` | array of `transaksi` | semua transaksi, selalu terurut menurut tanggal |
| `banyakPelanggan`, `banyakTransaksi` | `int` | jumlah kotak yang sudah terisi |
| `harga` | `int` | harga per galon, Rp8.000 |

### Hubungan antar data

```text
daftarTransaksi[i]                       daftarPelanggan[k]
+--------------------------+             +----------------------+
| idPelanggan = k  --------+------------>| namaPelanggan        |
| tanggal  = 20261207      |             | alamat               |
| jumlahPesenan = 2        |             +----------------------+
+--------------------------+
```

### Alasan rancangan
- Transaksi menyimpan **id**, bukan nama, karena dua pelanggan boleh bernama sama dan nama tidak perlu disalin di setiap transaksi.
- Tanggal disimpan sebagai **angka `TTTTBBHH`** supaya bisa dibandingkan langsung dengan `>` untuk pengurutan, dan bulan atau tahunnya bisa diambil dengan pembagian.

## 2. Daftar fungsi

| Fungsi | Tanggung jawab | Mengembalikan |
|---|---|---|
| `main` | menampilkan menu dan memanggil fungsi sesuai pilihan sampai pengguna keluar | 0 |
| `bacaAngka` | membaca bilangan bulat, mengulang pertanyaan jika yang diketik bukan angka | bilangan terbaca |
| `pelangganBaru` | meminta nama dan alamat, mendaftarkan pelanggan baru | id, atau -1 jika batal atau penuh |
| `pelangganLama` | menampilkan daftar pelanggan bernomor dan memilih salah satu | id, atau -1 jika batal atau salah |
| `tambahTransaksi` | alur menambah transaksi: pilih pelanggan, isi tanggal dan jumlah, simpan | tidak ada |
| `tampilkanTransaksi` | menampilkan seluruh transaksi beserta nama dan alamat pelanggan | tidak ada |
| `rekapBulananPeringkat` | rekap satu bulan: galon dan bayar per pelanggan, diurutkan dengan peringkat | tidak ada |
| `cariPelanggan` | mencari pelanggan menurut sebagian nama dan menampilkan total galonnya | tidak ada |
| `search` | memeriksa apakah sebuah kata terdapat di dalam teks | 1 atau 0 |
| `editTransaksi` | mengubah tanggal dan jumlah satu transaksi | tidak ada |
| `hapusTransaksi` | menghapus satu transaksi setelah konfirmasi | tidak ada |
| `urutkanTransaksi` | mengurutkan `daftarTransaksi` menaik menurut tanggal | tidak ada |

## 3. Pseudocode

Keterangan: `<-` berarti diisi dengan, `div` pembagian bulat, `mod` sisa bagi.

### `main`
```text
menu <- 0
ULANGI selama menu != 7
    tampilkan menu 1 sampai 7
    menu <- bacaAngka()
    JIKA menu = 1 MAKA tambahTransaksi()
    JIKA menu = 2 MAKA tampilkanTransaksi()
    JIKA menu = 3 MAKA rekapBulananPeringkat()
    JIKA menu = 4 MAKA cariPelanggan()
    JIKA menu = 5 MAKA editTransaksi()
    JIKA menu = 6 MAKA hapusTransaksi()
    JIKA menu = 7 MAKA tampilkan ucapan terima kasih, program selesai
    SELAIN ITU tampilkan "Nomor tidak valid"
```

### `bacaAngka`
```text
ULANGI selama pembacaan bilangan gagal
    buang semua ketikan sampai akhir baris
    JIKA input habis MAKA keluar dari program
    tampilkan "Harus angka, ulangi"
KEMBALIKAN bilangan yang terbaca
```

### `pelangganBaru`
```text
JIKA banyakPelanggan >= MAKS_PELANGGAN MAKA
    tampilkan "Kapasitas pelanggan penuh"
    KEMBALIKAN -1
baca nama
JIKA nama = "0" MAKA KEMBALIKAN -1
baca alamat
JIKA alamat = "0" MAKA KEMBALIKAN -1
simpan nama dan alamat di daftarPelanggan[banyakPelanggan]
id <- banyakPelanggan
banyakPelanggan <- banyakPelanggan + 1
KEMBALIKAN id
```

### `pelangganLama`
```text
UNTUK l dari 0 sampai banyakPelanggan - 1
    tampilkan (l + 1), nama, alamat
noLama <- bacaAngka()
JIKA noLama < 1 ATAU noLama > banyakPelanggan MAKA
    JIKA noLama != 0 MAKA tampilkan "Nomor tidak valid"
    KEMBALIKAN -1
KEMBALIKAN noLama - 1
```

### `tambahTransaksi`
```text
JIKA banyakTransaksi >= MAKS_TRANSAKSI MAKA
    tampilkan "Kapasitas data penuh", selesai
id <- -1
ULANGI selama id = -1
    tampilkan submenu: 1 Pelanggan Baru, 2 Pelanggan Lama, 0 Kembali
    pilihan <- bacaAngka()
    JIKA pilihan = 1 MAKA id <- pelangganBaru()
    JIKA pilihan = 0 MAKA selesai (kembali ke menu utama)
    JIKA pilihan = 2 MAKA id <- pelangganLama()
    SELAIN ITU tampilkan "Angka tidak valid"
t.idPelanggan <- id
ULANGI
    t.tanggal <- bacaAngka()
    JIKA t.tanggal = 0 MAKA selesai (batal)
SAMPAI tahun >= 2000 DAN bulan 1 sampai 12 DAN hari 1 sampai 31
ULANGI
    t.jumlahPesenan <- bacaAngka()
    JIKA t.jumlahPesenan = 0 MAKA selesai (batal)
SAMPAI t.jumlahPesenan > 0
daftarTransaksi[banyakTransaksi] <- t
banyakTransaksi <- banyakTransaksi + 1
urutkanTransaksi()
tampilkan "Tersimpan", total bayar = jumlahPesenan x harga
```

### `tampilkanTransaksi`
```text
JIKA banyakTransaksi = 0 MAKA tampilkan "Belum ada transaksi", selesai
cetak judul kolom
UNTUK i dari 0 sampai banyakTransaksi - 1
    t <- daftarTransaksi[i]
    p <- daftarPelanggan[t.idPelanggan]
    hari  <- t.tanggal mod 100
    bulan <- (t.tanggal div 100) mod 100
    tahun <- t.tanggal div 10000
    cetak (i + 1), hari-bulan-tahun, p.namaPelanggan, t.jumlahPesenan, p.alamat
```

### `urutkanTransaksi` (insertion sort, menaik menurut tanggal)
```text
UNTUK i dari 1 sampai banyakTransaksi - 1
    t <- daftarTransaksi[i]
    j <- i - 1
    SELAMA j >= 0 DAN daftarTransaksi[j].tanggal > t.tanggal
        daftarTransaksi[j + 1] <- daftarTransaksi[j]
        j <- j - 1
    daftarTransaksi[j + 1] <- t
```

### `search`
```text
UNTUK i dari 0 sampai akhir teks
    j <- 0
    SELAMA kata[j] belum akhir kata DAN teks[i + j] = kata[j]
        j <- j + 1
    JIKA kata[j] adalah akhir kata MAKA KEMBALIKAN 1
KEMBALIKAN 0
```

### `cariPelanggan` (linear search)
```text
baca kata
ketemu <- salah
UNTUK i dari 0 sampai banyakPelanggan - 1
    JIKA search(nama pelanggan i, kata) MAKA
        total <- 0
        UNTUK j dari 0 sampai banyakTransaksi - 1
            JIKA daftarTransaksi[j].idPelanggan = i MAKA
                total <- total + daftarTransaksi[j].jumlahPesenan
        cetak nama, alamat, total galon
        ketemu <- benar
JIKA ketemu = salah MAKA tampilkan "Pelanggan tidak ditemukan"
```

### `rekapBulananPeringkat`
```text
bulan <- bacaAngka()
JIKA bulan = 0 MAKA selesai
JIKA bulan < 1 ATAU bulan > 12 MAKA tampilkan "Bulan tidak valid", selesai
tahun <- bacaAngka()
total[] <- 0 untuk semua pelanggan, n <- 0, semua <- 0

UNTUK i dari 0 sampai banyakTransaksi - 1
    JIKA daftarTransaksi[i].tanggal div 100 = tahun x 100 + bulan MAKA
        total[idPelanggan] <- total[idPelanggan] + jumlahPesenan
        semua <- semua + jumlahPesenan

UNTUK i dari 0 sampai banyakPelanggan - 1
    JIKA total[i] > 0 MAKA urut[n] <- i, n <- n + 1

JIKA n = 0 MAKA tampilkan "Tidak ada transaksi pada bulan itu", selesai

(insertion sort, menurun menurut total galon)
UNTUK i dari 1 sampai n - 1
    id <- urut[i]
    j <- i - 1
    SELAMA j >= 0 DAN total[urut[j]] < total[id]
        urut[j + 1] <- urut[j]
        j <- j - 1
    urut[j + 1] <- id

peringkat <- 0
UNTUK i dari 0 sampai n - 1
    JIKA i = 0 ATAU total[urut[i]] != total[urut[i - 1]] MAKA
        peringkat <- i + 1               (jumlah sama = peringkat sama)
    cetak peringkat, nama, galon, bayar = galon x harga
cetak total bulan: semua galon dan semua x harga
```

### `editTransaksi`
```text
JIKA banyakTransaksi = 0 MAKA tampilkan "Belum ada transaksi", selesai
tampilkanTransaksi()
no <- bacaAngka()
JIKA no < 1 ATAU no > banyakTransaksi MAKA
    JIKA no != 0 MAKA tampilkan "Nomor tidak valid"
    selesai
t <- salinan daftarTransaksi[no - 1]
ULANGI t.tanggal <- bacaAngka() (0 = batal) SAMPAI tanggal valid
ULANGI t.jumlahPesenan <- bacaAngka() (0 = batal) SAMPAI jumlah > 0
daftarTransaksi[no - 1] <- t
urutkanTransaksi()
tampilkan "Transaksi diubah"
```

### `hapusTransaksi`
```text
JIKA banyakTransaksi = 0 MAKA tampilkan "Belum ada transaksi", selesai
tampilkanTransaksi()
no <- bacaAngka()
JIKA no < 1 ATAU no > banyakTransaksi MAKA
    JIKA no != 0 MAKA tampilkan "Nomor tidak valid"
    selesai
tampilkan "Yakin hapus nomor no? (1 = ya, 0 = batal)"
JIKA bacaAngka() != 1 MAKA selesai
UNTUK i dari no - 1 sampai banyakTransaksi - 2
    daftarTransaksi[i] <- daftarTransaksi[i + 1]       (geser ke kiri)
banyakTransaksi <- banyakTransaksi - 1
tampilkan "Transaksi dihapus"
```

## 4. Satu kendala dan upaya perbaikannya

**Kendala.** Mengetik huruf pada pertanyaan yang meminta angka membuat program berputar tanpa henti.

**Penyebab.** `scanf ("%d")` gagal membaca huruf, tetapi huruf itu tetap tertinggal di antrean input. Pada putaran berikutnya `scanf` membaca huruf yang sama, gagal lagi, dan seterusnya.

**Perbaikan.** Membuat fungsi `bacaAngka`: jika pembacaan gagal, sisa ketikan dibuang sampai akhir baris, lalu pengguna diminta mengetik ulang. Semua pembacaan angka (menu, submenu, tanggal, jumlah, nomor transaksi) kini memanggil fungsi ini.

```c
// Sebelum
scanf ("%d" , &menu) ;

// Sesudah
menu = bacaAngka () ;
```

Rincian kendala lain ada di [catatan-proses.md](catatan-proses.md).

## 5. Kode yang dapat dijalankan

Program yang dapat dijalankan ada di [`src/main.c`](../src/main.c).

```text
gcc -Wall -Wextra src\main.c -o depot
.\depot
```
