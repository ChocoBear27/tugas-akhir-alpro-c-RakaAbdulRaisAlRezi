#include <stdio.h>
#include <string.h>
#include <time.h>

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
    {"Arul" , "Blok_h2_no_12"},
    {"Azril" , "Blok_h4_no_3"}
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
        scanf ("%d" , &menu) ;
        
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
    printf ("\nKetik Nama Pelanggan :") ;
    scanf ("%s" , daftarPelanggan[banyakPelanggan].namaPelanggan) ;

    printf ("\nKetik Alamat Pelanggan : ") ;
    scanf ("%s" , daftarPelanggan[banyakPelanggan].alamat) ;
}

int pelangganLama ()
{
    for (int l = 0 ; l < banyakPelanggan ; l++)
    {
        printf ("%d. %s (%s)\n" , l+1 , daftarPelanggan[l].namaPelanggan , daftarPelanggan[l].alamat) ;
    }
    
    int noLama ;
    printf ("\nPilih Nomor Pelanggan : ") ;
    scanf ("%d" , &noLama) ;

    if (noLama == 0)
    {
        if (noLama != 0)
        {
            printf ("Nomor Tidak Valid.\n") ;
        } 
        return -1 ;
    }

    else if (noLama >= banyakPelanggan || noLama < 0) 
    {
        printf ("Nomor tidak valid.\n") ;
        return -1 ;
    }
    else 
    {
        return -1 ;
    }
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
        int menuTransaksi ;

        printf ("1. Pelanggan Baru.\n") ;
        printf ("2. Pelanggan Lama.\n") ;
        printf ("0. Kembali.\n") ;
        printf ("pilih nomor menu :") ;
        
        scanf ("%d" , &menuTransaksi) ;
        
        if (menuTransaksi == 1 ) 
        {
            pelangganBaru () ;
        }
        else if (menuTransaksi == 2)
        {
            int id = pelangganLama () ;
            printf ("id = %d\n" , id) ;
        }
        else 
        {
            return ;
        }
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

void cariPelanggan () { printf ("belum dibuat\n") ; }

void editTransaksi () { printf ("belum dibuat\n") ; }

void hapusTransaksi () { printf ("belum dibuat\n") ; }
