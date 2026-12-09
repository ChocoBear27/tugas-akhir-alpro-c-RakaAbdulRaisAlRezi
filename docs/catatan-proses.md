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

## Entri 4: 3 sampai 4 Desember 2026, Tahap 2 (Kerangka kode dan hubungan data)

**Pekerjaan.** Menyusun dua struct (`pelanggan`, `transaksi`), array `daftarPelanggan[200]` dan `daftarTransaksi[3000]` dengan `#define` untuk kapasitas, kerangka menu 7 pilihan, dan fungsi `tampilkanTransaksi`. Transaksi menyimpan `idPelanggan` (nomor kotak pelanggan di array), bukan nama, sehingga nama dan alamat diambil lewat id.

**Kendala.** Kerangka menu belum bisa dikompilasi dan menunya berhenti sendiri: ada titik koma setelah `int main ()`, penulisan `if else`, variabel `menu` dicek sebelum diisi, dan pilihan Keluar dicek dengan angka 0 padahal tertulis 7.

**Perubahan (sebelum dan sesudah).**
```c
// Sebelum
int main () ;
{
    int menu ;
    while (menu > 0 && menu < 7)
    ...
    if else (menu == 2)
    ...
    else if (menu == 0)      // padahal Keluar = 7

// Sesudah
int main ()
{
    int menu = 0 ;
    while (menu != 7)
    ...
    else if (menu == 2)
    ...
    else if (menu == 7)
```

**Kendala kedua.** `pelangganLama` selalu mengembalikan -1, jadi id pelanggan lama tidak pernah didapat.
```c
// Sebelum: ketiga cabang mengembalikan -1
else { return -1 ; }

// Sesudah: nomor tampilan (mulai 1) diubah menjadi nomor kotak (mulai 0)
if (noLama < 1 || noLama > banyakPelanggan) { ... return -1 ; }
return noLama - 1 ;
```

## Entri 5: 7 Desember 2026, Tahap 3 (Validasi input dan alur menu)

**Pekerjaan.** Melengkapi `tambahTransaksi` (pelanggan baru atau lama, tanggal, jumlah galon, total bayar) dan `cariPelanggan`.

**Kendala 1.** Setelah salah memilih "Pelanggan Baru", pengguna tidak bisa kembali ke submenu; program langsung ke menu utama karena `return` keluar dari seluruh fungsi.
```c
// Sebelum
if (menuTransaksi == 1) id = pelangganBaru () ;
else ... return ;

// Sesudah: submenu diulang selama belum ada id, "0 = kembali" membatalkan
while (id == -1)
{
    ... menuTransaksi = bacaAngka () ;
    if (menuTransaksi == 1)      id = pelangganBaru () ;   // -1 jika dibatalkan
    else if (menuTransaksi == 2) id = pelangganLama () ;
    else if (menuTransaksi == 0) return ;
}
```

**Kendala 2.** Memasukkan huruf pada pertanyaan yang meminta angka membuat program berputar tanpa henti. Penyebab: `scanf ("%d")` gagal, huruf tetap tertinggal di antrean input, lalu dibaca dan ditolak lagi di putaran berikutnya.
```c
// Sebelum
scanf ("%d" , &menu) ;

// Sesudah: fungsi bacaAngka membuang ketikan yang salah lalu bertanya ulang
menu = bacaAngka () ;
```
Perubahan ini dipasang di lima tempat input angka.

## Entri 6: 7 Desember 2026, Tahap 3 (Kompilasi gagal dan program lama)

**Kendala.** `gcc` menampilkan `cannot open output file depot.exe: Permission denied`. Setelah itu program yang dijalankan masih berperilaku seperti versi lama (prompt Tanggal muncul dua kali, baris menu yang sudah dihapus masih tampil).

**Dugaan penyebab.** Kompilasi gagal pada langkah terakhir karena `depot.exe` lama masih berjalan, sehingga file tidak diperbarui dan yang dijalankan adalah versi sebelum perbaikan. Dugaan ini diperkuat karena versi lama yang kusimulasikan (pembacaan alamat dengan `%s`) menghasilkan keluaran yang sama persis. [Tulis hasilnya: apakah setelah langkah di bawah perilaku program kembali normal.]

**Perbaikan.**
```
taskkill /F /IM depot.exe
gcc -Wall -Wextra src\main.c -o depot ; if ($?) { .\depot }
```
`if ($?)` memastikan program hanya dijalankan kalau kompilasi berhasil.

## Entri 7: 7 Desember 2026, Tahap 3 (Edit, hapus, urut tanggal, rekap)

**Pekerjaan.** Mengisi empat fungsi terakhir.
- `editTransaksi` mengubah **salinan** transaksi, dan data asli baru ditimpa di akhir, sehingga membatalkan di tengah jalan tidak merusak data.
- `hapusTransaksi` meminta konfirmasi, lalu menggeser transaksi di sebelah kanan ke kiri untuk menutup kotak kosong.
- `urutkanTransaksi` (insertion sort) dipanggil setelah tambah dan edit. Data disimpan terurut agar nomor di menu 5 dan 6 sama dengan nomor di menu 2. Insertion sort dipilih karena mudah dijelaskan dan stabil (transaksi bertanggal sama tetap berurutan sesuai kapan dimasukkan).
- `rekapBulananPeringkat` menjumlahkan galon per pelanggan pada satu bulan, mengurutkan dari terbanyak, dan memberi peringkat yang sama untuk jumlah yang sama.

**Perubahan terhadap rancangan awal.**
- Rekap yang jadi baru per **satu bulan**, belum per periode seperti pada Entri 3. [Tulis alasan atau keputusanmu.]
- Edit dan hapus berlaku untuk **semua** transaksi, bukan hanya 20 terakhir seperti pada Entri 1. [Tulis alasan atau keputusanmu.]

## Entri 8: 8 Desember 2026, Tahap 3 (Pencocokan dengan ketentuan tugas)

**Pekerjaan.** Mencocokkan program dengan dokumen tugas dan menyiapkan data contoh anonim: 10 pelanggan ("Pelanggan A" sampai "J") dan 24 transaksi pada Mei dan Juni 2026.

**Kendala.** `cariPelanggan` memakai `strstr`, padahal dokumen melarang fungsi pencarian siap pakai menggantikan implementasi wajib.
```c
// Sebelum
if (strstr (daftarPelanggan[i].namaPelanggan , kata) != NULL)

// Sesudah: pencocokan huruf demi huruf buatan sendiri
if (search (daftarPelanggan[i].namaPelanggan , kata))
```
`search` menggeser `kata` di sepanjang nama dan mencocokkan huruf satu per satu. Hasilnya dibandingkan dengan `strstr` pada 200.000 string acak dan sama semua.

**Keterbatasan yang tercatat.** Pencarian masih membedakan huruf besar dan kecil.

---
## Entri 9: 8 Desember 2026, Tahap 3 (Wawancara lanjutan dan keputusan rekap)
 
**Pekerjaan.** Bertanya lagi kepada orang tua tentang kebutuhan rekap, karena Entri 3 menyimpulkan bahwa THR (setahun sekali) membutuhkan rekap periode yang lebih panjang, sedangkan program final baru merekap satu bulan.
 
**Temuan.** Yang dibutuhkan adalah rekap **per bulan**: siapa saja pelanggan yang paling banyak memesan pada bulan itu. Orang tua mencatat hasil tiap bulan, lalu menghitung THR sendiri.
 
**Keputusan dan perubahan.**
- Kesimpulan Entri 3 tentang rekap periode tidak dipakai. Kode tetap merekap per bulan (`rekapBulananPeringkat`), dan tidak ada perubahan kode.
- Usulan masalah disesuaikan: judul, bagian solusi, dan bukti empathize memakai "per bulan". Di bagian batasan ditambahkan bahwa program tidak menghitung total setahun maupun besaran THR.
 
## Entri 10: 8 sampai 9 Desember 2026, Tahap 3 (Dokumentasi dan pengujian)
 
**Pekerjaan.** Menyusun dan menyesuaikan dokumen hasil akhir: `laporan.md`, `pengujian.md`, `penggunaan-ai.md`, dan `README.md`. Pengujian memakai 13 kasus, termasuk validasi, kapasitas penuh, dan satu keterbatasan yang sudah diketahui.
 
**Perubahan (sebelum dan sesudah).**
- Judul: "...Pelanggan Terbanyak per **Periode**" menjadi "...per **Bulan**".
- Sorting: "**Selection sort** menurun berdasarkan total galon pada periode yang dipilih" menjadi "**Insertion sort** ... pada bulan yang dipilih".
- Batasan ditambah: tidak ada penyimpanan file, pencarian membedakan huruf besar dan kecil, dan program tidak menghitung total setahun maupun THR.
 
**Hasil pengujian.** 13 dari 13 kasus yang berhasil, tidak ada kendala dalam pengujian akhir.
 
## Entri 11: 9 Desember 2026, Tahap 3 (Video dan pengumpulan)
 
**Pekerjaan.** Membuat video presentasi (maksimal 3 menit) dengan urutan dari dokumen tugas: masalah dan pengguna, demo (tambah, tampil, rekap, cari), kode inti (struct, array, fungsi, insertion sort, `search`), dan satu kendala (`bacaAngka`). Wajah dan suara sendiri. Video diunggah ke Gdrive dan tautannya ditaruh di `README.md`. Setelah itu membuat `.gitignore` berisi `*.exe`, memastikan `depot.exe` tidak ikut, mengunggah semua berkas ke repositori GitHub publik, dan memeriksa repositori serta tautan video dari jendela privat sebelum deadline.
 
---
 
---
