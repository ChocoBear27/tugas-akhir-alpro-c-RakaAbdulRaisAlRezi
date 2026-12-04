#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAKS_TRANSAKSI 3000

struct pelanggan
{
    char namaPelanggan[50] ;
    char alamat[50] ;
};

struct transaksi
{
    int idPelanggan ;
    char tanggal[11] ;
    int jumlahPesenan ;
};

struct transaksi daftarTransaksi[MAKS_TRANSAKSI] ;

int banyakPelanggan = 0 ;
int banyakTransaksi = 0 ;
int harga = 8000 ;

void tambahTransaksi () ;
void tampilkanTransaksi () ;
void rekapBulananPeringkat () ;
void cariPelanggan () ;
void editTransaksi () ;
void hapusTransaksi () ;

int main () 
{
    int menu ;

    while (menu > 0 && menu < 7)
    {
        printf ("\n == Pencatatan Digital Isi Ulang Air ===\n") ;
        printf ("1. Tambah Transaksi\n") ;
        printf ("2. Tampilkan Semua Transaksi\n") ;
        printf ("3. Rekap Bulanan dan Peringkat Pelanggan\n") ;
        printf ("4. Cari Pelanggan\n") ;
        printf ("5. Edit Transaksi\n") ; 
        printf ("6. Hapus Riwayat Transaksi\n") ;
        printf ("0. Keluar\n") ;
        printf ("Pilih dan Masukkan Nomor Menu") ;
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
        else if (menu == 0)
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

void tambahTransaksi ()
{
    if (banyakTransaksi <= MAKS_TRANSAKSI)
    {
        printf ("\nKapasitas Data Penuh\n") ;
        return ;
    }

    else 
    {
        
    }
}
