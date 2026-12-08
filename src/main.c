#include <stdio.h>
#include <string.h>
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
    {"arul" , "Blok H2 no 12"},
    {"azril" , "Blok H4 no 3"},
    {"rizki" , "Blok A1 no 1"} ,
    {"khaila" , "Blok B8 no 2"} ,
    {"adel" , "Blok C3 no 3"} ,
    {"muti" , "Blok D6 no 4"} ,
    {"arga" , "Blok E9 no 5"} ,
    {"epan bejo" , "Blok F4 no 6"} ,
    {"marcel" , "Blok G7 no 7"} ,
    {"siger" , "Blok H5 no 8"} ,
    {"tasya" , "Blok I4 no 9"} ,
    {"nakei" , "Blok J3 no 10"}
};

struct transaksi daftarTransaksi[MAKS_TRANSAKSI] =
{
    {0 , 20260504 , 2} , {1 , 20260506 , 1} , {2 , 20260507 , 2} ,
    {3 , 20260511 , 4} , {0 , 20260512 , 1} , {4 , 20260515 , 2} ,
    {5 , 20260518 , 1} , {1 , 20260520 , 2} , {6 , 20260522 , 9} ,
    {2 , 20260524 , 2} , {7 , 20260526 , 1} , {0 , 20260529 , 2} ,
    {3 , 20260602 , 2} , {8 , 20260603 , 1} , {1 , 20260605 , 2} ,
    {9 , 20260608 , 4} , {0 , 20260610 , 2} , {4 , 20260612 , 1} ,
    {2 , 20260615 , 2} , {6 , 20260618 , 2} , {5 , 20260620 , 2} ,
    {7 , 20260623 , 1} , {3 , 20260626 , 2} , {0 , 20260629 , 1}
};

int banyakPelanggan = 12 ;
int banyakTransaksi = 24 ;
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
int search (char teks[] , char kata[]) ;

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

    int total[MAKS_PELANGGAN] = {0} ;
    int urut[MAKS_PELANGGAN] ;
    int n = 0 ;
    int semua = 0 ;

    for (int i = 0 ; i < banyakTransaksi ; i++)
    {
        if (daftarTransaksi[i].tanggal / 100 == tahun * 100 + bulan)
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

    for (int i = 1 ; i < n ; i++)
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
        if (i == 0 || total[urut[i]] != total[urut[i - 1]])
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
        if (search (daftarPelanggan[i].namaPelanggan , kata))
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
            daftarTransaksi[j + 1] = daftarTransaksi[j] ;
            j-- ;
        }
        daftarTransaksi[j + 1] = t ;
    }
}

int search (char teks[] , char kata[])
{
    for (int i = 0 ; teks[i] != '\0' ; i++)
    {
        int j = 0 ;
        while (kata[j] != '\0' && teks[i + j] == kata[j])
        {
            j++ ;
        }
        if (kata[j] == '\0') return 1 ;
    }
    return 0 ;
}
