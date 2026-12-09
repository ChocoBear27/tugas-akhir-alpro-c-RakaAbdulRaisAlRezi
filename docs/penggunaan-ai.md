# Penggunaan AI

**Nama / Kelas:** Raka Abdul Rais Al Rezi / MKB 1A
**AI yang digunakan:** Claude (Anthropic), melalui aplikasi Claude

## Pernyataan

"Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah hasil diskusi dalam merancang rancangan awal, Panduan dalam menghubungkan GitHub dengan laptop step by step, Analisis code saat code saya mengalami error dan membantu saya memperbaikinya, Membantu saya mendapatkan referensi code c yang saya perlukan, serta penyusunan kerangka format laporan dan skenario pengujian ; bagian yang terpengaruh adalah Memandu menyiapkan hal-hal non-kode sebelum mulai coding, Mengusulkan Fungsi bacaAngka agar code tidak mengalami error jika int diinput selain Angka, Membantu dalam pembuatan fungsi search buatan sendiri, dan Membantu mencatat dan merancang catatan-proses.md ; kontribusi saya adalah pembuatan rancangan awal dari sistem, mempelajari dasar sintaks Bahasa C serta algoritma Linear Search dan lainnya, Mewawancarai Calon Pengguna dalam guna perancangan sistem serta mengumpulkan bukti empathize, menulis keseluruhan struktur kode program di Visual Studio Code ; dan cara saya memeriksa hasilnya adalah Saya melakukan pengujian ulang semua sistem yang saya buat menggunakan terminal. Dan mencatatat hasil yang dikeluarkan, lalu menyesuaikannya dengan perhitungan secara manual."

## Interaksi yang paling berpengaruh

### 1. Menghubungkan GitHub dengan laptop (1 sampai 2 Desember 2026)
 
**Prompt (ringkas):** Saya meminta dipandu menyiapkan hal-hal non-kode sebelum mulai coding, lalu mengirim screenshot saat `git` tidak dikenali di PowerShell.
 
**Ringkasan keluaran:** Langkah membuat repo publik, mengecek gcc dan git, memasang git dengan `winget`, membuka ulang PowerShell, membuat struktur folder dan `.gitignore`, mengompilasi program hello world, lalu commit dan push pertama. Saat login GitHub terputus, saya disarankan membatalkan dengan Ctrl+C dan mengulang `git push`.
 
**Diterima / diubah / ditolak:** Semua langkah saya ikuti. Awalnya saya melakukan kesalahan penulisan nama Folder. Folder yang salah nama dari (`mkdir src`) saya perbaiki sendiri menjadi `src`.
 
**Cara memeriksa:** `gcc --version` menampilkan versi 16.1.0, `git push` berhasil, dan isi repo muncul di GitHub. Saya mengecek Menggunakan akun lain, dan terbukti berhasil.

### Interaksi 2: Fungsi `bacaAngka` (7 Desember 2026)

**Pertanyaan atau perintah (prompt).**
- "barusan kejadian,kalo aku input angka di scanf %d malah looping" (maksudnya: saat yang diketik huruf, bukan angka).
- Lanjutan: meminta file ditulis ulang dengan mengganti seperlunya saja untuk mengatasi looping, tanpa menyentuh kode lain.

**Ringkasan keluaran.** AI menjelaskan penyebabnya: `scanf ("%d")` gagal membaca huruf, tetapi huruf itu tetap tertinggal di antrean input sehingga dibaca dan ditolak berulang. AI mengusulkan fungsi `bacaAngka` yang, jika pembacaan gagal, membuang sisa ketikan sampai akhir baris, menampilkan "Harus angka, ulangi", lalu membaca lagi (program berhenti jika input habis). AI juga mengganti lima pemanggilan `scanf ("%d" ...)` (menu utama, submenu, nomor pelanggan, tanggal, jumlah galon) dengan `bacaAngka ()`.

**Bagian yang diterima, diubah, atau ditolak.**
- Diterima: fungsi `bacaAngka` dan penggantian kelima pemanggilannya.
- Tidak dipasang: usulan lanjutan dari AI untuk juga membuang sisa baris setelah angka berhasil dibaca (supaya ketikan seperti `07-12-2026` tidak memunculkan pertanyaan berulang). Keterbatasan itu masih ada di program.

**Cara memeriksa hasil.**
- Oleh AI, di lingkungan AI (bukan di Laptopku): mengetik `abc` dan `xyz 5` pada menu, lalu memastikan hanya muncul "Harus angka, ulangi", dan membandingkan file hasil dengan file asli, yang hanya berbeda di lima baris tersebut.
- Saya juga melakukan tes untuk memastikan fungsi bekerja di terminal, dan fungsi terbukti berhasil.

  
### Interaksi 3: Mengganti `strstr` dengan fungsi buatan sendiri (7 sampai 8 Desember 2026)

**Latar belakang.** `strstr` sebelumnya dipakai di `cariPelanggan` atas usulan AI pada 7 Desember.

**Pertanyaan atau perintah (prompt).**
- Pada 8 Desember aku meminta AI memeriksa program terhadap ketentuan di dokumen tugas ("cobaa cek ketentuan di file yang aku kasih").
- AI menunjukkan bahwa dokumen melarang fungsi pencarian siap pakai menggantikan implementasi wajib dan bahwa `strstr` termasuk yang berisiko. Aku meminta perbaikan untuk bagian itu ("dari pencarian memakai strstr").

**Ringkasan keluaran.** AI membuat fungsi pencocokan teks `mengandung (teks, kata)`: tiap posisi `i` di `teks` dicoba sebagai awal kecocokan, `j` menghitung huruf `kata` yang cocok berurutan, dan jika seluruh `kata` cocok hasilnya 1, jika tidak 0. Pada `cariPelanggan`, `strstr (...) != NULL` diganti dengan pemanggilan fungsi itu. AI juga menjelaskan cara kerjanya dengan contoh dan membandingkan hasilnya dengan `strstr` pada 200.000 string acak (hasilnya sama).

**Bagian yang diterima, diubah, atau ditolak.**
- Diterima: logika fungsi pencocokan dan penggantian di `cariPelanggan`.
- Diubah olehku: nama fungsi menjadi `search` agar memudahkanku memahami.
- Keterbatasan yang kuterima: pencarian masih membedakan huruf besar dan kecil.

**Cara memeriksa hasil.**
- Oleh AI, di lingkungan AI: membandingkan dengan `strstr` pada 200.000 string acak, dan mencoba menu pencarian dengan nama yang ada dan yang tidak ada.
- Saya juga melakukan tes untuk memastikan fungsi bekerja di terminal, dengan menuliskan nama yang ada dan tidak ada. Dan fungsi terbukti berhasil, nama yang tidak ada akan muncul Peringatan "Pelanggan tidak ditemukan".
