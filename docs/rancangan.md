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

## 6. Code Non-Finale
``` c
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define MAKS_PELANGGAN 200
#define MAKS_TRANSAKSI 3000

struct pelanggan
{
    char namaPelanggan[50] ;
    char alamat[50] ;
};

struct transaksi
{
    int idPelanggan ;
    int tanggal ;
    int jumlahPesenan ;
};

struct pelanggan daftarPelanggan[MAKS_PELANGGAN] =
{
    {"arul" , "Blok h2 no 12"},
    {"azril" , "Blok h4 no 3"}
};

struct transaksi daftarTransaksi[MAKS_TRANSAKSI] =
{
    {0 , 20261212 , 2},
    {1 , 20261213 , 1}
};

int banyakPelanggan = 2 ;
int banyakTransaksi = 2 ;
int harga = 8000 ;

void tambahTransaksi () ;
void tampilkanTransaksi () ;
void rekapBulananPeringkat () ;
void cariPelanggan () ;
void editTransaksi () ;
void hapusTransaksi () ;
void urutkanTransaksi () ;

int pelangganBaru () ;
int pelangganLama () ;

int bacaAngka ()
{
    int n ;
    while (scanf ("%d" , &n) != 1)
    {
        int c ;
        while ((c = getchar ()) != '\n' && c != EOF) ;
        if (c == EOF) exit (0) ;
        printf ("Harus angka, ulangi : ") ;
    }
    return n ;
}

int main () 
{
    int menu = 0 ;

    while (menu != 7)
    {
        printf ("\n == Pencatatan Digital Isi Ulang Air ===\n") ;
        printf ("1. Tambah Transaksi\n") ;
        printf ("2. Tampilkan Semua Transaksi\n") ;
        printf ("3. Rekap Bulanan dan Peringkat Pelanggan\n") ;
        printf ("4. Cari Pelanggan\n") ;
        printf ("5. Edit Transaksi\n") ; 
        printf ("6. Hapus Riwayat Transaksi\n") ;
        printf ("7. Keluar\n") ;
        printf ("Pilih dan Masukkan Nomor Menu = ") ;
        menu = bacaAngka () ;
        
        if (menu == 1)
        {
            tambahTransaksi() ;
        }
        else if (menu == 2)
        {
            tampilkanTransaksi() ;
        }
        else if (menu == 3)
        {
            rekapBulananPeringkat() ;
        }
        else if (menu == 4)
        {
            cariPelanggan() ;
        }
        else if (menu == 5)
        {
            editTransaksi() ;
        }
        else if (menu == 6) 
        {
            hapusTransaksi() ;
        }
        else if (menu == 7)
        {
            printf ("\nTerimakasih telah Menggunakan Sistem Pencatatan Digital.\n") ;
            return 0 ;
        }
        else 
        {
            printf ("\nNomor Tidak Valid, Silahkan Pilih Ulang\n") ;
        }
    }
}

int pelangganBaru () 
{
    if (banyakPelanggan >= MAKS_PELANGGAN)
    {
        printf ("\nKapasitas Pelanggan Penuh\n") ;
        return -1 ;
    }

    printf ("\nKetik Nama Pelanggan (0 = kembali) : ") ;
    scanf (" %49[^\n]" , daftarPelanggan[banyakPelanggan].namaPelanggan) ;
    if (strcmp (daftarPelanggan[banyakPelanggan].namaPelanggan , "0") == 0)
        return -1 ;

    printf ("\nKetik Alamat Pelanggan (0 = kembali) : ") ;
    scanf (" %49[^\n]" , daftarPelanggan[banyakPelanggan].alamat) ;
    if (strcmp (daftarPelanggan[banyakPelanggan].alamat , "0") == 0)
        return -1 ;
    
    return banyakPelanggan++ ;
}

int pelangganLama ()
{
    for (int l = 0 ; l < banyakPelanggan ; l++)
    {
        printf ("%d. %s (%s)\n" , l+1 , daftarPelanggan[l].namaPelanggan , daftarPelanggan[l].alamat) ;
    }
    
    int noLama ;
    printf ("\nPilih Nomor Pelanggan : ") ;
    noLama = bacaAngka () ;

        if (noLama < 1 || noLama > banyakPelanggan)
    {
        if (noLama != 0) printf ("Nomor tidak valid.\n") ;
        return -1 ;
    }
    return noLama - 1 ;
}

void tambahTransaksi ()
{
    if (banyakTransaksi >= MAKS_TRANSAKSI)
    {
        printf ("\nKapasitas Data Penuh\n") ;
        return ;
    }

    else 
    {
        int menuTransaksi , id = -1 ;
        
        while (id == -1)
        {
            printf ("\nMenu Tambah Transaksi") ;
            printf ("\n1. Pelanggan Baru.\n") ;
            printf ("2. Pelanggan Lama.\n") ;
            printf ("0. Kembali.\n") ;
            printf ("pilih nomor menu : ") ;
            
            menuTransaksi = bacaAngka () ;
            
            if (menuTransaksi == 1 ) 
            {
                id = pelangganBaru () ;
            }
            else if (menuTransaksi == 2)
            {
                id = pelangganLama () ;
            }
            else if (menuTransaksi == 0)
            {
                return ;
            }
            else 
            {
                printf ("\nAngka No Valid, Silahkan Pilih Ulang Menu\n") ;
            }
        }

        if (id == -1)
        {
            return ;
        }

        struct transaksi t ;
        t.idPelanggan = id ;
        
        do 
        {
            printf ("\nTanggal (Contoh 20261207) (Ketik 0 jika ingin batal) : ") ;
            t.tanggal = bacaAngka () ;

            if (t.tanggal == 0)
            {
                return ;
            }
        }

        while (t.tanggal / 10000 < 2000 ||
        t.tanggal / 100 % 100 < 1 || t.tanggal / 100 % 100 > 12 ||
        t.tanggal % 100 < 1 || t.tanggal % 100 > 31) ;

        do 
        {
            printf ("\nJumlah Galon (Ketik 0 jika ingin batal) : ") ;
            t.jumlahPesenan = bacaAngka () ;

            if (t.jumlahPesenan == 0)
            {
                return ;
            }
        }

        while (t.jumlahPesenan <= 0) ;

        daftarTransaksi[banyakTransaksi++] = t ;
        urutkanTransaksi () ;
        printf ("\nTersimpan! Total bayar = %d\n" , t.jumlahPesenan * harga) ;
    }
}

void tampilkanTransaksi ()
{
    if (banyakTransaksi == 0)
    {
        printf ("\nBelum ada transaksi.\n") ;
        return ;
    }

    printf ("\n%-4s %-12s %-15s %-8s %s\n" , "No" , "Tanggal" , "Nama" , "Jumlah" , "Alamat") ;

    for (int i = 0 ; i < banyakTransaksi ; i++)
    {
        struct transaksi t = daftarTransaksi[i] ;
        struct pelanggan p = daftarPelanggan[t.idPelanggan] ;

        printf ("%-4d %02d-%02d-%04d   %-15s %-8d %s\n" ,
                i + 1 ,
                t.tanggal % 100 ,     
                t.tanggal / 100 % 100 ,    
                t.tanggal / 10000 ,
                p.namaPelanggan ,
                t.jumlahPesenan ,
                p.alamat) ;
    }
}

void rekapBulananPeringkat ()
{
    printf ("\nBulan (1-12, 0 = batal) : ") ;
    int bulan = bacaAngka () ;

    if (bulan == 0)
    {
        return ;
    }
    if (bulan < 1 || bulan > 12)
    {
        printf ("Bulan tidak valid.\n") ;
        return ;
    }

    printf ("Tahun (Contoh 2026) : ") ;
    int tahun = bacaAngka () ;

    int total[MAKS_PELANGGAN] = {0} ;   // total galon tiap pelanggan, nomor kotak = id pelanggan
    int urut[MAKS_PELANGGAN] ;          // daftar id pelanggan yang beli bulan itu
    int n = 0 ;
    int semua = 0 ;

    for (int i = 0 ; i < banyakTransaksi ; i++)
    {
        if (daftarTransaksi[i].tanggal / 100 == tahun * 100 + bulan)   // 20261212 / 100 = 202612
        {
            total[daftarTransaksi[i].idPelanggan] += daftarTransaksi[i].jumlahPesenan ;
            semua += daftarTransaksi[i].jumlahPesenan ;
        }
    }

    for (int i = 0 ; i < banyakPelanggan ; i++)
    {
        if (total[i] > 0)
        {
            urut[n++] = i ;
        }
    }

    if (n == 0)
    {
        printf ("\nTidak ada transaksi pada %02d-%04d.\n" , bulan , tahun) ;
        return ;
    }

    for (int i = 1 ; i < n ; i++)   // urutkan dari galon terbanyak
    {
        int id = urut[i] ;
        int j = i - 1 ;
        while (j >= 0 && total[urut[j]] < total[id])
        {
            urut[j + 1] = urut[j] ;
            j-- ;
        }
        urut[j + 1] = id ;
    }

    printf ("\nRekap %02d-%04d\n" , bulan , tahun) ;
    printf ("%-10s %-15s %-8s %s\n" , "Peringkat" , "Nama" , "Galon" , "Bayar") ;

    int peringkat = 0 ;
    for (int i = 0 ; i < n ; i++)
    {
        if (i == 0 || total[urut[i]] != total[urut[i - 1]])   // jumlah sama = peringkat sama
        {
            peringkat = i + 1 ;
        }
        printf ("%-10d %-15s %-8d %d\n" ,
                peringkat ,
                daftarPelanggan[urut[i]].namaPelanggan ,
                total[urut[i]] ,
                total[urut[i]] * harga) ;
    }

    printf ("\nTotal bulan ini : %d galon, %d\n" , semua , semua * harga) ;
}

void cariPelanggan ()
{
    char kata[50] ;
    int ketemu = 0 ;

    printf ("\nKetik nama yang dicari : ") ;
    scanf (" %49[^\n]" , kata) ;

    for (int i = 0 ; i < banyakPelanggan ; i++)
    {
        if (strstr (daftarPelanggan[i].namaPelanggan , kata) != NULL)
        {
            int total = 0 ;
            for (int j = 0 ; j < banyakTransaksi ; j++)
            {
                if (daftarTransaksi[j].idPelanggan == i)
                    total += daftarTransaksi[j].jumlahPesenan ;
            }
            printf ("%s (%s) - total %d galon\n" , daftarPelanggan[i].namaPelanggan , daftarPelanggan[i].alamat , total) ;
            
            ketemu = 1 ;
        }
    }

    if (!ketemu) printf ("Pelanggan tidak ditemukan.\n") ;
}

void editTransaksi ()
{
    if (banyakTransaksi == 0)
    {
        printf ("\nBelum ada transaksi.\n") ;
        return ;
    }

    tampilkanTransaksi () ;

    printf ("\nNomor transaksi yang diedit (0 = batal) : ") ;
    int no = bacaAngka () ;

    if (no < 1 || no > banyakTransaksi)
    {
        if (no != 0) printf ("Nomor tidak valid.\n") ;
        return ;
    }

    struct transaksi t = daftarTransaksi[no - 1] ;

    do
    {
        printf ("\nTanggal baru (Contoh 20261207, 0 = batal) : ") ;
        t.tanggal = bacaAngka () ;

        if (t.tanggal == 0)
        {
            return ;
        }
    }
    while (t.tanggal / 10000 < 2000 ||
    t.tanggal / 100 % 100 < 1 || t.tanggal / 100 % 100 > 12 ||
    t.tanggal % 100 < 1 || t.tanggal % 100 > 31) ;

    do
    {
        printf ("\nJumlah Galon baru (0 = batal) : ") ;
        t.jumlahPesenan = bacaAngka () ;

        if (t.jumlahPesenan == 0)
        {
            return ;
        }
    }
    while (t.jumlahPesenan <= 0) ;  
    daftarTransaksi[no - 1] = t ;
    urutkanTransaksi () ;
    printf ("\nTransaksi diubah.\n") ;
}

void hapusTransaksi ()
{
    if (banyakTransaksi == 0)
    {
        printf ("\nBelum ada transaksi.\n") ;
        return ;
    }

    tampilkanTransaksi () ;
    printf ("\nNomor transaksi yang dihapus (0 = batal) : ") ;
    int no = bacaAngka () ;

    if (no < 1 || no > banyakTransaksi)
    {
        if (no != 0) printf ("Nomor tidak valid.\n") ;
        return ;
    }

    printf ("Yakin hapus nomor %d? (1 = ya, 0 = batal) : " , no) ;
    if (bacaAngka () != 1)
    {
        return ;
    }

    for (int i = no - 1 ; i < banyakTransaksi - 1 ; i++)
    {
        daftarTransaksi[i] = daftarTransaksi[i + 1] ;
    }
    banyakTransaksi-- ;
    printf ("\nTransaksi dihapus.\n") ;
}

void urutkanTransaksi ()
{
    for (int i = 1 ; i < banyakTransaksi ; i++)
    {
        struct transaksi t = daftarTransaksi[i] ;
        int j = i - 1 ;
        while (j >= 0 && daftarTransaksi[j].tanggal > t.tanggal)
        {
            daftarTransaksi[j + 1] = daftarTransaksi[j] ;   // geser yang lebih baru ke kanan
            j-- ;
        }
        daftarTransaksi[j + 1] = t ;
    }
}
```
