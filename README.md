# Food Festival Management System

Aplikasi konsol (CLI) berbahasa C11 untuk mengelola transaksi, antrean pesanan, stok menu, dan laporan keuangan harian pada acara food festival. Proyek ini dibuat sebagai **Final Project Semester 1** mata kuliah **Lab Algorithm and Programming (2026)** di BINUS University Malang.

Seluruh kode sumber berada dalam satu file ([`main.c`](main.c)) dan hanya bergantung pada pustaka standar C (`stdio.h`, `stdlib.h`, `string.h`, `ctype.h`, `errno.h`, `time.h`). Antarmuka menggunakan kotak ASCII selebar 74 karakter agar tetap terbaca pada terminal biasa, sedangkan data disimpan secara permanen ke file teks `festival.txt`.

## Anggota Kelompok

| Informasi | Detail |
| :--- | :--- |
| Kelompok | 4 |
| Kelas | LC20 |
| Lab | BE20 |

| Nama | NIM |
| :--- | :--- |
| Christian Immanuel Valerio | 3002750315 |
| Muhammad Haekal | 3002738972 |
| Anthonio Handika Setiawan | 3002750643 |

## Fitur Utama

### Mode Pembeli (Tanpa Login)
Pembeli dapat langsung memesan tanpa membuat akun:
- Melihat daftar 3 tenant beserta jumlah menu aktif dan total porsi yang tersedia.
- Membuka katalog menu tiap tenant (ID, nama menu, harga per porsi dalam Rupiah, serta sisa stok atau status `HABIS`).
- Mengelola keranjang belanja: tambah item, lihat rincian keranjang, ubah jumlah porsi, hapus item dengan memasukkan `0`, atau batal kembali ke daftar tenant (dengan konfirmasi jika keranjang belum kosong).
- Melakukan checkout dengan memilih metode pembayaran (`Cash` atau `Transfer`), mengonfirmasi pembayaran (`Y/N`), lalu mencetak struk lunas beserta nomor antrean.
- Mencadangkan stok (*reserved*) begitu checkout berhasil agar pembeli berikutnya tidak memesan melebihi sisa stok.

### Mode Tenant (Login)
Tenant masuk menggunakan `username` dan `password` dengan batas 3 kali percobaan gagal (ketik `0` pada prompt username untuk kembali ke menu utama). Setelah login, dashboard menampilkan tanggal sistem, jumlah pesanan menunggu, jumlah pesanan selesai hari ini, dan total pendapatan hari ini.

Menu dashboard (sesuai nomor opsi di program):
- `[1] Antrean pesanan`: menampilkan pesanan berstatus `MENUNGGU` milik tenant dan menyelesaikan antrean terdepan secara berurutan (FIFO). Saat diselesaikan, stok fisik berkurang, status berubah menjadi `SELESAI`, dan `tanggal_selesai` diisi tanggal hari ini.
- `[2] Stok menu`: menampilkan tabel inventaris berisi kolom `ID`, `MENU`, `FISIK`, `DIPESAN`, `TERSEDIA`, dan `HARGA`.
- `[3] Laporan keuangan`: merangkum transaksi harian berdasarkan tanggal sistem (`YYYY-MM-DD`). Menampilkan jumlah pesanan dan porsi selesai, pesanan yang masih menunggu, pendapatan kotor, total modal, laba bersih, rincian pembayaran `Cash` dan `Transfer`, serta daftar pesanan yang selesai hari ini.
- `[5] Tambah stok`: menambah stok fisik menu yang sudah ada hingga batas maksimum, disertai konfirmasi `Y/N`.
- `[6] Riwayat transaksi`: menampilkan seluruh pesanan milik tenant, baik yang masih menunggu maupun yang sudah selesai.
- `[4] Logout`: keluar ke menu utama.

## Alur Kerja dan Aturan Bisnis

```mermaid
flowchart LR
    A[Pembeli pilih tenant & menu] --> B[Atur keranjang]
    B --> C[Checkout & konfirmasi bayar]
    C --> D["Simpan pesanan (MENUNGGU)<br/>Stok dicadangkan"]
    D --> E["Tenant proses antrean terdepan (FIFO)"]
    E --> F["Status SELESAI<br/>Stok fisik berkurang"]
    F --> G[Masuk laporan keuangan harian]
```

- **Perhitungan stok**: `Tersedia = Stok Fisik - Stok Dipesan`. Stok yang dipesan berasal dari seluruh item pada pesanan berstatus `MENUNGGU`.
- **Nomor antrean**: diawali huruf kapital berdasarkan indeks tenant (`A` untuk Burger Bangz, `B` untuk Kopi Senja, `C` untuk Sate Taichan Mantap) diikuti tiga digit nomor urut per tenant, misalnya `A001` atau `B003`.
- **Snapshot harga**: saat checkout, `harga_jual` dan `modal` disalin ke dalam `OrderItem`. Perubahan harga atau modal pada file data di kemudian hari tidak mengubah nilai transaksi lama.
- **Laporan harian**: hanya menghitung pesanan berstatus `SELESAI` yang memiliki `tanggal_selesai` sama dengan tanggal sistem hari ini. Rumus laba bersih adalah `pendapatan kotor - total modal menu` dan belum memperhitungkan biaya operasional lain.

## Struktur Proyek

```text
.
├── .github/
│   └── workflows/
│       └── cmake-multi-platform.yml   # Workflow build & rilis manual lintas platform
├── CMakeLists.txt                     # Konfigurasi build CMake (C11)
├── main.c                             # Seluruh kode sumber program
├── README.md                          # Dokumentasi proyek
└── festival.txt                       # Dibuat otomatis saat program dijalankan
```

## Prasyarat dan Cara Menjalankan

### Opsi 1: Unduh Binary Siap Pakai
Unduh arsip dari halaman [Releases](https://github.com/Anthysz/Final-Project-BE20-Kelompok-4/releases) (contoh: `v1.0.0`) sesuai sistem operasi:
- `food-festival-linux-x64.zip`
- `food-festival-windows-x64.zip`
- `food-festival-macos-intel.zip`
- `food-festival-macos-arm64.zip`

Ekstrak arsip, lalu jalankan file `food_festival` (atau `food_festival.exe` di Windows) melalui terminal.

### Opsi 2: Build dengan CMake
Memerlukan CMake versi `3.16` atau lebih baru serta compiler C11 (GCC, Clang, atau MSVC).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Jalankan executable hasil build:
- **Linux / macOS**: `./build/food_festival`
- **Windows (MSVC)**: `.\build\Release\food_festival.exe`
- **Windows (MinGW / Ninja)**: `.\build\food_festival.exe`

### Opsi 3: Compile Langsung dengan GCC atau Clang

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o food_festival
./food_festival
```

Pada Windows dengan MinGW, gunakan output `food_festival.exe` lalu jalankan `.\food_festival.exe`.

File `festival.txt` dibaca dan dibuat pada direktori kerja (*working directory*) tempat Anda menjalankan program. Jika belum ada, program akan membuatnya otomatis menggunakan data default.

## Akun dan Data Default

### Akun Login Tenant

| Tenant | Prefix Antrean | Username | Password |
| :--- | :---: | :--- | :--- |
| Burger Bangz | `A` | `burgerbangz` | `burger123` |
| Kopi Senja | `B` | `kopisenja` | `kopi123` |
| Sate Taichan Mantap | `C` | `taichanmantap` | `sate123` |

### Daftar Menu Awal

| Tenant | ID | Menu | Harga Jual | Modal | Stok Awal |
| :--- | :---: | :--- | ---: | ---: | ---: |
| Burger Bangz | 1 | Cheese Burger | Rp 25.000 | Rp 15.000 | 45 |
| Burger Bangz | 2 | Beef Burger | Rp 30.000 | Rp 18.000 | 20 |
| Burger Bangz | 3 | French Fries | Rp 15.000 | Rp 8.000 | 50 |
| Kopi Senja | 1 | Kopi Susu Senja | Rp 18.000 | Rp 8.000 | 60 |
| Kopi Senja | 2 | Americano | Rp 15.000 | Rp 6.000 | 40 |
| Kopi Senja | 3 | Chocolate Latte | Rp 22.000 | Rp 10.000 | 35 |
| Sate Taichan Mantap | 1 | Sate Taichan 10 Tusuk | Rp 25.000 | Rp 14.000 | 50 |
| Sate Taichan Mantap | 2 | Lontong | Rp 5.000 | Rp 2.000 | 70 |
| Sate Taichan Mantap | 3 | Es Teh | Rp 6.000 | Rp 2.000 | 80 |

## Format Penyimpanan (`festival.txt`)

Program menyimpan seluruh data tenant, menu, dan pesanan dalam format teks dengan pemisah `|`, diawali header `FFMS|1` dan ditutup baris `END`.

```text
FFMS|1
TENANTS|3
TENANT|<username>|<password>|<nama_toko>|<jumlah_menu>
MENU|<id>|<nama>|<harga_jual>|<modal>|<stok>
ORDERS|<jumlah_order>
ORDER|<tenant_id>|<nomor>|<status>|<pembayaran>|<tanggal_dibuat>|<tanggal_selesai>|<jumlah_item>
ITEM|<menu_id>|<nama_menu>|<harga_jual>|<modal>|<jumlah>
END
```

Kode nilai numerik pada baris `ORDER`:
- `status`: `0` = `MENUNGGU` (`tanggal_selesai` bernilai `-`), `1` = `SELESAI`.
- `pembayaran`: `1` = `CASH`, `2` = `TRANSFER`.

Saat menyimpan, `storage_save()` mengurutkan pesanan menggunakan `qsort` (`compare_status`: berdasarkan `status`, lalu `tenant_id`, lalu `nomor`), menulis ke `festival.txt.tmp`, lalu mengganti namanya menjadi `festival.txt`. Jika penyimpanan gagal, file sementara dihapus dan perubahan di memori dibatalkan (*rollback*).

Saat memuat, `load_data()` memvalidasi header dan footer, jumlah tenant (`3`), batas panjang field, karakter kontrol, keunikan username dan ID menu, rentang harga/modal/stok, validitas tanggal `YYYY-MM-DD` (termasuk tahun kabisat), serta memastikan stok yang dipesan tidak melebihi stok fisik. Nomor antrean duplikat pada tenant yang sama akan dipetakan ulang ke nomor kosong terkecil (1 sampai 9999). Jika file rusak, program berhenti tanpa mengubah file asli.

Untuk mereset data ke kondisi awal, hapus file `festival.txt` lalu jalankan program kembali.

## Batas dan Konstanta Program

| Konstanta | Nilai | Keterangan |
| :--- | ---: | :--- |
| `MAX_TENANTS` | 3 | Jumlah tenant tetap |
| `MAX_MENU` | 20 | Maksimal menu per tenant |
| `MAX_ORDERS` | 1.000 | Maksimal total riwayat pesanan |
| `MAX_STOCK` | 1.000.000 | Maksimal stok fisik per menu |
| `MAX_PRICE` | 100.000.000 | Maksimal harga jual/modal (Rp) |
| `UI_WIDTH` | 74 | Lebar bingkai ASCII (karakter) |

Input bilangan bulat melalui `read_int()` dibatasi maksimal 9 digit dan menolak karakter tambahan di belakang angka.

## Rilis Lintas Platform (GitHub Actions)

Workflow [`.github/workflows/cmake-multi-platform.yml`](.github/workflows/cmake-multi-platform.yml) dijalankan secara manual melalui **Actions -> One-Time Cross-Platform Release -> Run workflow** dengan input `tag` (default `v1.0.0`). Workflow ini mengompilasi binary mode `Release` untuk `linux-x64`, `windows-x64`, `macos-intel`, dan `macos-arm64`, lalu mengunggah keempat file `.zip` ke GitHub Releases.

## Catatan dan Keterbatasan

- **Keamanan kredensial**: password tenant disimpan sebagai *plaintext* di `main.c` dan `festival.txt`, serta tampil di layar saat diketik karena input menggunakan `fgets` standar C. Pendekatan ini ditujukan untuk kebutuhan tugas kuliah, bukan penggunaan produksi.
- **Pengelolaan menu dan tenant**: aplikasi belum menyediakan fitur tambah, ubah, atau hapus menu maupun tenant dari antarmuka CLI; hanya penambahan stok menu yang tersedia.
- **Pembersihan layar**: `clear_screen()` mengirim kode ANSI (`\033[2J\033[H`) dan hanya berjalan bila variabel lingkungan `TERM` tersedia serta tidak bernilai `dumb`.
- **Penyimpanan ulang di Windows**: `storage_save()` memanggil `rename("festival.txt.tmp", "festival.txt")` tanpa menghapus `festival.txt` lebih dulu. Pada Linux dan macOS, `rename()` menimpa file tujuan secara otomatis. Pada runtime C Windows, pemanggilan ini gagal ketika `festival.txt` sudah ada, sehingga checkout, penyelesaian pesanan, atau tambah stok setelah inisialisasi awal memunculkan pesan `Data gagal disimpan. Perubahan dibatalkan.` (dapat dihindari dengan menjalankan program di Linux/macOS/WSL atau memperbarui logika `rename()` pada `main.c`).
