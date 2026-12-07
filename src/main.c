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
                return ;
            }
            printf ("\n1. Pelanggan Baru.\n") ;
        }

        if (id == -1)
        {
            return ;
        }

        struct transaksi t ;
        t.idPelanggan = id ;
        
        do 
        {
            printf ("\nTanggal (Contoh 20261207) : ") ;
            t.tanggal = bacaAngka () ;
            printf ("Ketik 0 jika ingin batal\n") ;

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
            printf ("\nJumlah Galon : ") ;
            t.jumlahPesenan = bacaAngka () ;
            printf ("Ketik 0 jika ingin batal\n") ;

            if (t.jumlahPesenan == 0)
            {
                return ;
            }
        }

        while (t.jumlahPesenan <= 0) ;

        daftarTransaksi[banyakTransaksi++] = t ;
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

void rekapBulananPeringkat () { printf ("belum dibuat\n") ; }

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

void editTransaksi () { printf ("belum dibuat\n") ; }

void hapusTransaksi () { printf ("belum dibuat\n") ; }
